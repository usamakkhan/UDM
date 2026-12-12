param(
 [Parameter(Mandatory)][string]$Executable,
 [Parameter(Mandatory)][string]$Output,
 [ValidateSet("physical","catalog")][string]$Matrix="physical"
)
$ErrorActionPreference='Stop'
$binary=(Resolve-Path -LiteralPath $Executable).Path
$destination=[IO.Path]::GetFullPath($Output)
if(Test-Path -LiteralPath $destination){throw 'Use a fresh output directory'}
New-Item -ItemType Directory -Path $destination | Out-Null
$digest=(Get-FileHash -LiteralPath $binary -Algorithm SHA256).Hash
$driverDigest=(Get-FileHash -LiteralPath $PSCommandPath -Algorithm SHA256).Hash
$modes=if($Matrix -eq 'catalog'){@('open','move','scan','removed','foreign','writer-close','decision-close','exit','modal','modal-error','modal-revalidate','error-retry','reacquire','folder','with')}else{@('success','open-with','missing','failure','move','scan','removed','modal','modal-failure','close','main-exit','launch-close','launch-exit','launch-failure-close','error-exit')}
$checks=[Collections.Generic.List[object]]::new()
$cases=[Collections.Generic.List[object]]::new()
$passed=$false;$failure=''
try{
 foreach($theme in @('light','dark')){foreach($mode in $modes){
  $caseRoot=Join-Path $destination ($mode+'-'+$theme)
  $proc=Start-Process -FilePath $binary -ArgumentList ('"'+$caseRoot+'" '+$mode+' '+$theme) -WindowStyle Hidden -PassThru
  if(!$proc.WaitForExit(150000)){$proc.Kill();throw ('Owned completion case timed out: '+$mode+'-'+$theme)}
  $path=Join-Path $caseRoot 'results.json'
  $data=Get-Content -LiteralPath $path -Raw | ConvertFrom-Json
  $cases.Add(@{scenario=$mode;theme=$theme;result=$path;processId=$proc.Id;exitCode=$proc.ExitCode;sha256=$digest})
  foreach($check in $data.checks){$checks.Add(@{name=('['+$theme+'/'+$mode+'] '+$check.name);passed=[bool]$check.passed})}
  if(!$data.checks.Count -or $proc.ExitCode -ne 0 -or !$data.passed -or !$data.singleCase -or $data.scenario -ne $mode -or $data.theme -ne $theme -or @($data.checks|Where-Object{!$_.passed}).Count){throw ('Completion case failed: '+$mode+'-'+$theme+' '+$data.error)}
  if((Get-FileHash -LiteralPath $binary -Algorithm SHA256).Hash -ne $digest){throw 'Completion executable changed during validation'}
 }}
 if($cases.Count -ne 30){throw 'The full completion lifecycle matrix did not run'}
 $passed=$true
}catch{$failure=$_.Exception.Message}
$record=@{passed=$passed;error=$failure;matrix=$Matrix;checks=@($checks.ToArray());cases=@($cases.ToArray());plannedCaseCount=30;executable=$binary;sha256=$digest;driverScript=$PSCommandPath;driverSha256=$driverDigest;freshProcessPerCase=$true;realFileLaunched=$false}
$record | ConvertTo-Json -Depth 12 | Set-Content -LiteralPath (Join-Path $destination 'results.json') -Encoding utf8
if(!$passed){throw $failure}
[pscustomobject]@{passed=$passed;assertions=$checks.Count;cases=$cases.Count}
