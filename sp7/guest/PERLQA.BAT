@echo off
setlocal
set ERRORLEVEL=
set PERL5LIB=
set PERL5OPT=
if exist C:\PHXTOOLS\PERL goto fail
echo PERL_MSI_BEGIN>COM1
start /wait "" msiexec.exe /a D:\PERL.MSI /qn TARGETDIR=C:\PHXTOOLS\PERL /l*v C:\PHXTOOLS\PERL.LOG
set MSI_RC=%ERRORLEVEL%
echo PERL_MSI_EXIT=%MSI_RC%
if not "%MSI_RC%"=="0" goto fail
set PLEXE=
for /f "delims=" %%P in ('dir /s /b C:\PHXTOOLS\PERL\perl.exe 2^>nul') do (
 if defined PLEXE goto fail
 set "PLEXE=%%P"
)
if not defined PLEXE goto fail
for %%P in ("%PLEXE%") do set "PATH=%%~dpP;%PATH%"
echo PERL_NATIVE_RUNTIME_BEGIN
"%PLEXE%" -e "die qq(version mismatch) unless $] == 5.012003; print qq(PERL_VERSION_5.12.3_OK\n)"
if errorlevel 1 goto fail
"%PLEXE%" D:\PERLTEST.PL
if errorlevel 1 goto fail
echo PERL_NATIVE_RUNTIME_PASS
exit /b 0
:fail
echo PERL_NATIVE_RUNTIME_FAIL
exit /b 1
