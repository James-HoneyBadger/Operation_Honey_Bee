@echo off
setlocal
cd /d C:\HBCyg
set PATH=C:\HBCyg\bin;%SystemRoot%\system32;%SystemRoot%
set HOME=/home
set TERM=cygwin
set TEMP=C:\HBCyg\tmp
set TMP=C:\HBCyg\tmp
bin\bash.exe --noprofile --norc %*
exit /b %errorlevel%
