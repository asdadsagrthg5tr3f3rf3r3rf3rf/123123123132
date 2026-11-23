@echo off
setlocal
set "SKEET_BUILD_SELF=%~f0"
set "SKEET_BUILD_SOURCE=%~1"
powershell.exe -NoProfile -Command "$s=[IO.File]::ReadAllText($env:SKEET_BUILD_SELF);$begin='#==SKEET_PS_BEGIN==';$end='#==SKEET_PS_END==';$a=$s.LastIndexOf($begin)+$begin.Length;$b=$s.LastIndexOf($end);& ([ScriptBlock]::Create($s.Substring($a,$b-$a)))"
set "SKEET_BUILD_EXIT=%ERRORLEVEL%"
if not defined SKEET_BUILD_NO_PAUSE pause
exit /b %SKEET_BUILD_EXIT%
#==SKEET_PS_BEGIN==
$ErrorActionPreference = 'Stop'
$BaseDir = Split-Path -Parent $env:SKEET_BUILD_SELF
$TempScript = $null

function Get-MissingSourceItems([string]$Path) {
    foreach ($File in @('CMakeLists.txt', 'build-linux-cross.py')) {
        if (-not (Test-Path -LiteralPath (Join-Path $Path $File) -PathType Leaf)) { $File }
    }
    foreach ($Directory in @('include', 'src', 'third_party\luajit')) {
        if (-not (Test-Path -LiteralPath (Join-Path $Path $Directory) -PathType Container)) { $Directory }
    }
}

function Test-SourceRoot([string]$Path) {
    return (@(Get-MissingSourceItems $Path).Count -eq 0)
}

function Require-SourceRoot([string]$Path) {
    $Missing = @(Get-MissingSourceItems $Path)
    if ($Missing.Count -gt 0) {
        throw "Incomplete project at $Path. Missing: $($Missing -join ', '). Use the complete project from the same revision as src."
    }
    return $Path
}

function To-LinuxPath([string]$Path) {
    $Raw = & $Wsl @DistroArgs --exec /usr/bin/wslpath -a -u ($Path.Replace('\', '/'))
    $Code = $LASTEXITCODE
    if ($Code -ne 0) { throw "WSL cannot access: $Path" }
    $Linux = (($Raw | Out-String).Replace([string][char]0, '')).Trim()
    if (-not $Linux.StartsWith('/')) { throw "WSL did not return a Linux path for: $Path" }
    return $Linux
}

try {
    if ($env:SKEET_BUILD_SOURCE) {
        $Requested = (Resolve-Path -LiteralPath $env:SKEET_BUILD_SOURCE).ProviderPath
        if (-not (Test-Path -LiteralPath $Requested -PathType Container)) {
            throw "Extract the archive and pass the folder containing CMakeLists.txt: $Requested"
        }
        $Source = Require-SourceRoot $Requested
    } elseif (Test-SourceRoot $BaseDir) {
        $Source = $BaseDir
    } else {
        $Candidates = @(Get-ChildItem -LiteralPath $BaseDir -Directory |
            Where-Object { Test-SourceRoot $_.FullName })
        if ($Candidates.Count -gt 1) {
            throw "Multiple source projects found: $($Candidates.Name -join ', '). Drag the intended project folder onto build.cmd."
        }
        if ($Candidates.Count -eq 1) {
            $Source = $Candidates[0].FullName
        } elseif (Test-Path -LiteralPath (Join-Path $BaseDir 'src') -PathType Container) {
            $Source = Require-SourceRoot $BaseDir
        } else {
            throw 'No complete source project found. Put build.cmd inside the project or beside its folder, or drag the project folder onto build.cmd.'
        }
    }
    $WslLocation = Get-Command wsl.exe -CommandType Application -ErrorAction SilentlyContinue |
        Select-Object -First 1
    if ($WslLocation) {
        $Wsl = $WslLocation.Path
    } else {
        $Wsl = Join-Path $env:WINDIR 'Sysnative\wsl.exe'
        if (-not (Test-Path -LiteralPath $Wsl)) { throw 'WSL is required. Install and initialize a Linux distribution first.' }
    }
    $DistroArgs = @()
    if ($env:SKEET_WSL_DISTRO) {
        $DistroArgs = @('-d', $env:SKEET_WSL_DISTRO)
    }
    $env:WSLENV = (@($env:WSLENV, 'SKEET_LLVM_MINGW_ROOT', 'SKEET_CMAKE',
        'SKEET_HOST32_CC', 'SKEET_BUILD_JOBS') | Where-Object { $_ }) -join ':'

    $Result = Join-Path $BaseDir 'DLL_Build_Result'
    New-Item -ItemType Directory -Path $Result -Force | Out-Null
    [Console]::OutputEncoding = New-Object System.Text.UTF8Encoding($false)
    $LinuxSource = To-LinuxPath $Source
    $LinuxResult = To-LinuxPath $Result

    $Bash = @'
set -Eeuo pipefail
src=$1
out=$2
export LC_ALL=C
export PYTHONDONTWRITEBYTECODE=1

fail() {
    printf 'ERROR: %s\n' "$*" >&2
    exit 1
}

llvm_present() {
    local program
    for program in i686-w64-mingw32-clang i686-w64-mingw32-clang++ i686-w64-mingw32-windres llvm-ar llvm-ranlib; do
        [[ -x "$1/bin/$program" ]] || return 1
    done
}

find_llvm() {
    local candidate compiler
    if [[ -n ${SKEET_LLVM_MINGW_ROOT:-} ]]; then
        llvm_present "$SKEET_LLVM_MINGW_ROOT" ||
            fail "Invalid SKEET_LLVM_MINGW_ROOT: $SKEET_LLVM_MINGW_ROOT"
        realpath -- "$SKEET_LLVM_MINGW_ROOT"
        return
    fi
    if compiler=$(type -P i686-w64-mingw32-clang); then
        for candidate in "$(dirname -- "$(dirname -- "$compiler")")" \
                         "$(dirname -- "$(dirname -- "$(realpath -- "$compiler")")")"; do
            if llvm_present "$candidate"; then
                realpath -- "$candidate"
                return
            fi
        done
    fi
    for candidate in "$HOME"/.local/opt/llvm-mingw* "$HOME"/llvm-mingw* /opt/llvm-mingw* \
                     /usr/local/llvm-mingw* "$HOME"/.cache/skeet-dll-builder/*/tools/llvm-mingw*; do
        if llvm_present "$candidate"; then
            realpath -- "$candidate"
            return
        fi
    done
    fail 'Install Linux LLVM-MinGW or set SKEET_LLVM_MINGW_ROOT to its Linux root directory.'
}

find_cmake() {
    local candidate
    if candidate=$(type -P -- "${SKEET_CMAKE:-cmake}"); then
        printf '%s\n' "$candidate"
        return
    fi
    if [[ -z ${SKEET_CMAKE:-} ]]; then
        for candidate in "$HOME"/.cache/skeet-dll-builder/*/tools/cmake*/bin/cmake; do
            if [[ -x "$candidate" ]]; then
                printf '%s\n' "$candidate"
                return
            fi
        done
    fi
    fail 'Install CMake 3.21 or newer in Linux or set SKEET_CMAKE to its executable.'
}

install_dependencies() {
    local -a apt=(apt-get)
    type -P apt-get >/dev/null ||
        fail "Install these Linux packages with your package manager: $*"
    if ((EUID != 0)); then
        type -P sudo >/dev/null || fail "Install these Linux packages as administrator: $*"
        apt=(sudo apt-get)
    fi
    "${apt[@]}" update
    "${apt[@]}" install -y --no-install-recommends "$@"
}

probe_host() {
    local compiler=$1 resolved
    resolved=$(type -P -- "$compiler") || return 1
    printf '#!/bin/bash\nexec %q -m32 "$@"\n' "$resolved" > "$work/host32-cc"
    chmod +x "$work/host32-cc"
    if "$work/host32-cc" -static "$work/host-probe.c" -o "$work/host-probe" > "$work/host-probe.log" 2>&1; then
        if "$work/host-probe"; then return 0; fi
        fail 'The Linux environment cannot run 32-bit x86 programs. LuaJIT requires a runnable i386 build host.'
    fi
    return 1
}

find_host() {
    if [[ -n ${SKEET_HOST32_CC:-} ]]; then
        if ! probe_host "$SKEET_HOST32_CC"; then
            if [[ -f "$work/host-probe.log" ]]; then cat "$work/host-probe.log"; fi
            fail "SKEET_HOST32_CC cannot build a static i386 Linux program: $SKEET_HOST32_CC"
        fi
    elif ! probe_host i686-linux-musl-gcc && ! probe_host cc && ! probe_host clang; then
        install_dependencies gcc-multilib
        if ! probe_host gcc; then
            if [[ -f "$work/host-probe.log" ]]; then cat "$work/host-probe.log"; fi
            fail 'A 32-bit Linux C compiler with static C libraries is required for LuaJIT.'
        fi
    fi
}

build_project() {
    local llvm cmake jobs
    local -a missing=()
    printf 'Source project: %s\n' "$src"
    llvm=$(find_llvm)
    cmake=$(find_cmake)
    jobs=${SKEET_BUILD_JOBS:-2}
    [[ "$jobs" =~ ^[1-9][0-9]?$ ]] && ((jobs <= 64)) || fail 'SKEET_BUILD_JOBS must be 1..64.'

    type -P python3 >/dev/null || missing+=(python3)
    type -P make >/dev/null || missing+=(make)
    if ((${#missing[@]})); then
        install_dependencies "${missing[@]}"
    fi

    work=$(mktemp -d /tmp/skeet-build.XXXXXX)
    publish=
    trap 'rm -rf -- "$work"; if [[ -n "$publish" ]]; then rm -rf -- "$publish"; fi' EXIT
    cat > "$work/host-probe.c" <<'PROBE'
#include <stdio.h>
_Static_assert(sizeof(void *) == 4, "i386 host required");
int main(void) { return puts("Verified runnable i386 Linux compiler.") < 0; }
PROBE
    find_host

    printf '\nBuilding Windows x86 DLL with LLVM-MinGW at %s\n' "$llvm"
    python3 -u "$src/build-linux-cross.py" --llvm-root "$llvm" --host32-cc "$work/host32-cc" \
        --cmake "$cmake" --build-dir "$work/build" --jobs "$jobs"

    publish=$(mktemp -d "$out/.publish.XXXXXX")
    cp -- "$work/build/client/bin/skeet_client.dll" "$publish/"
    cp -- "$work/build/build_result.json" "$publish/"
    cp -- "$work/build/luajit-abi/abi_check.json" "$publish/abi_checks.json"
    (cd "$publish" && sha256sum skeet_client.dll > skeet_client.sha256.txt)
    mv -f -- "$publish"/{skeet_client.dll,build_result.json,abi_checks.json,skeet_client.sha256.txt} "$out/"
    printf '\nSUCCESS: %s/skeet_client.dll\n' "$out"
}

build_project 2>&1 | tee -- "$out/build.log"
'@
    $TempScript = [IO.Path]::GetTempFileName()
    [IO.File]::WriteAllText($TempScript, $Bash.Replace("`r", '') + "`n", (New-Object System.Text.UTF8Encoding($false)))
    $LinuxScript = To-LinuxPath $TempScript
    Write-Host "Building in WSL. See $Result\build.log"
    & $Wsl @DistroArgs --exec /bin/bash $LinuxScript $LinuxSource $LinuxResult
    if ($LASTEXITCODE -ne 0) { throw "Build failed. See $Result\build.log" }
    Write-Host "DONE: $Result\skeet_client.dll" -ForegroundColor Green
    exit 0
} catch {
    Write-Host ('ERROR: ' + $_.Exception.Message) -ForegroundColor Red
    exit 1
} finally {
    if ($TempScript) { Remove-Item -LiteralPath $TempScript -Force -ErrorAction SilentlyContinue }
}
#==SKEET_PS_END==
