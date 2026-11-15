BugTrap 1.4.2.0 (IntelleSoft, https://github.com/bchavez/BugTrap), MIT license.
Only what the build uses is kept: the public headers (BugTrap.h and the three it includes) and the prebuilt
libs/BugTrap.lib/.dll (x86) and libs/BugTrap-x64.lib/.dll (x64). The library source was never built here and was removed
(it is in git history before the ThirdParty cleanup).
Used by Source/LibrarySource/bugtrap (FLBugTrapper). FLBugTrapper::Install is not called today, so BugTrap is linked but
inactive; the x64 plan (PROPOSAL_64BIT.md) makes it the crash handler of the client.
