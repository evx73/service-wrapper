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
