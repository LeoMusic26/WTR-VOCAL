[Setup]
AppName=WTR VOCAL
AppVersion=0.1.0
AppPublisher=WTR RECORDS
DefaultDirName={commoncf64}\VST3
DisableDirPage=yes
CreateAppDir=no
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
OutputBaseFilename=WTR_VOCAL_Instalador_0.1

[Files]
Source: "..\build\WtrVocal_artefacts\Release\VST3\WTR VOCAL.vst3\*"; DestDir: "{commoncf64}\VST3\WTR VOCAL.vst3"; Flags: ignoreversion recursesubdirs
