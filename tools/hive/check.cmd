@echo off
call C:\HBCyg\cyg.cmd /cygdrive/d/test.sh
if errorlevel 1 exit /b 1
call C:\HBCyg\cyg.cmd -c "exit 37"
echo Quoted exit %errorlevel%
if not "%errorlevel%"=="37" exit /b 1
call C:\HBCyg\cyg.cmd /cygdrive/d/fail.sh
echo Script exit %errorlevel%
if not "%errorlevel%"=="37" exit /b 1
exit /b 0
