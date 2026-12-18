[Setup]
AppId=AadiLangCompiler
AppName=Aadi Programming Language
AppVersion=0.3.0
DefaultDirName={localappdata}\Programs\Aadi
PrivilegesRequired=lowest
DisableDirPage=yes
DisableProgramGroupPage=yes
DisableReadyPage=yes
OutputDir=..\assets
OutputBaseFilename=Aadi-Setup-Windows-X64
ArchitecturesAllowed=x64compatible
ChangesEnvironment=yes
[Files]
Source: "..\build\Release\aadi.exe"; DestDir: "{app}"
Source: "..\LICENSE"; DestDir: "{app}"
Source: "..\include\nlohmann\LICENSE.MIT"; DestDir: "{app}"
[Icons]
Name: "{userprograms}\Aadi Console"; Filename: "{app}\aadi.exe"; WorkingDir: "{userdocs}"
