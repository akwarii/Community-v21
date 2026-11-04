<#
.SYNOPSIS
    One-time (and safely re-runnable) database + configuration setup for the Flyff servers.

.DESCRIPTION
    1. Restores ACCOUNT_DBF, CHARACTER_01_DBF, LOGGING_01_DBF and RANKING_DBF from .\sql\*.bak
       (skipped for databases that already exist, unless -Force).
    2. Creates the SQL logins the servers use:
         - "flyff"  : used by the compiled-in connection (Dekane.hpp). Its password lives in the git-ignored
                      .env file (DB_PASSWORD): generated the first time, never printed. build.ps1 compiles it
                      into a git-ignored header, so no tracked file holds the secret.
         - account / character01 / log01 : used through ODBC. In this build the hex strings in the .ini files
                      are sent as the literal password (__PWD_CRYPT_DB is off), so the logins get exactly those.
    3. Creates the 32-bit ODBC user DSNs: login, character01, log01, RANKING_DBF.
    4. Creates the 'test' game account (password: test) if it does not exist.
    5. With -Start, launches the seven servers from Data\Program in order.

    If .env changes (first run), run build.ps1 afterwards so the servers pick it up.
    Needs a SQL Server instance where your Windows account is sysadmin, with mixed-mode authentication.

.PARAMETER SqlServer
    SQL Server instance. Default: DB_SERVER from .env, else localhost. Example: "localhost\SQLEXPRESS".
    An explicit value is saved back into .env.

.PARAMETER BackupDir
    Folder the SQL Server service can read; the .bak files are copied there (default: C:\SQLBackups).

.PARAMETER Force
    Restore the databases even if they already exist (this DESTROYS their current content).

.PARAMETER NewPassword
    Generate a fresh password for the "flyff" login and store it in .env.

.PARAMETER Start
    Start the seven servers (Data\Program\1. Account.exe ... 7. World.exe) at the end.

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File .\setup-server.ps1 -Start
#>
[CmdletBinding()]
param(
    [string]$SqlServer,
    [string]$BackupDir = 'C:\SQLBackups',
    [switch]$Force,
    [switch]$NewPassword,
    [switch]$Start
)

$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot

function Step($msg) { Write-Host "==> $msg" -ForegroundColor Cyan }
function Info($msg) { Write-Host "    $msg" }
function Warn($msg) { Write-Host "WARNING: $msg" -ForegroundColor Yellow }

# ---------------------------------------------------------------- .env (git-ignored secrets)
$envFile = Join-Path $root '.env'
function Read-DotEnv {
    $h = [ordered]@{}
    if (Test-Path $envFile) {
        foreach ($line in Get-Content $envFile) {
            if ($line -match '^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(.*?)\s*$' -and $line -notmatch '^\s*#') { $h[$Matches[1]] = $Matches[2] }
        }
    }
    return $h
}
function Write-DotEnv($h) {
    $text = "# Local secrets for the Flyff servers. Git-ignored - never commit this file.`r`n" +
            "# Read by setup-server.ps1 and build.ps1 (build.ps1 compiles these into a git-ignored header).`r`n"
    foreach ($k in $h.Keys) { $text += "$k=$($h[$k])`r`n" }
    [IO.File]::WriteAllText($envFile, $text)
}
$dotenv = Read-DotEnv
if (-not $SqlServer) { $SqlServer = if ($dotenv['DB_SERVER']) { $dotenv['DB_SERVER'] } else { 'localhost' } }

# ---------------------------------------------------------------- SQL helpers (Windows authentication)
function Invoke-Sql([string]$Sql, [string]$Database = 'master') {
    $cn = New-Object System.Data.SqlClient.SqlConnection("Server=$SqlServer;Database=$Database;Integrated Security=SSPI;TrustServerCertificate=True;Connect Timeout=10")
    try {
        $cn.Open()
        $cmd = $cn.CreateCommand(); $cmd.CommandText = $Sql; $cmd.CommandTimeout = 600
        $da = New-Object System.Data.SqlClient.SqlDataAdapter($cmd)
        $dt = New-Object System.Data.DataTable
        [void]$da.Fill($dt)
        return ,$dt
    } finally { $cn.Dispose() }
}
function SqlQuote([string]$s) { return $s.Replace("'", "''") }

# ---------------------------------------------------------------- 0. connectivity / rights
Step "Connecting to SQL Server '$SqlServer'"
try {
    $info = (Invoke-Sql "SELECT CAST(SERVERPROPERTY('InstanceDefaultDataPath') AS nvarchar(260)) dp, SERVERPROPERTY('IsIntegratedSecurityOnly') winonly, IS_SRVROLEMEMBER('sysadmin') sa, @@VERSION v").Rows[0]
} catch { throw "Cannot connect to '$SqlServer': $($_.Exception.Message)" }
if ($info.sa -ne 1)          { throw "Your Windows account is not sysadmin on '$SqlServer'." }
if ($info.winonly -eq 1)     { throw "'$SqlServer' only allows Windows authentication. Enable mixed mode (SSMS > Server Properties > Security) and restart the SQL service." }
$dataPath = $info.dp
Info (($info.v -split "`n")[0].Trim())

# ---------------------------------------------------------------- 1. restore databases
Step 'Restoring databases'
New-Item -ItemType Directory -Force $BackupDir | Out-Null
$databases = 'ACCOUNT_DBF', 'CHARACTER_01_DBF', 'LOGGING_01_DBF', 'RANKING_DBF'
foreach ($db in $databases) {
    $exists = (Invoke-Sql "SELECT COUNT(*) c FROM sys.databases WHERE name = N'$db'").Rows[0].c -gt 0
    if ($exists -and -not $Force) { Info "$db already exists - skipped (use -Force to restore over it)"; continue }

    $src = Join-Path $root "sql\$db.bak"
    if (-not (Test-Path $src)) { throw "Missing backup: $src" }
    $bak = Join-Path $BackupDir "$db.bak"
    Copy-Item $src $bak -Force

    $moves = foreach ($f in (Invoke-Sql "RESTORE FILELISTONLY FROM DISK = N'$(SqlQuote $bak)'").Rows) {
        $ext = if ($f.Type -eq 'L') { '_log.ldf' } else { '.mdf' }
        "MOVE N'$($f.LogicalName)' TO N'$(SqlQuote (Join-Path $dataPath "$db$ext"))'"
    }
    if ($exists) { Invoke-Sql "ALTER DATABASE [$db] SET SINGLE_USER WITH ROLLBACK IMMEDIATE" | Out-Null }
    Invoke-Sql "RESTORE DATABASE [$db] FROM DISK = N'$(SqlQuote $bak)' WITH REPLACE, $($moves -join ', ')" | Out-Null
    Invoke-Sql "ALTER DATABASE [$db] SET MULTI_USER" | Out-Null
    Info "restored $db"
}

# ---------------------------------------------------------------- 2. logins
# us_english matters: the stored procedures compare getdate() with 'yyyy-mm-dd' literals, which fail on day-first server languages.
function Set-DbLogin([string]$Name, [string]$Password, [string[]]$Databases) {
    $p = SqlQuote $Password
    Invoke-Sql @"
IF EXISTS (SELECT 1 FROM sys.server_principals WHERE name = N'$Name')
    ALTER LOGIN [$Name] WITH PASSWORD = N'$p', CHECK_POLICY = OFF, CHECK_EXPIRATION = OFF, DEFAULT_LANGUAGE = us_english
ELSE
    CREATE LOGIN [$Name] WITH PASSWORD = N'$p', CHECK_POLICY = OFF, CHECK_EXPIRATION = OFF, DEFAULT_LANGUAGE = us_english
"@ | Out-Null
    foreach ($db in $Databases) {
        Invoke-Sql @"
IF EXISTS (SELECT 1 FROM sys.database_principals WHERE name = N'$Name') DROP USER [$Name];
CREATE USER [$Name] FOR LOGIN [$Name];
ALTER ROLE db_owner ADD MEMBER [$Name];
"@ $db | Out-Null
    }
    Info "login $Name -> $($Databases -join ', ')"
}

Step 'Configuring the compiled-in login ("flyff") in .env'
$flyffUser = if ($dotenv['DB_USER']) { $dotenv['DB_USER'] } else { 'flyff' }
$flyffPw   = $dotenv['DB_PASSWORD']
if ($NewPassword -or -not $flyffPw -or $flyffPw -eq 'PASS') {
    $chars   = [char[]](48..57 + 65..90 + 97..122)
    $rng     = [Security.Cryptography.RandomNumberGenerator]::Create()
    $bytes   = New-Object byte[] 24; $rng.GetBytes($bytes)
    $flyffPw = -join ($bytes | ForEach-Object { $chars[$_ % $chars.Length] })
    Info "generated a new password for '$flyffUser'"
}
$newEnv = [ordered]@{ DB_SERVER = $SqlServer; DB_USER = $flyffUser; DB_PASSWORD = $flyffPw }
foreach ($k in $dotenv.Keys) { if (-not $newEnv.Contains($k)) { $newEnv[$k] = $dotenv[$k] } }     # keep any extra keys
$envChanged = (($newEnv.Keys | ForEach-Object { "$_=$($newEnv[$_])" }) -join "`n") -ne (($dotenv.Keys | ForEach-Object { "$_=$($dotenv[$_])" }) -join "`n")
if ($envChanged) { Write-DotEnv $newEnv; Info '.env written (git-ignored); rebuild needed: .\build.ps1' }
else { Info '.env already correct' }

Set-DbLogin $flyffUser $flyffPw $databases

Step 'Configuring the ODBC logins from the .ini files'
function Get-IniToken([string]$File, [string]$Key) {
    $text = Get-Content (Join-Path $root "Data\Program\$File") -Raw
    $m = [regex]::Match($text, "(?m)^\s*$Key\s+""([^""]+)""")
    if (-not $m.Success) { throw "$Key not found in Data\Program\$File" }
    return $m.Groups[1].Value
}
Set-DbLogin 'account'     (Get-IniToken 'Certifier.ini'      'DB_PWD_LOGIN')     @('ACCOUNT_DBF')
Set-DbLogin 'character01' (Get-IniToken 'DatabaseServer.ini' 'DB_PWD_CHARACTER') @('CHARACTER_01_DBF', 'RANKING_DBF')
Set-DbLogin 'log01'       (Get-IniToken 'DatabaseServer.ini' 'DB_PWD_LOG')       @('LOGGING_01_DBF',   'RANKING_DBF')

# ---------------------------------------------------------------- 3. ODBC DSNs (32-bit, current user)
Step 'Creating 32-bit ODBC user DSNs'
$driver = 'SQL Server Native Client 11.0'
if (-not (Get-OdbcDriver -Name $driver -Platform '32-bit' -ErrorAction SilentlyContinue)) {
    Warn "ODBC driver '$driver' (32-bit) is not installed - the DSNs cannot be created."
} else {
    $dsns = [ordered]@{ 'login' = 'ACCOUNT_DBF'; 'character01' = 'CHARACTER_01_DBF'; 'log01' = 'LOGGING_01_DBF'; 'RANKING_DBF' = 'RANKING_DBF' }
    foreach ($name in $dsns.Keys) {
        Remove-OdbcDsn -Name $name -Platform '32-bit' -DsnType 'User' -ErrorAction SilentlyContinue
        Add-OdbcDsn -Name $name -DriverName $driver -Platform '32-bit' -DsnType 'User' -SetPropertyValue @("Server=$SqlServer", "Database=$($dsns[$name])") | Out-Null
        Info "DSN $name -> $($dsns[$name])"
    }
    Info 'These are USER DSNs: start the servers from this Windows account.'
}

# ---------------------------------------------------------------- 4. test account
Step "Creating the 'test' game account (password: test)"
$hasTest = (Invoke-Sql "SELECT COUNT(*) c FROM ACCOUNT_TBL WHERE account = N'test'" 'ACCOUNT_DBF').Rows[0].c -gt 0
if ($hasTest) { Info "account 'test' already exists" }
else {
    Invoke-Sql "EXEC dbo.usp_CreateNewAccount @account = N'test', @pw = N'89d1ed22aac58f5bbea53b2fde81a946'" 'ACCOUNT_DBF' | Out-Null
    Invoke-Sql "UPDATE account_tbl_detail SET m_chLoginAuthority = 'Z' WHERE account = N'test'" 'ACCOUNT_DBF' | Out-Null
    Info "account 'test' created (login authority Z)"
}

# ---------------------------------------------------------------- 5. verify the connections like the servers do
Step 'Verifying logins over ODBC (32-bit)'
$tests = @(
    @{ Dsn = 'login';       User = 'account';     Token = (Get-IniToken 'Certifier.ini' 'DB_PWD_LOGIN') },
    @{ Dsn = 'character01'; User = 'character01'; Token = (Get-IniToken 'DatabaseServer.ini' 'DB_PWD_CHARACTER') },
    @{ Dsn = 'log01';       User = 'log01';       Token = (Get-IniToken 'DatabaseServer.ini' 'DB_PWD_LOG') }
)
# the servers are 32-bit, so probe with 32-bit PowerShell (a script file avoids command-line quoting problems)
$probeFile = Join-Path $env:TEMP 'flyff-odbc-probe.ps1'
@'
param($dsn, $user, $pw)
try {
    $c = New-Object System.Data.Odbc.OdbcConnection("DSN=$dsn;UID=$user;PWD=$pw")
    $c.Open(); $m = $c.CreateCommand(); $m.CommandText = 'SELECT DB_NAME()'
    "OK:" + $m.ExecuteScalar(); $c.Close()
} catch { "ERR:" + $_.Exception.Message }
'@ | Set-Content -Path $probeFile -Encoding ASCII
$ps32 = Join-Path $env:WINDIR 'SysWOW64\WindowsPowerShell\v1.0\powershell.exe'
foreach ($t in $tests) {
    $res = (& $ps32 -NoProfile -ExecutionPolicy Bypass -File $probeFile $t.Dsn $t.User $t.Token) -join ' '
    if ($res -like 'OK:*') { Info "DSN $($t.Dsn) / $($t.User): $res" } else { Warn "DSN $($t.Dsn) / $($t.User): $res" }
}
Remove-Item $probeFile -ErrorAction SilentlyContinue

# ---------------------------------------------------------------- 6. optionally start the servers
if ($Start) {
    Step 'Starting the servers in order'
    $program = Join-Path $root 'Data\Program'
    $names   = '1. Account.exe', '2. Certifier.exe', '3. Database.exe', '4. Core.exe', '5. Login.exe', '6. Cache.exe', '7. World.exe'
    foreach ($n in $names) {
        $exe = Join-Path $program $n
        if (-not (Test-Path $exe)) { throw "$exe not found - run .\build.ps1 first." }
        if (Get-Process -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq $exe }) { Info "$n already running"; continue }
        $p = Start-Process -FilePath $exe -WorkingDirectory $program -PassThru
        Start-Sleep -Seconds ($(if ($n -like '7*') { 25 } else { 7 }))
        $p.Refresh()
        if ($p.HasExited) { Warn "$n exited right away - see Data\Program\Log\ for the reason."; break }
        Info "$n running ($($p.MainWindowTitle))"
    }
}

Step 'Setup finished.'
if ($envChanged) { Warn '.env changed - run .\build.ps1 before starting the servers.' }
