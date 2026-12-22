# Development only. Run from PowerShell on Windows with Unreal Engine 5.8.
param(
    [Parameter(Mandatory)][ValidateSet('Host','Guest','LocalHost','LocalGuest')][string]$Role,
    [string]$Engine = "$HOME/Epic Games/UE_5.8/Engine"
)
$ErrorActionPreference = 'Stop'
$project = (Resolve-Path "$PSScriptRoot/../SurvivorDemo.uproject").Path
$local = $Role.StartsWith('Local')
$hosting = $Role.EndsWith('Host')
$map = '/Engine/Maps/Entry?game=/Script/SurvivorLobby.SquadMode'
if ($hosting) { $map += '?listen' }
elseif ($local) { $map = '127.0.0.1:17777' }
$options = @('"{0}"' -f $project) + @($map,'-game','-SurvivorLobby','-windowed','-ResX=1024','-ResY=576','-NoSplash','-NoLiveCoding')
if ($hosting) { $options += '-SquadHost' }
if ($local) {
    $options += @('-CustomConfig=SquadLocal','-SquadLoopback','-NoSteam','-MULTIHOME=127.0.0.1','-port=17777')
} else {

    if (!(Get-Process steam -ErrorAction SilentlyContinue)) { throw 'Sign in to Steam first' }
    $options += @('-CustomConfig=SquadSteam','-EnablePlugins=SteamSockets,OnlineSubsystemSteam','-port=7777')
}

Start-Process -FilePath "$Engine/Binaries/Win64/UnrealEditor.exe" -ArgumentList $options -WindowStyle Normal -PassThru | Select-Object -ExpandProperty Id
