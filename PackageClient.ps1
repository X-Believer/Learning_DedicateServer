param(
    [string]$ArchiveDirectory = (Join-Path $PSScriptRoot 'Build\Build_3\Client')
)

$project = Join-Path $PSScriptRoot 'FPSTemplate.uproject'
$engine = 'E:\UE_5_4'
$uat = Join-Path $engine 'Engine\Build\BatchFiles\RunUAT.bat'
$editor = Join-Path $engine 'Engine\Binaries\Win64\UnrealEditor-Cmd.exe'

# FastExit preserves the Cook result and skips the failing process shutdown path.
$uatArguments = @(
    '-WaitForUATMutex'
    'BuildCookRun'
    '-nop4'
    '-utf8output'
    '-nocompileeditor'
    '-skipbuildeditor'
    '-cook'
    "-project=$project"
    '-target=FPSTemplateClient'
    "-unrealexe=$editor"
    '-platform=Win64'
    '-stage'
    '-archive'
    '-package'
    '-build'
    '-pak'
    '-iostore'
    '-compressed'
    '-prereqs'
    "-archivedirectory=$ArchiveDirectory"
    '-client'
    '-clientconfig=Development'
    '-AdditionalCookerOptions=-DisablePlugins=RiderLink -FastExit'
    '-nocompile'
    '-nocompileuat'
)

& $uat @uatArguments
exit $LASTEXITCODE