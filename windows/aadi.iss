[Setup]
AppId=AadiLangCompilerV1
AppName=Aadi Programming Language
AppVersion=1.0.0
DefaultDirName={localappdata}\Programs\Aadi-1
PrivilegesRequired=lowest
DisableDirPage=yes
DisableProgramGroupPage=yes
DisableReadyPage=yes
OutputDir=..\assets
OutputBaseFilename=Aadi-1-Setup-Windows-X64
ArchitecturesAllowed=x64compatible
ChangesEnvironment=yes
[Files]
Source: "..\build\Release\aadi.exe"; DestDir: "{app}"
Source: "..\LICENSE"; DestDir: "{app}"
Source: "..\include\nlohmann\LICENSE.MIT"; DestDir: "{app}"
[Icons]
Name: "{userprograms}\Aadi 1 Console"; Filename: "{app}\aadi.exe"; WorkingDir: "{userdocs}"
