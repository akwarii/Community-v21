## 🚀 Flyff Community v21 Source Project
We're thrilled to announce the launch of our new **Flyff source** on GitHub! This project is being built with a strong focus on community, quality, and giving back to the game we all love.

### ⭐ Why This Project?
This Flyff source is the **flagship open-source release** of the **NukeZero** development collective. We are a team committed to supporting development across multiple classic games, and we believe the best work happens collaboratively.

> **Our Legacy:** For those who remember the past, **our staff** are the same developers who evolved the original **Lodelight** project into **NukeZero**. This new open-source initiative is a **direct extension of that lineage**, bringing the lessons and passion from those projects into this new, community-driven era.

### 💻 Core Technologies
This project relies on the following core technologies. We encourage contributors to familiarize themselves with these platforms.

![Cplus](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=C%2B%2B&logoColor=white) ![MSSQL](https://img.shields.io/badge/Microsoft_SQL_Server-CC2927?style=for-the-badge&logo=microsoft-sql-server&logoColor=white)

### ⚠️Required Development Environment
To compile and run this source, you will need the following specific versions:
* **Compiler:** **Visual Studio 2022 Community**
* **Database:** **Microsoft SQL Server 2019**

### 🛠️ Build and Run
All scripts are PowerShell, run from the repository root (`powershell -ExecutionPolicy Bypass -File .\<script>`):
1. **Assets.** The art (icons, models, music, themes, worlds) is not in the repository. Put the asset download into `Data/Resource/Assets/`
   (an older flat download: run `migrate-assets.ps1`). The client needs the new-UI theme as `Assets/Theme/English`
   (`scripts/dev/build-english-theme.ps1` builds it); `check-resources.ps1 -Assets` lists the asset files the code names that are missing.
2. **Database:** `setup-server.ps1` restores the databases from `sql/*.bak`, creates the logins and ODBC data sources and the game account `test` / `test`
   (secrets go to the git-ignored `.env`).
3. **Build:** `build.ps1` builds the libraries, the seven servers, `WorldDialog.dll`, the client and the launcher (Win32 toolset v143) and copies the
   binaries to `Data/Program` (servers) and `Client` (Neuz, Launcher).
4. **Start:** `setup-server.ps1 -Start` starts the servers in order (or run `Data/Program/1. Account.exe` ... `7. World.exe` yourself), then `Client/Launcher.exe`
   (settings in `Client/launcher.toml`) or `Client/Neuz.exe` with `Data/Resource` as the working directory.
5. **Data and tools:** the game data is typed CSV/TOML under `Data/Resource` (layout and conventions: `CLAUDE.md`), the text catalog is `Data/Resource/Text/<language>/`.
   The content editors are [ATools](Source/ToolSource/ATools) (`scripts/data/export-legacy.py` writes the formats they read, `import-legacy.py` brings back what they save).
   `Source/README.md` describes the source layout, `Source/GameSource/Launcher/README.md` how to publish a client package, `CHANGELOG.md` what changed.

### 🤝 Contributions: Get Involved!
This isn't just our project—it's yours! Community contributions will be the **backbone** of this source.

We are currently building a comprehensive system on our upcoming website to manage all code submissions and bug reports.

> ⚠️ **Important:** The website must be complete before we can formally accept contributions or bug reports. We will open up this GitHub repository for direct code submissions and Issues once the infrastructure is ready.

The best way you can help **right now** is by showing your support:

* **Star the Repository:** Give us a **star** to help us build visibility and community momentum!
* **Explore the Code:** Dive into the source and familiarize yourself with the structure for future contributions.

We rely on the expertise and passion of the community, and we look forward to integrating your feedback and code once our full infrastructure is ready.

**Together, we'll build the best Flyff source and the next generation of classic game development.**

### 🌐 The Website & Community Hub (Coming Soon!)
Our dedicated project **website** is being built to serve the entire NukeZero community, covering all the games we support.

The site will be the central hub for our efforts, offering:
* **Information & Documentation:** Detailed guides on compiling, setting up, customizing the source, and a deep-dive into the core architecture.
* **Releases:** Official download links and notes for stable source releases, patches, and updates.
* **Roadmaps:** See what features and fixes we're currently prioritizing across projects.
* **Contribution Hub:** The main platform for submitting and tracking all community code contributions and bug reports.

We will update this repository with the link to the website as soon as it goes live!

### 📂 External Resources & Files
You can quickly access the most latest complete files, and other resources via our Google Drive:
* [**Flyff v21 Source Files (Google Drive)**](https://drive.google.com/drive/folders/17MBCQaevXxqptTPIMAzJZk2iZwspVYjH?usp=sharing)

### 🧑‍🤝‍🧑 Contributors
* [@NukeZero](https://www.github.com/nukezero)