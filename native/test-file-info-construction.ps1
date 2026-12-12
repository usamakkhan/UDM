param([Parameter(Mandatory=$true)][string]$Executable,[Parameter(Mandatory=$true)][string]$OutputRoot)
$ErrorActionPreference='Stop'
$exe=(Resolve-Path -LiteralPath $Executable).Path
$root=[IO.Path]::GetFullPath($OutputRoot)
if(Test-Path -LiteralPath $root){throw 'Use a fresh output folder.'}
New-Item -ItemType Directory -Path $root | Out-Null
$cases=@();$checks=@()
foreach($theme in @('light','dark')){foreach($mode in @('warm','waiting-ready','waiting-cancel','retry','media-warm','media-waiting-ready')){
 $target=Join-Path $root ($mode+'-'+$theme)
 $process=Start-Process -FilePath $exe -ArgumentList @(('"'+$target+'"'),$mode,$theme) -WindowStyle Hidden -PassThru
 if(-not $process.WaitForExit(60000)){throw "File Info construction check is still running: process $($process.Id). Do not start another copy."}
 $path=Join-Path $target 'results.json';$record=Get-Content -LiteralPath $path -Raw | ConvertFrom-Json
 $cases+=@{theme=$theme;mode=$mode;exitCode=$process.ExitCode;passed=($process.ExitCode -eq 0 -and $record.passed);checks=@($record.checks).Count;result=$path};$checks+=@($record.checks)
 @{passed=(@($cases|Where-Object{-not $_.passed}).Count -eq 0);cases=$cases;checks=$checks;driverSha256=(Get-FileHash -LiteralPath $PSCommandPath -Algorithm SHA256).Hash} | ConvertTo-Json -Depth 12 | Set-Content -LiteralPath (Join-Path $root 'summary.json') -Encoding UTF8
 if(-not $cases[-1].passed){throw "File Info construction check failed for $mode/$theme. See $target."}
}}
Write-Output (Join-Path $root 'summary.json')
