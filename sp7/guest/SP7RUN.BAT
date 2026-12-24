@echo off
setlocal
D:
cd \
mode COM1: baud=38400 parity=n data=8 stop=1
echo SP7_COMBINED_START>COM1
set LOG=%TEMP%\SP7-SMOKE.TXT
echo BRASSYN SP7 COMBINED SMOKE > "%LOG%"
call PYQA.BAT >> "%LOG%" 2>&1
if errorlevel 1 goto fail
C:\PHXTOOLS\PYINST\python.exe -E -s -B D:\GNUTEST.PY >> "%LOG%" 2>&1
if errorlevel 1 goto fail
call PERLQA.BAT >> "%LOG%" 2>&1
if errorlevel 1 goto fail
JSTEST.EXE >> "%LOG%" 2>&1
if errorlevel 1 goto fail
LUA.EXE -v >> "%LOG%" 2>&1
if errorlevel 1 goto fail
LUA.EXE LUATEST.LUA >> "%LOG%" 2>&1
if errorlevel 1 goto fail
LUA.EXE LUAEXT.LUA >> "%LOG%" 2>&1
if errorlevel 1 goto fail
PHXHWTEST.EXE >> "%LOG%" 2>&1
if errorlevel 1 goto fail
md C:\PHXTOOLS\DRIVER
copy D:\PHXKRNL.SYS C:\PHXTOOLS\DRIVER\ >nul
if errorlevel 1 goto fail
copy D:\KRNLTEST.EXE C:\PHXTOOLS\DRIVER\ >nul
if errorlevel 1 goto fail
C:
cd \PHXTOOLS\DRIVER
KRNLTEST.EXE >> "%LOG%" 2>&1
if errorlevel 1 goto fail
echo SP7_COMBINED_EXIT=0 >> "%LOG%"
goto report
:fail
echo SP7_COMBINED_EXIT=1 >> "%LOG%"
:report
type "%LOG%"
type "%LOG%" > COM1
pause
