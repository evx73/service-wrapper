# Service Wrapper

Native Windows C++ service wrapper, derived from [SG PersistantService](https://www.securedglobe.net) by Secured Globe, Inc. Original copyright and LGPL licence retained.

## Current status

Development build, not approved for production deployment. Windows x64 CI [run #62](https://github.com/evx73/service-wrapper/actions/runs/51783342627) passed 25 native tests, concurrent background lifecycle, protected registry ownership and writable-wrapper rejection tests. A disposable test on an active Windows desktop verified interactive launch as the intended user, child restart, stop cleanup and service deletion. Legacy log-file cleanup failed; file logging has been removed in a subsequent commit pending regression testing. Token elevation and logoff cleanup remain unverified.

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

Background applications run as LocalService. Interactive services use LocalSystem to obtain the ordinary non-elevated token of a single unambiguous active session. The installer requires the wrapper under Program Files with administrator-controlled ownership and permissions and rejects reparse-point descendants. Per-service registry configuration has a protected DACL granting SYSTEM and Administrators full access and LocalService read access. Install from an elevated terminal; protect the installation directory and executable before registering the service. Cross-session launch has been verified on an active Windows desktop; independent token-elevation and logoff validation remain outstanding.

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
