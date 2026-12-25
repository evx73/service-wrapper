# Service Wrapper

Native Windows C++ service wrapper, derived from [SG PersistantService](https://www.securedglobe.net) by Secured Globe, Inc. Original copyright and LGPL licence retained.

## Current status

Development build, not approved for production deployment. Windows x64 CI run [51769641586](https://github.com/evx73/service-wrapper/actions/runs/51769641586) passed 41 native tests, concurrent background service lifecycle tests, and interactive service startup/stop. Actual interactive child launch remains unverified.

## Usage

From an administrator terminal, using an administrator-controlled installation directory:

```powershell
SG_PersistantService.exe install NAME background EXE WORKDIR [ARGS]
SG_PersistantService.exe install NAME interactive EXE WORKDIR [ARGS]
sc.exe start NAME
sc.exe stop NAME
sc.exe delete NAME
```

ARGS is one optional raw command-line string. Installation registers an automatic-start service but does not immediately start it. Each service has separate configuration under HKLM\SYSTEM\CurrentControlSet\Services\NAME\Parameters.

## Security restrictions

Background applications currently run as LocalSystem. Do not use this build with user-writable binaries, scripts, dependencies, working directories or configuration. In particular, do not point a LocalSystem service at a repository under a normal user's AppData. The installer does not yet enforce these restrictions. Interactive mode requests the ordinary non-elevated token of a single unambiguous active session; actual cross-session execution is not yet verified.

## Build

Windows x64 Release builds and tests run in GitHub Actions using Visual Studio 2022 and the Windows SDK. The native executable uses the static C++ runtime. See ARCHITECTURE.md for implementation and verification details.

## License

This project is licensed under the **GNU Lesser General Public License v2.1**. See [LICENSE](LICENSE) for the full text.

---

## Author & links

- **Author:** Michael Haephrati — [haephrati@gmail.com](mailto:haephrati@gmail.com)
- **Organization:** [Secured Globe, Inc.](https://www.securedglobe.net)
- **Article:** [article in Secured Globe, Inc. blog](https://www.securedglobe.net/single-post/thank-you-for-your-service)
- **Repository:** [github.com/securedglobe/PersistantService](https://github.com/securedglobe/PersistantService)

---

## Related projects

SG PersistantService is a **standalone Windows utility**. It is not wired to other Secured Globe products (e.g. Scrubber, SG_SqliteServer) in this repository, but it can be used to keep any Win32 desktop executable running persistently by substituting your application's path in the install command.

## Unit tests

`SG_PersistantService.Tests` is a Visual Studio C++ unit-test project. It calls the production helpers (service name and command-line parsing, registry string I/O, status reporting, and window-message handling) and does not install or start the Windows service.

```powershell
msbuild SG_PersistantService.Tests\SG_PersistantService.Tests.vcxproj /p:Configuration=Debug /p:Platform=x64
vstest.console SG_PersistantService.Tests\bin\x64\Debug\SG_PersistantService.Tests.dll
```
