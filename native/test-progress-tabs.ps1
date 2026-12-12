param(
 [Parameter(Mandatory=$true)][string]$Executable,
 [Parameter(Mandatory=$true)][string]$OutputRoot
)
$ErrorActionPreference='Stop'
$exe=(Resolve-Path -LiteralPath $Executable).Path
$root=[IO.Path]::GetFullPath($OutputRoot)
if(Test-Path -LiteralPath $root){throw 'Use a fresh output folder.'}
New-Item -ItemType Directory -Path $root | Out-Null
$runs=@();$checks=@()
foreach($theme in @('light','dark')){
 foreach($mode in @('contention-1','contention-2','contention-3','failure-1','failure-2','failure-3','shutdown','invalid')){
  $target=Join-Path $root ($mode+'-'+$theme)
  $process=Start-Process -FilePath $exe -ArgumentList @(('"'+$target+'"'),$mode,$theme) -WindowStyle Hidden -PassThru
  if(!$process.WaitForExit(60000)){
   throw "Tab check remains running: process $($process.Id). Inspect it before starting another copy."
  }
  $path=Join-Path $target 'results.json'
  $record=Get-Content -LiteralPath $path -Raw | ConvertFrom-Json
  $runs+=@{mode=$mode;theme=$theme;result=$path;exitCode=$process.ExitCode;passed=($process.ExitCode -eq 0 -and $record.passed);checks=@($record.checks).Count}
  $checks+=@($record.checks)
  @{passed=(@($runs|Where-Object{!$_.passed}).Count -eq 0);runs=$runs;checks=$checks;driverSha256=(Get-FileHash -LiteralPath $PSCommandPath).Hash} |
   ConvertTo-Json -Depth 12 | Set-Content -LiteralPath (Join-Path $root 'summary.json') -Encoding UTF8
  if(!$runs[-1].passed){throw "Tab check failed for $mode/$theme. See $target."}
 }
}
Write-Output (Join-Path $root 'summary.json')
