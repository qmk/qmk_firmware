@echo off
rem Compiles the wulkan_split firmware (via + default keymaps) in QMK's Docker image.
rem Needs Docker Desktop running. Takes a few minutes.
rem Output (qmk_firmware root): handwired_wulkan_split_via.hex, handwired_wulkan_split_default.hex
rem
rem The repo is copied into the container first: building directly on the Windows folder is very
rem slow and can hang. The "error: pathspec 'lib/...'", "git describe" and "not a git repository"
rem messages come from that copy and are harmless.
cd /d "%~dp0..\..\..\.."
docker run --rm -v "%CD%:/src" ghcr.io/qmk/qmk_cli sh -c "mkdir /q && cd /src && tar --exclude=./.git --exclude=./.build --exclude='./*.hex' --exclude='./*.bin' -cf - . | tar -xf - -C /q && cd /q && git init -q && make handwired/wulkan_split:via handwired/wulkan_split:default && cp handwired_wulkan_split_via.hex handwired_wulkan_split_default.hex /src/"
if errorlevel 1 (echo. & echo BUILD FAILED) else (echo. & echo Done: %CD%\handwired_wulkan_split_via.hex)
pause
