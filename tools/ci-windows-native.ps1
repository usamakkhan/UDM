param()
$ErrorActionPreference='Stop'
$udmCiRepo=Split-Path $PSScriptRoot -Parent
$udmCiBuild=Join-Path $env:RUNNER_TEMP 'udm-native-build'
$udmCiEvidence=Join-Path $env:RUNNER_TEMP 'udm-native-evidence'
New-Item -ItemType Directory -Force -Path $udmCiEvidence | Out-Null
$udmCiStarted=[DateTime]::UtcNow
$udmCiSummary=@{commit=(& git -C $udmCiRepo rev-parse HEAD);startedUtc=$udmCiStarted.ToString('o');passed=$false;installed=$false;installerCreated=$false;pairedIdmTiming=$false}
function Save-UdmCiJson($Name,$Value){$Value | ConvertTo-Json -Depth 100 | Set-Content -LiteralPath (Join-Path $udmCiEvidence $Name) -Encoding utf8}
try {
 $udmCiVswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
 $udmCiVs=& $udmCiVswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
 if(!$udmCiVs){throw 'Visual Studio x64 C++ tools were not found.'}
 $udmCiDeveloper=Join-Path $udmCiVs 'Common7\Tools\VsDevCmd.bat'
 $udmCiEnvironment=& $env:ComSpec /d /s /c ('"'+$udmCiDeveloper+'" -arch=x64 -host_arch=x64 >nul && set')
 if($LASTEXITCODE){throw 'Could not initialize the Visual Studio x64 environment.'}
 foreach($udmCiLine in $udmCiEnvironment){if($udmCiLine -match '^([^=]+)=(.*)$'){[Environment]::SetEnvironmentVariable($Matches[1],$Matches[2],'Process')}}
 $udmCiSummary.compiler=(Get-Command cl.exe).Source
 $udmCiSummary.compilerVersion=(Get-Item -LiteralPath $udmCiSummary.compiler).VersionInfo.FileVersion
 $udmCiSummary.windowsSdk=$env:WindowsSDKVersion
 $udmCiSummary.image=$env:ImageVersion
 # Pin the complete tracked input roots, not an extension allowlist: IDL,
 # manifests, linked libraries and driver protocol headers are build inputs too.
 $udmCiInputs=@(& git -C $udmCiRepo ls-files native browser assets drivers tools/ci-windows-native.ps1 .github/workflows/windows-native.yml .gitattributes LICENSE NOTICE | ForEach-Object { @{path=$_;sha256=(Get-FileHash -LiteralPath (Join-Path $udmCiRepo $_) -Algorithm SHA256).Hash.ToLowerInvariant()} })
 Save-UdmCiJson 'sources.json' $udmCiInputs
 & (Join-Path $udmCiRepo 'native/build.ps1') -UseInstalledToolchain -ProductionOnly -OmitDebugSymbols -OutputRoot $udmCiBuild *> (Join-Path $udmCiEvidence 'production-build.log')
 if($LASTEXITCODE){throw 'The production build failed.'}
 $udmCiPrograms=Join-Path $udmCiEvidence 'programs'
 New-Item -ItemType Directory -Force -Path $udmCiPrograms | Out-Null
 $udmCiNames=@('UDM','Udm.NativeHost','Udm.Monitor','Udm.SetupHelper','Udm.Automation')
 $udmCiSummary.programs=@(foreach($udmCiName in $udmCiNames){
  $udmCiFile=Get-Item -LiteralPath (Join-Path $udmCiBuild ('release-native/'+$udmCiName+'.exe'))
  Copy-Item -LiteralPath $udmCiFile.FullName -Destination $udmCiPrograms
  @{name=$udmCiFile.Name;version=$udmCiFile.VersionInfo.ProductVersion;numericVersion=('{0}.{1}.{2}.{3}' -f $udmCiFile.VersionInfo.FileMajorPart,$udmCiFile.VersionInfo.FileMinorPart,$udmCiFile.VersionInfo.FileBuildPart,$udmCiFile.VersionInfo.FilePrivatePart);bytes=$udmCiFile.Length;sha256=(Get-FileHash -LiteralPath $udmCiFile.FullName -Algorithm SHA256).Hash.ToLowerInvariant()}
 })
 $udmCiVersion=([regex]::Match((Get-Content -LiteralPath (Join-Path $udmCiRepo 'native/Version.hpp') -Raw),'UDM_VERSION_STRING\s+"([0-9.]+)"')).Groups[1].Value
 if(!$udmCiVersion -or @($udmCiSummary.programs | Where-Object version -ne $udmCiVersion).Count){throw 'Production version mismatch.'}
 $udmCiTypeLibrary=Join-Path $udmCiBuild 'release-native/Udm.Automation.tlb'
 Copy-Item -LiteralPath $udmCiTypeLibrary -Destination $udmCiPrograms
 $udmCiSummary.auxiliary=@(@{name='Udm.Automation.tlb';bytes=(Get-Item -LiteralPath $udmCiTypeLibrary).Length;sha256=(Get-FileHash -LiteralPath $udmCiTypeLibrary -Algorithm SHA256).Hash.ToLowerInvariant()})
 foreach($udmCiInput in $udmCiInputs){if([IO.Path]::GetFileName($udmCiInput.path) -match '(?i)(license|copying|notice)'){$udmCiCredit=Join-Path $udmCiEvidence ('credits/'+$udmCiInput.path);New-Item -ItemType Directory -Force -Path (Split-Path $udmCiCredit -Parent) | Out-Null;Copy-Item -LiteralPath (Join-Path $udmCiRepo $udmCiInput.path) -Destination $udmCiCredit}}
 $udmCiSuiteNames=@('GroupedRestartSourceRetirementTests','RestartCleanupReplyTests','RestartSourceRetirementTests','GroupedRestartInventoryResolutionTests','RestartInventoryResolutionTests','CatalogFormatTests','CatalogCompatibilityTests','FreshCatalogRootTests','CatalogOriginTests','AcceptedRestartCohortTests','RetiredEnclosingRestartTests','EnclosingAcceptedParentTests','RetiredRestartParentTests','CapturedAcceptedRestartParentTests','EnclosingRestartPublicationTests','EnclosingRestartPreparationTests','EnclosingRestartCatalogObservationTests','RestartBeforeOwnershipTests','RestartScopeOwnershipTests','EnclosingRestartScopeTests','PreparedRestartAcceptanceTests','EnclosingRestartCatalogImageTests','CatalogCheckpointTests','CatalogCommitCoordinatorTests','StagedPostBodyRetentionTests','RestartFinalPublicationTests','RestartWriterLifetimeTests','RecoveredRestartPublicationTests','PendingRestartPublicationTaskTests')
 & (Join-Path $udmCiRepo 'native/build.ps1') -UseInstalledToolchain -BackendTestsOnly -OmitDebugSymbols -BackendTestNames $udmCiSuiteNames -OutputRoot $udmCiBuild *> (Join-Path $udmCiEvidence 'backend-build.log')
 if($LASTEXITCODE){throw 'The backend test build failed.'}
 $udmCiMediaTools=Join-Path $udmCiBuild 'release-native/tools'
 New-Item -ItemType Directory -Force -Path $udmCiMediaTools | Out-Null
 $udmCiSummary.mediaTools=@(foreach($udmCiMediaName in @('ffmpeg.exe','ffprobe.exe','FFmpeg-LICENSE.txt')){
  $udmCiMediaSource=Join-Path $udmCiRepo ('release/tools/'+$udmCiMediaName)
  if(!(Test-Path -LiteralPath $udmCiMediaSource)){throw ('Media helper missing: '+$udmCiMediaName)}
  $udmCiMediaDestination=Join-Path $udmCiMediaTools $udmCiMediaName
  Copy-Item -LiteralPath $udmCiMediaSource -Destination $udmCiMediaDestination
  @{name=$udmCiMediaName;sha256=(Get-FileHash -LiteralPath $udmCiMediaDestination -Algorithm SHA256).Hash.ToLowerInvariant()}
 })
 $udmCiReports=@();$udmCiPassedChecks=0
 $udmCiRegistry=Get-Content -LiteralPath (Join-Path $udmCiRepo 'native/backend-tests.json') -Raw | ConvertFrom-Json
 foreach($udmCiSuite in $udmCiSuiteNames){
  $udmCiRoot=Join-Path $env:RUNNER_TEMP ('udm-native-fixtures/'+$udmCiSuite)
  $udmCiLog=Join-Path $udmCiEvidence ($udmCiSuite+'.log')
  $udmCiRegistration=@($udmCiRegistry | Where-Object source -eq $udmCiSuite)
  if($udmCiRegistration.Count -ne 1 -or $udmCiRegistration[0].timeoutSeconds -le 0){throw ('Missing bounded test registration: '+$udmCiSuite)}
  $udmCiProcess=Start-Process -FilePath (Join-Path $udmCiBuild ('release-native/Udm.'+$udmCiSuite+'.exe')) -ArgumentList ('"'+$udmCiRoot+'"') -WindowStyle Hidden -PassThru -RedirectStandardOutput $udmCiLog -RedirectStandardError (Join-Path $udmCiEvidence ($udmCiSuite+'.stderr.log'))
  try {
   if(!$udmCiProcess.WaitForExit([int]$udmCiRegistration[0].timeoutSeconds*1000)){$udmCiProcess.Kill($true);$null=$udmCiProcess.WaitForExit(5000);throw ('Native suite exceeded its registered timeout: '+$udmCiSuite)}
   $udmCiExit=$udmCiProcess.ExitCode
  } finally {$udmCiProcess.Dispose()}
  $udmCiResultPath=Join-Path $udmCiRoot 'results.json'
  if(Test-Path -LiteralPath $udmCiResultPath){Copy-Item -LiteralPath $udmCiResultPath -Destination (Join-Path $udmCiEvidence ($udmCiSuite+'.json'))}
  if($udmCiExit){throw ('Native suite failed: '+$udmCiSuite)}
  $udmCiResult=Get-Content -LiteralPath (Join-Path $udmCiRoot 'results.json') -Raw | ConvertFrom-Json
  if(!$udmCiResult.passed -or @($udmCiResult.checks | Where-Object passed -ne $true).Count){throw ('Native assertions failed: '+$udmCiSuite)}
  if($udmCiSuite -eq 'FreshCatalogRootTests' -and @($udmCiResult.checks).Count -lt 145){throw 'Migrated media completion checks were skipped.'}
  $udmCiReports+=@{suite=$udmCiSuite;checks=$udmCiResult.checks.Count;passed=$true};$udmCiPassedChecks+=$udmCiResult.checks.Count
 }
 foreach($udmCiInput in $udmCiInputs){if((Get-FileHash -LiteralPath (Join-Path $udmCiRepo $udmCiInput.path) -Algorithm SHA256).Hash.ToLowerInvariant() -ne $udmCiInput.sha256){throw ('Input changed during the build: '+$udmCiInput.path)}}
 $udmCiSummary.suites=$udmCiReports;$udmCiSummary.nativeChecks=$udmCiPassedChecks;$udmCiSummary.sourcePins=$udmCiInputs.Count;$udmCiSummary.version=$udmCiVersion;$udmCiSummary.passed=$true
} catch {
 $udmCiSummary.error=$_.Exception.Message
 throw
} finally {
 $udmCiSummary.finishedUtc=[DateTime]::UtcNow.ToString('o')
 Save-UdmCiJson 'build.json' $udmCiSummary
}
