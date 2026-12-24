@echo off
setlocal
set ERRORLEVEL=
>COM1 echo PYQA_START
if exist C:\PHXTOOLS goto fail
md C:\PHXTOOLS
if errorlevel 1 goto fail
>COM1 echo PYQA_MSI_BEGIN
start /wait "" msiexec.exe /a D:\PYTHON.MSI /qn TARGETDIR=C:\PHXTOOLS\PYTHON /l*v C:\PHXTOOLS\PYTHON.LOG
set MSIRC=%ERRORLEVEL%
echo PYTHON_MSI_EXIT=%MSIRC%
>COM1 echo PYQA_MSI_RC=%MSIRC%
if not "%MSIRC%"=="0" goto fail
>COM1 echo PYQA_MSI_DONE
>COM1 echo PYQA_INSTALL_BEGIN
start /wait "" msiexec.exe /i D:\PYTHON.MSI /qn ALLUSERS=1 TARGETDIR=C:\PHXTOOLS\PYINST REBOOT=ReallySuppress /l*v C:\PHXTOOLS\PYINSTALL.LOG
set INSTALLRC=%ERRORLEVEL%
echo PYTHON_INSTALL_EXIT=%INSTALLRC%
>COM1 echo PYQA_INSTALL_RC=%INSTALLRC%
if not "%INSTALLRC%"=="0" goto fail
set PYTHONHOME=
set PYTHONPATH=
if not exist C:\PHXTOOLS\PYINST\python.exe goto fail
>COM1 echo PYQA_INSTALLED_RUNTIME_BEGIN
C:\PHXTOOLS\PYINST\python.exe -E -s -B D:\PYTEST.PY
if errorlevel 1 goto fail
echo PYQA_INSTALLED_RUNTIME_PASS
>COM1 echo PYQA_EXTRACTED_RUNTIME_BEGIN
set PYEXE=
for /f "delims=" %%P in ('dir /s /b C:\PHXTOOLS\PYTHON\python.exe 2^>nul') do (
 if defined PYEXE goto fail
 set "PYEXE=%%P"
)
if not defined PYEXE goto fail
"%PYEXE%" -E -s -B D:\PYTEST.PY
if errorlevel 1 goto fail
echo PYQA_EXTRACTED_RUNTIME_PASS
exit /b 0
:fail
>COM1 echo PYQA_FAILURE
echo PYTHON QA FAIL - preserve overlay and installer logs
exit /b 1
