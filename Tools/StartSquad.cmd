@echo off
setlocal
set "UE=%USERPROFILE%\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe"
if not exist "%UE%" (
  echo Unreal Engine 5.8 not found. See Docs\SteamLobby.md for the custom engine path option.
  pause
  exit /b 1
)
set "PROJECT=%~dp0..\SurvivorDemo.uproject"
set "ROOM=/Engine/Maps/Entry?game=/Script/SurvivorLobby.SquadMode"
set "MODE=-game -SurvivorLobby -windowed -ResX=1024 -ResY=576 -NoSplash -NoLiveCoding"
set "STEAM=-CustomConfig=SquadSteam -EnablePlugins=SteamSockets,OnlineSubsystemSteam -port=7777"
set "LOOP=-CustomConfig=SquadLocal -SquadLoopback -NoSteam -MULTIHOME=127.0.0.1 -port=17777"
echo LAZARUS   /   SQUAD
echo Sign into Steam before hosting or joining. Local tests have Steam disabled.
choice /c HG12 /m "H Steam host, G Steam guest, 1 local host, 2 local guest"
if errorlevel 255 exit /b 1
if errorlevel 4 goto localguest
if errorlevel 3 goto localhost
if errorlevel 2 goto guest
if not errorlevel 1 exit /b 1
start "" "%UE%" "%PROJECT%" "%ROOM%?listen" %MODE% -SquadHost %STEAM%
exit /b
:guest
start "" "%UE%" "%PROJECT%" "%ROOM%" %MODE% %STEAM%
exit /b
:localhost
start "" "%UE%" "%PROJECT%" "%ROOM%?listen" %MODE% -SquadHost %LOOP%
exit /b
:localguest
start "" "%UE%" "%PROJECT%" 127.0.0.1:17777 %MODE% %LOOP%
