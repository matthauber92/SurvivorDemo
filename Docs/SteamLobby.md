# Lazarus squad lobby (Windows development)

Use the same SurvivorDemo revision on both PCs, UE 5.8 and the Visual Studio C++ game workload. This prototype runs as a development game process. The usual editor maps and multiplayer defaults are unchanged. Build from the project root with the editor closed.

```powershell
& "$HOME/Epic Games/UE_5.8/Engine/Build/BatchFiles/Build.bat" UnrealEditor Win64 Development "-Project=$pwd/SurvivorDemo.uproject" -WaitMutex
```

## Steam friend check

1. Sign in on separate PCs with Steam accounts that are friends. Enable the overlay. Both PCs need Steam's development test app 480 (Spacewar). This shared ID is for testing only.
2. Matt runs `./Tools/StartSquad.ps1 Host`. Nick runs `./Tools/StartSquad.ps1 Guest` **before** accepting the invite. Use `-Engine 'D:/.../UE_5.8/Engine'` to override the installation path.
3. Once the private squad is available, Matt presses **F9** and selects Nick in Steam. Nick accepts in the running game. Verify both screens show the same roster. The third seat is optional. A fourth player should see **Squad full**. Exit the game to leave.
4. Press **R** on each PC. Unready once to verify Start is unavailable. With two or three players all ready, the host presses **Enter** to travel together to the island. New joins are closed on launch.

The lobby uses a private Steamworks lobby, SteamSockets, friend and lobby membership checks, and a three-seat server limit. The Steam overlay must work in both game processes. This is not production authentication. No public listing, backend, port forwarding or firewall change is needed. If the host exits, restart the session. Cold invite launch and host migration are outside this prototype.

## Local smoke check

Run `./Tools/StartSquad.ps1 LocalHost` and then `./Tools/StartSquad.ps1 LocalGuest` in another shell on the same machine. These use loopback UDP 17777 and no Steam. They test replication and travel only. Use the controls above. The lobby displays the existing Survivor base mannequin and standing idle without loading inventory gameplay. Island travel explicitly selects BP_InteriorTestGameMode with BP_InteriorSurvivor. No map package is edited.
