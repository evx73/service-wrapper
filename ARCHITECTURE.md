# Architecture

## Upstream audit
Source baseline 60c9de389e56cc3f012a40bf7b1278965f66b1e5, SG_PersistantService.cpp.
- ServiceMain (770) waits for user login before reporting running, then waits for stop without explicit child cleanup.
- ImpersonateActiveUserAndRun (598) and Run (812) duplicate interactive launch paths and inspect linked tokens.
- RunHost (1185) launches the managed application from the intermediate launcher.
- S_WndProc (1252) uses WM_TIMER and process-name matching (1307-1319), not owned process identity.

## Target
One native service process directly supervises one configured application per named service instance. Interactive launch uses the intended ordinary session user token. Background launch uses an explicitly configured service identity. Use an owned process handle, a dedicated session-compatible Job Object, and stop/session-change events. Create the child suspended, assign it to the job, then resume; fail safely if assignment fails. Keep service responsive when no user is logged in. Stop and logoff must clean up owned children, never unrelated processes. Privileged configuration and binaries must be administrator-controlled.

Remove the intermediate launcher, window timer, global executable-name scan and linked-admin-token selection only after replacement tests exist. Retain upstream licence and history. No live service migration before disposable runtime validation.

This is a design decision, not a claim that the target implementation is complete.

## Verified checkpoint
Commit d72da30e4c2a640b5ac7405e9c7db590dc9f174b, Windows CI run 51756736757: both builds zero warnings/errors, 34/34 tests passed. Preparatory fixes cover CRT calls, exact command recognition, dynamic path quoting, missing application rejection and raw argument boundaries. Installation and actual interactive supervision remain untested. The next implementation milestone is owned process/job lifecycle, not further cosmetic cleanup.


## Native process ownership checkpoint

Build 51762466822 (commit 04ac5c94fff10c7384ff7bd40dea24dc0a6aa679): 39/39 tests passed; both x64 Release builds reported zero warnings and errors. OwnedProcess now supports suspended creation, dedicated kill-on-close jobs, resumption, handle monitoring and background launch. Tests verify same-session termination, exit codes and missing executable handling. The interactive CreateProcessAsUserW branch is compiled but not runtime-tested. The existing service still uses its legacy watchdog; no live service was installed or migrated.


## Direct supervisor integration checkpoint

Commit 6ad8474a42d65f33d406448022b872c8ba063c47, Windows build 51765954953: 39/39 tests passed, zero warnings/errors. ServiceMain now supervises the application directly via OwnedProcess, reports running without waiting for logon, and receives session-change events from the control handler. Only a single unambiguous active session with a non-elevated token is accepted. Existing 10-second watchdog interval is reused for retry. Legacy registry path and legacy helper functions remain. Actual SCM startup/stop, cross-session launch, logoff cleanup, configuration ACLs and named instances remain unverified; do not deploy to live services yet.


## Named background service verification

Windows CI run 51767913869 (commit 2f9479977807b01d2ddc131d1a9acf35f686dc44) passed 41 native tests with zero compiler warnings/errors and a disposable SCM service lifecycle test: installation, start, ping child launch, forced child termination, automatic restart, service stop, child cleanup and service deletion. Configuration is stored per service under HKLM\\SYSTEM\\CurrentControlSet\\Services\\<NAME>\\Parameters. Background mode currently runs as LocalSystem. Interactive cross-session launch, ACL enforcement and simultaneous independent instances remain unverified. No live deployment performed.

## Pruned implementation checkpoint

Windows CI [run 51783140098](https://github.com/evx73/service-wrapper/actions/runs/51783140098), commit 2cfc2ed1970f8766cddbfaf932f9e2d478bc3d91: 25/25 native tests passed, zero warnings/errors, both runtime smoke tests completed and executable artifact uploaded. Legacy intermediate launcher, window watchdog, linked-token selection and unused dependencies have been removed. Background mode runs as LocalService; simultaneous independent instances, child restart and stop cleanup are verified. The installer rejects writable wrapper binaries and requires protected Program Files descendants. Registry configuration has a protected DACL. Commit 53d2f5a explicitly sets Administrators as owner; its build and background smoke test passed, with explicit ownership assertions added separately in cbd3806 (verification pending). Earlier checkpoints above are historical, not current behavior.

Actual interactive child launch, ordinary-user identity, restart and logoff cleanup remain unverified: the hosted runner did not produce an interactive child. No live service migration or production approval has occurred.

## Registry and interactive desktop verification

CI run 51783342627 (cbd3806) passed 25/25 native tests, zero warnings/errors, both background instances and registry ownership assertions. Both registry descriptors showed Administrators ownership and protected DACL with SYSTEM/Administrators full access and LocalService read access. Artifact 17846534529 was downloaded to the authorized Windows laptop. On 25 December 2026 a disposable interactive service launched ping.exe as the intended desktop user in session 1, restarted after forced child termination (12036 to 15824), stopped both children and was successfully deleted. The installation directory cleanup failed on the legacy SYSTEM-created log.txt; commit 11c2230 removes file logging, pending regression verification. The residual directory still existed at last inspection. Actual token elevation and logoff cleanup remain unverified. No existing service was modified.

### Final desktop regression — build #68

CI run 51787031478 (ccc3fc1) passed all stages including the zero-wait Reset regression. On 25 December 2026 the downloaded executable (SHA256 7B950E0FFCF5C62143F2089494F117A926122C769342AEEE86F27000FBF97E75) launched the intended user in session 1 with TokenElevation=0, restarted PID 16528 as 36072, and terminated the child before SCM reported Stopped. Service deletion and installation directory removal passed. Independent inspection confirmed zero disposable services, zero test child PIDs and no build #68 installation directory. The old build #62 directory remains pending administrator cleanup. Logoff/session-transition behavior remains untested. Existing services were not modified.
