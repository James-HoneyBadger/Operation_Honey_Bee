@echo off
set SRC=%~dp0
if "%1"=="rollup" goto rollup
if "%1"=="msi" goto msi
if "%1"=="bits" goto bits
if "%1"=="dns" goto dns
if "%1"=="ie6" goto ie6
if "%1"=="kernel" goto kernel
if "%1"=="python" goto python
if "%1"=="test" goto test
echo Operation Honey Bee 0.1.0 experimental installer
echo Run from an Administrator command prompt on English Windows 2000 SP4.
echo One stage at a time. Read the guide and reboot/checkpoint between stages.
echo INSTALL rollup ^| msi ^| bits ^| dns ^| ie6 ^| kernel ^| python ^| test
goto end
:rollup
start "" /wait "%SRC%ROLLUP1.EXE"
goto status
:msi
start "" /wait "%SRC%MSI31.EXE"
goto status
:bits
start "" /wait "%SRC%BITS20.EXE"
goto status
:dns
start "" /wait "%SRC%DNSFIX.EXE"
goto status
:ie6
if exist C:\IE6\ie6setup.exe goto ie6run
xcopy "%SRC%IE6\*.*" C:\IE6\ /E /I /Y
if errorlevel 1 goto failed
:ie6run
cd /d C:\IE6
start /wait C:\IE6\ie6setup.exe
goto status
:kernel
if exist C:\KERNEL\setup.cmd goto kernelrun
xcopy "%SRC%KERNEL\*.*" C:\KERNEL\ /E /I /Y
if errorlevel 1 goto failed
:kernelrun
cd /d C:\KERNEL
call C:\KERNEL\setup.cmd
echo Review the vendor installer result. Reboot when required and rerun this stage.
goto end
:python
if exist C:\PY379\python.exe goto existing
xcopy "%SRC%PY379\*.*" C:\PY379\ /E /I /Y
if errorlevel 1 goto failed
xcopy "%SRC%UCRT\*.*" C:\PY379\ /Y
if errorlevel 1 goto failed
goto test
:existing
echo C:\PY379 already exists. Inspect or rename it before installing again.
exit /b 1
:test
cd /d C:\PY379
if not exist python.exe goto failed
python.exe -V
if errorlevel 1 goto failed
python.exe QUALIFY.PY > RESULT.TXT 2>&1
set RC=%ERRORLEVEL%
type RESULT.TXT
echo Test exit %RC%
exit /b %RC%
:status
set RC=%ERRORLEVEL%
echo Installer returned %RC%. Verify the installed component before proceeding.
exit /b %RC%
:failed
echo Stage failed. Stop and inspect; do not proceed to the next stage.
exit /b 1
:end
