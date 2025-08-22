

<#
compiler.ps1

Usage:
  .\scripts\compiler.ps1                # compile main.c with debug symbols, then start gdb
  .\scripts\compiler.ps1 -Run          # compile and tell gdb to run the program automatically
  .\scripts\compiler.ps1 -ProgramArgs "a b"   # pass arguments to the program when using -Run

This script assumes `gcc` and `gdb` are available in PATH (e.g., from MinGW or WSL).
#>

param(
	[switch]$Gdb,
	[switch]$Run,
	[string]$ProgramArgs = ""
)

Set-StrictMode -Version Latest


# Always use workspace root as base
$workspaceRoot = Resolve-Path "$PSScriptRoot\.." | Select-Object -ExpandProperty Path
Push-Location $workspaceRoot

$src = "main.c"
$binDir = "bin"
if (-not (Test-Path $binDir)) { New-Item -ItemType Directory -Path $binDir | Out-Null }
$out = "$binDir\neuralnet.exe"

# Try to find gcc.exe in PATH or use known location
$gccPath = "gcc"
if (-not (Get-Command gcc -ErrorAction SilentlyContinue)) {
	$scoopGcc = "C:\Users\prabe\scoop\apps\gcc\current\bin\gcc.exe"
	if (Test-Path $scoopGcc) {
		$gccPath = $scoopGcc
		Write-Host "Using gcc from Scoop: $gccPath" -ForegroundColor Yellow
	} else {
		Write-Host "Error: gcc not found in PATH or Scoop. Please install MinGW or WSL and ensure gcc is available." -ForegroundColor Red
		Pop-Location
		exit 127
	}
}


Write-Host "Compiling $src -> $out with debug symbols..."

$gccArgs = "-g -O0 -o $out $src lib/example.c -Iinclude -lm".Split(' ')


$compile = & $gccPath $gccArgs 2>&1
if ($LASTEXITCODE -ne 0) {
	Write-Host "Compilation failed:" -ForegroundColor Red
	Write-Host $compile
	Pop-Location
	exit $LASTEXITCODE
}

if (-not (Test-Path $out)) {
	Write-Host "Error: Compilation succeeded but $out not found. Check for errors in source files or output path." -ForegroundColor Red
	Pop-Location
	exit 1
}

Write-Host "Compilation succeeded." -ForegroundColor Green

if ($Gdb) {
	# Build gdb command
	$gdb = "gdb"
	if ($Run) {
		# run the program under gdb with optional args
		if ($ProgramArgs -ne "") {
			$cmd = "$gdb --args $out $ProgramArgs"
		} else {
			$cmd = "$gdb $out"
		}
	} else {
		# just start gdb on the binary for interactive debugging
		$cmd = "$gdb $out"
	}
	Write-Host "Starting gdb... (interactive)" -ForegroundColor Cyan
	Write-Host "If you want gdb to run the program immediately, call with -Gdb -Run -ProgramArgs 'arg1 arg2'"
	& $gdb @($cmd -split ' ')
} else {
	Write-Host "Running $out..." -ForegroundColor Cyan
	& $out
}

Pop-Location
