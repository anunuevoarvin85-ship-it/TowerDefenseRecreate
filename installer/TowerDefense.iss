
#define MyAppName "Tower Defense"
#define MyAppVersion "1.0.0"
#define MyAppExeName "TowerDefense.exe"

[Setup]
AppId={{A8C9B142-7D31-4F60-9B25-2A6E7C1D8340}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher=Tower Defense Developer
DefaultDirName={localappdata}\Programs\Tower Defense
DefaultGroupName=Tower Defense
DisableProgramGroupPage=yes
OutputDir=Output
OutputBaseFilename=TowerDefenseSetup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
PrivilegesRequired=lowest
SetupIconFile=..\game_icon.ico
UninstallDisplayIcon={app}\game_icon.ico

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"; GroupDescription: "Additional shortcuts:"; Flags: unchecked

[Files]
Source: "..\build\TowerDefense.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\assets\*"; DestDir: "{app}\assets"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "..\game_icon.ico"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{group}\Tower Defense"; Filename: "{app}\TowerDefense.exe"; IconFilename: "{app}\game_icon.ico"; WorkingDir: "{app}"
Name: "{autodesktop}\Tower Defense"; Filename: "{app}\TowerDefense.exe"; IconFilename: "{app}\game_icon.ico"; WorkingDir: "{app}"; Tasks: desktopicon

[Run]
Filename: "{app}\TowerDefense.exe"; Description: "Launch Tower Defense"; Flags: postinstall nowait skipifsilent
