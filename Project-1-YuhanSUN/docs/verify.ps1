$ErrorActionPreference = "Stop"

function Normalize-Text([string]$s) {
  return ($s -replace "`r`n", "`n").TrimEnd()
}

function Compare-Text([string]$actualPath, [string]$expectedPath) {
  if (!(Test-Path $actualPath)) { return $false }
  $a = Normalize-Text (Get-Content -Raw -LiteralPath $actualPath)
  $e = Normalize-Text (Get-Content -Raw -LiteralPath $expectedPath)
  return ($a -eq $e)
}

function Ensure-Bitstream([string]$path) {
  if (!(Test-Path $path)) { throw "Missing file: $path" }
  $raw = Get-Content -Raw -LiteralPath $path
  $bits = ($raw -replace "[^01]", "")
  if ($bits.Length -eq 0) { throw "No bits found in $path" }
  if (($bits.Length % 8) -ne 0) { throw "Bit length not multiple of 8 in $path (len=$($bits.Length))" }
  $bad = ($raw -replace "[01\s]", "")
  if ($bad.Length -ne 0) { throw "Found non 0/1/whitespace characters in $path" }
}

$projectRoot = Split-Path -Parent $PSScriptRoot
Set-Location $projectRoot

$consumer = Join-Path $projectRoot "bin\win\consumer.exe"
$producer = Join-Path $projectRoot "bin\win\producer.exe"
if (!(Test-Path $consumer) -or !(Test-Path $producer)) {
  throw "Missing .exe. Build first (in project root): make"
}

$tests = @(
  @{ Name="TestSet1-PDF-Example"; Input="docs\tests\testset1-input.txt"; Expected="docs\expected\testset1.done" },
  @{ Name="TestSet2-PDF-Provided-File"; Input="docs\tests\testset2-input.txt"; Expected="docs\expected\testset2.done" },
  @{ Name="TestSet3-Additional-Negative"; Input="docs\tests\testset3-input.txt"; Expected="docs\expected\testset3.done" },
  @{ Name="TestSet4-Additional-Division"; Input="docs\tests\testset4-input.txt"; Expected="docs\expected\testset4.done" }
)

New-Item -ItemType Directory -Force -Path "input" | Out-Null
New-Item -ItemType Directory -Force -Path "output" | Out-Null

$allPass = $true

foreach ($t in $tests) {
  Copy-Item -Force -LiteralPath $t.Input -Destination "input\project1Text.inpf"
  Remove-Item -Force -ErrorAction SilentlyContinue "output\project1Bin.binf", "output\project1Result.outf", "output\project1Result.done"

  & $consumer | Out-Null
  & $producer | Out-Null
  & $consumer | Out-Null

  Ensure-Bitstream "output\project1Bin.binf"
  Ensure-Bitstream "output\project1Result.outf"

  $ok = Compare-Text "output\project1Result.done" $t.Expected
  if ($ok) {
    Write-Host ("PASS  " + $t.Name)
  } else {
    Write-Host ("FAIL  " + $t.Name)
    Write-Host ("  Actual:   output\\project1Result.done")
    Write-Host ("  Expected: " + $t.Expected)
    $allPass = $false
  }
}

if (!$allPass) { exit 1 }

Write-Host "ALL PASS"

