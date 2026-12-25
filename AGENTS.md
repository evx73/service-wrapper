# Development instructions

## Objective
A single native Windows service wrapper executable for interactive and background applications. Preserve upstream copyright and LGPL licence.

## Constraints
- Prefer existing native Windows APIs and static runtime; no external runtime dependencies or intermediary launcher.
- Support independent named service instances, executable arguments and working directory.
- Use process handles and dedicated Job Objects for lifecycle management; verify cross-session behaviour.
- Interactive children must run with the intended ordinary user token, not elevated or SYSTEM credentials.
- Protect privileged service binaries and configuration with administrator-controlled permissions. Never execute user-writable configuration as SYSTEM.
- Do not introduce unnecessary settings, dependencies or arbitrary tuning parameters.
- Keep changes incremental and verify Windows x64 builds and tests. Do not install or migrate live services without explicit approval; use disposable test applications.
- Document decisions, known limitations and actual verification results.

## Baseline
Upstream source commit: 60c9de389e56cc3f012a40bf7b1278965f66b1e5.
Build commit: 254c72c94aa1df2c6ef000f29ac4434cc6199061.
GitHub Actions run 51754805497: Release x64 service build succeeded, 0 errors, 2 C4996 warnings (freopen and gmtime). Artifact 17836333469. GitHub Actions run 51756225571 (commit 9a41aae7dfa54bb7284a9a4cd269a03963d50473): service and native tests compiled, 31/31 tests passed, zero compiler errors. Both builds report the two upstream C4996 warnings. Actual interactive service runtime behaviour remains unverified.
