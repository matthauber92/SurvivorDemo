# Lazarus squad lobby (Windows development)

Use the same SurvivorDemo revision on both PCs, UE 5.8 and the Visual Studio C++ game workload. This prototype runs as a development game process. The usual editor maps and multiplayer defaults are unchanged. Build from the project root with the editor closed.

```powershell
& "$HOME/Epic Games/UE_5.8/Engine/Build/BatchFiles/Build.bat" UnrealEditor Win64 Development "-Project=$pwd/SurvivorDemo.uproject" -WaitMutex
```

## Launch without PowerShell

Double-click **Tools/StartSquad.cmd**. Choose **H** for the Steam host or **G** for the Steam guest. Choose **1** or **2** only for loopback host or guest. Those modes deliberately disable Steam. Do not paste the launch arguments individually or change execution policy.

In Steam mode the top line shows the persona of the signed-in Steam client. This is a development identity, independent of backend profiles. Wait for **Invites ready** on the host. The overlay may need a few seconds. If unavailable, enable it in Steam settings and relaunch with Steam already signed in. Both players should use the same revision and run the game at the same privilege level as Steam. The Lobby shows the squad alongside Steam Friends. F9 toggles the roster. Select Settings for voice, sound and frame limit. Loadout and Character are disabled. Choose Online or Offline. Filter by name or click Refresh. Offline entries are read-only. Escape closes the roster. Only the host can send lobby invites. To become Steam friends first, click **Add Steam Friend** with the overlay enabled. Enter their friend code in Steam and send the request there. Once accepted, refresh the Online list and click **Invite**. A Steam friend request alone does not invite anyone to the lobby.

## Steam friend check

1. Sign in on separate PCs with Steam accounts that are friends. Enable the overlay. Both PCs need Steam's development test app 480 (Spacewar). This shared ID is for testing only.
2. Matt chooses **H** and Nick chooses **G** in the launcher (PowerShell equivalents are `./Tools/StartSquad.ps1 Host` and `./Tools/StartSquad.ps1 Guest`) **before** accepting the invite. Use `-Engine 'D:/.../UE_5.8/Engine'` to override the installation path.
3. Once the private squad is available, Matt opens **Friends** and clicks **Invite** beside Nick in Online. Nick accepts in the running game. Verify both screens show the same roster. The third seat is optional. A fourth player should see **Squad full**. Exit the game to leave.
4. In **Lobby**, the host clicks **Armory**, **Blackpine Parish** or **Grey Island**. Confirm that the same destination is highlighted on both screens. Changing it clears all ready votes. A solo host can click **Start Mission** immediately. Once a friend joins, click **Ready** or press **R** on each PC. Unready once to verify Start is unavailable. With two or three players all ready, the host clicks **Start Mission** or presses **Enter** to travel together to the selected level. New joins are closed on launch.

The lobby uses a private Steamworks lobby, SteamSockets, friend and lobby membership checks, and a three-seat server limit. Invites use the native Steam friends list. Keep the overlay enabled to accept invitations. This is not production authentication. No public listing, backend, port forwarding or firewall change is needed. If the host exits, restart the session. Cold invite launch and host migration are outside this prototype.

## Local smoke check

Run `./Tools/StartSquad.ps1 LocalHost` and then `./Tools/StartSquad.ps1 LocalGuest` in another shell on the same machine. These use loopback UDP 17777 and no Steam. They test replication and travel only. Use the controls above. The lobby displays the existing Survivor base mannequin and standing idle without loading inventory gameplay. Travel to all three destinations explicitly selects BP_InteriorTestGameMode with BP_InteriorSurvivor. No map package is edited.

## Development packaging

These launchers run uncooked. For a packaged development test, include /Engine/Maps/Entry and all three maps in the cook list and keep the scoped Survivor GameMode and the lobby cosmetics available. Soft paths loaded from C++ are not guaranteed to cook automatically.

- /Game/Survivor/Maps/Lvl_Armory
- /Game/Survivor/Maps/Lvl_BlackpineParish
- /Game/IslandGraybox/Maps/Lvl_GrayBox

## Voice and settings

Use **Settings** in the lobby or **Esc** during gameplay. Close inventory or loot first. The menu does not pause multiplayer. Esc or Resume returns mouse control to the character. Changes are stored locally in GameUserSettings.ini per Steam account, with a separate loopback profile.

- **Hold F6** is the default. Hold it while the game has focus to talk. Release it to mute. **Off** disables voice capture and playback.
- **Open Mic** starts when you close Settings in a connected session. It mutes during Settings, inventory, focus loss, overlay and travel. It resumes in the joined destination. Confirm Open Mic again after restarting the application or losing the connection.
- Voice volume controls incoming speech. Master volume covers the game. Click Frame Limit to cycle through default, 60, 90 and 120 FPS.
- Steam voice uses the default input device. Check Steam and OS mic permissions if the indicator reports a failure. MIC LIVE means capture was requested. TRANSMITTING indicates compressed data was sent to the relay, without a delivery guarantee.
- Steam friends in the same private squad can hear each other throughout the lobby. In a mission voices are spatialized at the speaker, full gain within 3 m and silent at 25 m. Walls do not block speech. The listen host relays compressed voice and therefore receives upstream audio even when outside listening range. This is a gameplay distance rule, not end-to-end privacy.
- For a two-PC check, launch Steam Host and Steam Guest on matching builds. Join via the normal invite. With both players consenting, try F6 in each direction. Test Off and Open Mic, deploy, separate beyond 25 m, then return. Check the mic indicator, left/right direction, volume, Esc and reconnect. LocalHost and LocalGuest have no Steam microphone or voice playback.
