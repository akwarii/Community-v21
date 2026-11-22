spdlog 1.17.0 (https://github.com/gabime/spdlog, tag v1.17.0, commit 79524ddd08a4ec981b7fea76afd08ee05f83755d), MIT license
(see LICENSE). It bundles fmt 12.1.0 (include/spdlog/fmt/bundled, MIT license, notice in its files).
Source archive: https://github.com/gabime/spdlog/archive/refs/tags/v1.17.0.zip, 364,388 bytes,
SHA-256 B11912A82D149792FEF33FABD0503B13D54AEAC25C1464755461D4108EA71FC2.
Kept: include/ (the header-only library, unmodified) and LICENSE.

Used header-only by Source/LibrarySource/logging/FLLogFacade.cpp, the only file that includes it (the game code keeps the
FLERROR_LOG/FLINFO_LOG/... macros of FLLogFacade.h). That file defines FMT_UNICODE 0 (the sources are not compiled with
/utf-8) and its own SPDLOG_LEVEL_NAMES (the old level names in the log lines).
