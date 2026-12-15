@echo off
for %%f in (D:\bin\*.*) do if not exist C:\HBCyg\bin\%%~nxf copy /b %%f C:\HBCyg\bin\ >nul
call C:\HBCyg\cyg.cmd /cygdrive/d/add.sh
if errorlevel 1 exit /b 1
call D:\go.cmd
