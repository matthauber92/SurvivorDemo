# SurvivorDemo

## GameAPI development profiles

Use UE 5.8 and the Visual Studio C++ game workload. With the editor closed, build from the project root in PowerShell. Replace the engine path if needed.

```powershell
& "$HOME/Epic Games/UE_5.8/Engine/Build/BatchFiles/Build.bat" UnrealEditor Win64 Development "-Project=$pwd/SurvivorDemo.uproject" -WaitMutex
```

GameAPI is enabled by its plugin descriptor. Start the GameBackend Compose stack using its README. Open `/Game/Survivor/Maps/Lvl_Armory`, set Play to Listen Server, two players and one process. Focus a game viewport with inventory closed and press **F7**. Check API tests readiness. Select Login Matt on the host and Login Nick in the guest window. Verify distinct IDs. Enter a name, click Save name and Refresh. Close returns control without signing out. Logout revokes that session. Restart the editor and sign in again to retrieve the same ID and saved name. If the server stops, requests time out without stopping play. Restart the stack and Refresh. Offline logout clears only the local token until server expiry.

### Blueprint usage

Get Game Instance Subsystem → GameAPISubsystem from the local world. Bind On Request Finished (success, message) and On Profile Changed (profile) before calling Dev Login, Refresh Profile, Update Display Name, Check Connection or Logout. Use Is Busy to serialize requests. Read Status for connectivity, Is Authenticated for a usable session and Profile for ID, display name, creation and last login. Empty profile indicates logout or rejected session. Unbind when the widget is destroyed. The panel is development-only. No gameplay Blueprint edits are required.

Each GameInstance holds its token only in memory. Never replicate the token, enable verbose HTTP tracing on a signed-in client or save it to a profile. The game server still runs simulation. This development identity is not proof of ownership for game RPCs or a dedicated server. A production provider will need verified credentials and a separate server trust flow.

Optional local configuration in Game.ini (no secrets)

```ini
[/Script/GameAPI.GameAPISubsystem]
BaseUrl=http://127.0.0.1:5080
TimeoutSeconds=6
```

Use only the default loopback address or a trusted HTTPS base URL without a path, query or credentials. For separate PCs use an already approved authenticated private tunnel from Nick's loopback port 5080 to Matt's loopback API as described in GameBackend README. Do not expose the development login or PostgreSQL. Connect to the game listen server separately. No inventory, equipment or campaign state is sent.
