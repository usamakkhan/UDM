param([Parameter(Mandatory=$true)][string]$Executable,[Parameter(Mandatory=$true)][string]$OutputRoot,[string]$FrozenExecutable='',[switch]$FrozenOnly)
$ErrorActionPreference='Stop'
$exe=(Resolve-Path -LiteralPath $Executable).Path
$root=[IO.Path]::GetFullPath($OutputRoot)
if(Test-Path -LiteralPath $root){throw 'Use a fresh output folder.'}
New-Item -ItemType Directory -Path $root | Out-Null
$runs=@();$checks=@()
$groups=@(@{kind='current';exe=$exe;modes=@('warm','hidden','minimized','tray','retry-flag','view-lifetime','held','held-hidden','duplicate','distinct','upgrade','removed','cancel','prepared-relock','modal','modal-hide','modal-tabs','modal-removed','native-hide','disabled-owner','disabled-interleaved','error','shutdown','completion')})
if($FrozenOnly){if(!$FrozenExecutable){throw 'FrozenOnly requires FrozenExecutable.'};$groups=@()}
if($FrozenExecutable){$groups+=@{kind='frozen';exe=(Resolve-Path -LiteralPath $FrozenExecutable).Path;modes=@('warm','held','held-hidden')}}
foreach($group in $groups){foreach($theme in @('light','dark')){foreach($mode in $group.modes){
 $target=Join-Path $root ($group.kind+'-'+$mode+'-'+$theme)
 $process=Start-Process -FilePath $group.exe -ArgumentList @(('"'+$target+'"'),$mode,$theme) -WindowStyle Hidden -PassThru
 if(-not $process.WaitForExit(60000)){throw "Progress-opening check is still running: process $($process.Id). Do not start another copy."}
 $path=Join-Path $target 'results.json';$record=Get-Content -LiteralPath $path -Raw | ConvertFrom-Json
 $runs+=@{kind=$group.kind;theme=$theme;mode=$mode;exitCode=$process.ExitCode;passed=($process.ExitCode -eq 0 -and $record.passed);checks=@($record.checks).Count;result=$path};$checks+=@($record.checks)
 @{passed=(@($runs|Where-Object{-not $_.passed}).Count -eq 0);runs=$runs;checks=$checks;driverSha256=(Get-FileHash -LiteralPath $PSCommandPath -Algorithm SHA256).Hash} | ConvertTo-Json -Depth 12 | Set-Content -LiteralPath (Join-Path $root 'summary.json') -Encoding UTF8
 if(-not $runs[-1].passed){throw "Progress-opening check failed for $($group.kind)/$mode/$theme. See $target."}
}}}
Write-Output (Join-Path $root 'summary.json')
