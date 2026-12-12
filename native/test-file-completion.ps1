param([Parameter(Mandatory)][string]$Executable,[Parameter(Mandatory)][string]$Output)
$ErrorActionPreference='Stop'
$Executable=(Resolve-Path -LiteralPath $Executable).Path
$Output=[IO.Path]::GetFullPath($Output)
if(Test-Path -LiteralPath $Output){throw 'Use a fresh output folder.'}
$digest=(Get-FileHash -LiteralPath $Executable -Algorithm SHA256).Hash
$driver=(Get-FileHash -LiteralPath $PSCommandPath -Algorithm SHA256).Hash
$checks=[Collections.Generic.List[object]]::new()
$cases=[Collections.Generic.List[object]]::new()
New-Item -ItemType Directory -Path $Output | Out-Null
$modes=@('sequence','open-only','failure','missing','launch-failure','move','stale','scan','removed','wait','decision','modal','modal-error','exit','launch-exit','error-exit','power','power-exit','obsolete-after-open','queue-block','countdown','countdown-cancel')
foreach($mode in $modes){foreach($theme in @('light','dark')){
 $dest=Join-Path $Output ($mode+'-'+$theme)
 if((Get-FileHash -LiteralPath $Executable -Algorithm SHA256).Hash -ne $digest){throw 'The test binary changed.'}
 $process=Start-Process -FilePath $Executable -ArgumentList ('"'+$dest+'" '+$mode+' '+$theme) -WindowStyle Hidden -PassThru
 if(!$process.WaitForExit(150000)){$process.Kill();$process.WaitForExit();throw ('Owned physical file fixture timed out: '+$mode+' '+$theme)}
 $result=Join-Path $dest 'results.json'
 $data=Get-Content -LiteralPath $result -Raw | ConvertFrom-Json
 if($process.ExitCode -ne 0 -or !$data.passed -or $data.error -or $data.scenario -ne $mode -or $data.theme -ne $theme -or !$data.checks.Count -or @($data.checks | Where-Object{!$_.passed}).Count){throw ('Physical file fixture failed: '+$result+' '+$data.error)}
 if((Get-FileHash -LiteralPath $Executable -Algorithm SHA256).Hash -ne $digest){throw 'The test binary changed during a case.'}
 foreach($item in $data.checks){$checks.Add(@{name=($mode+'/'+$theme+'/'+$item.name);passed=$item.passed})}
 $cases.Add(@{scenario=$mode;theme=$theme;result=$result;exitCode=$process.ExitCode;sha256=$digest})
}}
$report=@{passed=$true;error='';freshProcessPerCase=$true;plannedCaseCount=44;cases=@($cases);checks=@($checks);executable=$Executable;sha256=$digest;driverScript=$PSCommandPath;driverSha256=$driver;realFileLaunched=$false;realSystemAction=$false}
$report | ConvertTo-Json -Depth 8 | Set-Content -LiteralPath (Join-Path $Output 'results.json') -Encoding utf8
$report | Select-Object passed,@{n='assertions';e={$_.checks.Count}},@{n='cases';e={$_.cases.Count}}
