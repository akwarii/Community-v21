# Proposal: securing the login, the stored passwords and the server secrets

Status: DRAFT (2026-12-04), nothing changed yet. Based on reading the login path end to end (client, Certifier, Account, Login,
Database, World servers, the `ACCOUNT_DBF` procedures) after the crypto library moved to Windows CNG (`3d661384`). That move
changed the implementation, not the protection: everything below was already true before it.

## 1. How a login works today

1. The client builds `MD5("kikugalanet" + password)` as 32 hex digits (`CNeuzApp::HashMD5`, salt `Settings::NEUZ_PHASH` in
   `all/Dekane.hpp`; with `encrypt_password` off in the config the plain password is used instead).
2. It sends the account and that hash to the Certifier, AES-128-CBC encrypted with a key compiled into both programs
   (`"dldhsvmflvm"`, zero IV: `Neuz/DPCertified.cpp`, `Certifier/DPCertifier.cpp`).
3. The Certifier calls `LOGIN_STR(account, hash, ip)`, which compares the hash with `ACCOUNT_TBL.password varchar(32)` by equality.
   Accounts are created with that same hash (`usp_CreateNewAccount @pw`, see `sql/Account (Optional).sql`).
4. The Account server hands out `dwAuthKey`, a 32-bit `xRandom` value (non-cryptographic, clock seeded: `AccountServer/account.cpp`).
5. The client then sends the account **and the hash again, without AES** to the Login server (player list, character creation:
   `Neuz/DPLoginClient.cpp`), which forwards it to the Database server, and to the game server when it enters the world
   (`Neuz/DPClient.cpp` `SendJoin`). `SendCloseExistingConnection` sends it to the Certifier without AES too, and the web box puts
   it in its POST data (`Neuz/WebBox.cpp`).
6. All packets are XOR-scrambled with a fixed table and checked with CRC32 (`network/FLStreamProtocol.cpp`): no secrecy, no
   tamper protection.
7. The second password (bank PIN, 4 digits, optional since `c3f88af2`) and the character-deletion key are checked against the
   database by number or by the same MD5 scheme.

## 2. What an attacker can do today

| # | Weakness | Consequence |
|---|---|---|
| W1 | The stored value is exactly what the client sends | Anyone who reads `ACCOUNT_TBL` (a backup, a SQL injection, a leaked `.bak`) can log in to every account without cracking anything. |
| W2 | MD5 with one fixed salt for everyone | One precomputed table cracks all accounts at once; MD5 is fast to brute-force. |
| W3 | The AES key is in the client | Anyone with the client decrypts captured logins; the AES layer is obfuscation. |
| W4 | The hash is re-sent without AES to the login and game servers and the web | Anyone on the network path reads it and logs in (see W1); no client needed. |
| W5 | Fixed XOR + CRC32 on all traffic | Packets can be read and changed on the path. |
| W6 | Unlimited password guessing | `CLoginLimit` allows `INT_MAX` per second and `SetLimitation` ignores its argument; no per-account or per-IP lockout. `LOGIN_STR` also says whether an account exists ("Account Not Exists"), which helps guessing. |
| W7 | Predictable 32-bit session key | `dwAuthKey` comes from `xRandom`; it travels in clear and links the login steps. |
| W8 | Database passwords in tracked files | The server `.ini` files (tracked in git) hold the SQL passwords as 3DES tokens with a key compiled into the servers, and `setup-server.ps1` creates the SQL logins `account`, `character01` and `log01` with the token text from those files as password: every install from this repository has the same passwords for them (only the `flyff` login of `.env` is random per install). |
| W9 | Secrets in logs | `Certifier/DBManager.cpp` writes account, password hash and session password to the log when `LOGIN_STR` fails to run. |
| W10 | PIN and deletion key | 4-digit PIN, sent and checked like the password: brute-forceable, readable on the path. |

Also found: in `CNeuzApp` password handling for `LANG_JAP` the code dereferences `pWndLogin` exactly when it is null (`Neuz/Neuz.cpp`
around line 1250). Not a security issue on the English server, a crash bug for Japanese clients.

## 3. Goals and non-goals

Goals: a database leak does not give away passwords or logins (W1, W2); nobody on the network path can read a password or anything
that works as one (W3, W4, W7); guessing is slowed to the point of being useless (W6); no secret in tracked files or binaries
(W8); no secret in logs (W9).

Not in scope here (each can be a later step): encrypting all game traffic (W5: the protocol is per-packet and IOCP based, see the
networking move after the 64-bit port), anti-cheat, the website and its account registration (it must follow the new account
procedure, section 4.2), two-factor authentication.

## 4. Plan, in steps (each one ends with build + smoke + client login; client and servers ship together through the launcher)

### Step 0: quick fixes, no protocol or database change (~1 day)
- Never log password, hash or session password (W9): log account and error code only.
- Real login throttling in the Certifier (W6): per IP and per account (for example 5 failures per minute, then a growing delay),
  in memory; `LOGIN_STR` errors 1 and 2 answer the client with the same message.
- `dwAuthKey` from `BCryptGenRandom` instead of `xRandom` (W7, partially: still 32 bits on the wire until step 3).
- `setup-server.ps1` generates a random password per SQL login on each new install instead of using the tracked tokens (W8,
  partially), and tells existing installs how to rotate them.
- Fix the `LANG_JAP` null dereference.

### Step 1: password storage (W1, W2) (~2-3 days)
- New columns in `ACCOUNT_TBL`: `password_hash varchar(200)` holding `pbkdf2-sha256$<iterations>$<salt>$<hash>` (PBKDF2 from
  `BCryptDeriveKeyPBKDF2`, random 16-byte salt per account; Argon2id would need a new library, PBKDF2 is in Windows). Iterations
  sized so a login costs ~50-100 ms on the server (to measure; the Certifier runs logins on its DB worker threads, not the network
  thread).
- The Certifier verifies: if `password_hash` is set, PBKDF2 over the password; else the legacy MD5 comparison, and on success it
  writes `password_hash` and clears `password` (migration on next login). Needs the plain password at the Certifier: step 2.
- `usp_CreateNewAccount` takes the new format (a small helper script computes it for the `test` account and for admins).
- Decision for the user: how long to keep accepting legacy MD5 accounts (until all active players logged in once, then a forced
  reset for the rest).

### Step 2: a protected login packet (W3, W4) (~3-4 days)
- The Certifier gets a key pair (ECDH P-256 in CNG) generated by `setup-server.ps1`, the private key protected with DPAPI on the
  server, the public key published in the client package (`launcher.toml` or a file next to Neuz; public, safe to ship).
- The client creates a one-time key pair per login, derives a key with the server's public key (ECDH + HKDF) and sends the
  password (plain, not MD5) sealed with AES-256-GCM, with the account and a timestamp/nonce as authenticated data (no replay).
- The fixed AES key and the client-side MD5 go away. The certifier connection is the only place a password ever travels.
- Alternative considered: TLS (Schannel) on the certifier socket. Stronger by design but much more work in the custom IOCP layer
  and a certificate to manage; the sealed packet gives the same protection for the password with far less change. Decision for
  the user, see section 6.

### Step 3: a session token instead of the password (W4, W7, W10 partially) (~3-5 days)
- After a successful login the Account server issues a 128-bit random token (CNG), bound to account and IP, valid a few minutes
  and single use per step; the client sends it to the Login and game servers instead of the hash, and the servers check it with
  the Account server like `dwAuthKey` today.
- Remove the password from `SendGetPlayerList`, `SendCreatePlayer`, `SendJoin`, `SendCloseExistingConnection` and the web box
  POST data (the web box gets a token of its own or is dropped, it points at the old publisher's site).
- PIN and deletion key go through the sealed channel of step 2 and are throttled like passwords; keeping a 4-digit PIN at all is a
  user decision.

### Step 4: server secrets (W8) (~1 day)
- SQL passwords from `.env`/DPAPI only; the 3DES tokens leave the tracked `.ini` files, `GetPWDFromToken` and the 3DES config
  file encryption (`FLFileEncryption`, a fixed key: obfuscation) go (or stay only to read old files once).

## 5. Effort and order
About 10-14 days in total. Step 0 is independent and can start now. Step 1 needs step 2 (the server needs the plain password to
build the new hash), so steps 1 and 2 land together; step 3 follows; step 4 is independent. Every step changes packets or tables
that the 64-bit port also touches (`CAr` serialization, `PROPOSAL_64BIT.md` step 2): agree the order with that session; doing the
packet changes after the 64-bit wire-format work avoids doing them twice.

The login keystroke sequence of `scripts/dev/client-run.ps1` and the `drive-client` skill (password, Enter, Enter, Enter) must keep
working, or be updated in the same commit.

## 6. Decisions for the user
1. Login protection: sealed login packet (recommended) or TLS on the certifier connection.
2. Legacy accounts: migrate on next login, and after how long force a reset of the accounts that never logged in again.
3. The 4-digit PIN: keep (behind throttling), make longer, or drop.
4. The web box (`WebBox.cpp`, old publisher URLs): give it a token or remove it.
5. Order relative to the 64-bit port.
