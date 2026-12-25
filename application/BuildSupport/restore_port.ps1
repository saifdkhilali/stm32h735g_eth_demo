# Keil pre-build check for FreeRTOS V10.6.2 and Arm Compiler 6.
$ErrorActionPreference = 'Stop'
try {
    $project = Split-Path -Parent $PSScriptRoot
    $backup = Join-Path $PSScriptRoot 'FreeRTOS\GCC\ARM_CM4F'
    $kernel = Join-Path $project 'Middlewares\Third_Party\FreeRTOS\Source'
    $target = Join-Path $kernel 'portable\GCC\ARM_CM4F'
    $files = @('port.c', 'portmacro.h')
    $missing = @()

    foreach ($name in $files) {
        $path = Join-Path $target $name
        if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {
            $missing += $name
        } elseif ((Get-Item -LiteralPath $path).Length -eq 0) {
            throw "Empty file at $path. Check it before restoring."
        }
    }

    if ($missing.Count -gt 0) {
        $header = Join-Path $kernel 'include\task.h'
        if (-not (Select-String -LiteralPath $header -Pattern '^\s*#\s*define\s+tskKERNEL_VERSION_NUMBER\s+"V10\.6\.2"' -Quiet)) {
            throw 'Check the kernel version before restoring the V10.6.2 port.'
        }
        foreach ($name in $missing) {
            $source = Join-Path $backup $name
            if (-not (Test-Path -LiteralPath $source -PathType Leaf) -or (Get-Item -LiteralPath $source).Length -eq 0) {
                throw "Missing or empty backup at $source"
            }
        }
        [void][System.IO.Directory]::CreateDirectory($target)
        foreach ($name in $missing) {
            [System.IO.File]::Copy((Join-Path $backup $name), (Join-Path $target $name), $false)
            Write-Output "[FreeRTOS] Restored $name"
        }
    }
    Write-Output '[FreeRTOS] GCC ARM_CM4F port files present'
    exit 0
} catch {
    [Console]::Error.WriteLine("[FreeRTOS] ERROR: " + $_.Exception.Message)
    exit 2
}
