# GNU tools for Windows 2000

This experimental installer uses the existing Phoenix tools media and
Python 3.7.9 on the offline SP5 test image. It is a separate add-on.
No GNU binaries are distributed here.

## Try it on a disposable VM

1. Take a checkpoint. Use trusted media containing the original GNU folder
   from phoenix-tools.iso, including both HTML notices. Put hbgnu.py beside
   that folder. The script runs the supplied programs as administrator.
2. Sign in as administrator. From CMD, run the following with the CD in D.
   Change the drive or Python path as needed.

~~~bat
C:\py379\python.exe D:\hbgnu.py install
C:\py379\python.exe D:\hbgnu.py check
~~~

3. Eject the CD and restart. Try `dir C:\GNU\bin | grep grep` and `ls C:\GNU\bin`.
   Native find and sort retain priority on a standard Windows PATH.
   Use gfind, gsort and gmkdir to request GNU behavior explicitly.
4. To remove the tools, reinsert the same media, run
   `C:\py379\python.exe D:\hbgnu.py remove` and reboot.

The installer requires a new C:\GNU\bin directory. It appends that directory
to the machine PATH and records the original value and file hashes in
hbgnu.json. Keep administrator control of the directory and its parent.
Hashes detect changes since installation and do not authenticate the CD.
If PATH or installed files change, review manually before removal.
Repeat installation verifies the current files. It does not upgrade them.

## Pilot results

On a disposable offline copy of Phoenix-SP5-CleanQA-B, install, check,
repeat install, removal and reinstall passed. All 20 executables returned
success for --version. Functional checks covered find, sort, gfind, gsort
and grep. Full command compatibility and upgrades remain untested.

After ejecting the CD and rebooting, both commands in step 3 worked
from a fresh CMD prompt without a manual PATH change.
