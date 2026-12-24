/* Experimental NT 5.0 x86 read-only capability probes; disposable pages only.
 * No driver installation, kernel calls or device changes. */
#define WINVER 0x0500
#define _WIN32_WINNT 0x0500
#include <windows.h>
#include <psapi.h>
#include <stdio.h>

static unsigned passed, failed;
static void check(int ok, const char *name) {
 if(ok) { ++passed; printf("PASS %s\n",name); }
 else { ++failed; printf("FAIL %s\n",name); }
}
static int power_of_two(DWORD n) { return n && (n & (n-1U)) == 0; }

int main(void) {
 OSVERSIONINFOA ver;
 SYSTEM_INFO sys;
 MEMORYSTATUS mem;
 MEMORY_BASIC_INFORMATION mbi;
 DWORD_PTR proc=0, machine=0;
 LPVOID page;
 DWORD previous=0;
 LPVOID drivers[1024];
 DWORD needed=0, i, named=0;
 char name[MAX_PATH];
 BOOL present;
 ZeroMemory(&ver,sizeof(ver)); ver.dwOSVersionInfoSize=sizeof(ver);
 present=GetVersionExA(&ver);
 check(present && ver.dwPlatformId==VER_PLATFORM_WIN32_NT &&
       ver.dwMajorVersion==5 && ver.dwMinorVersion==0,"exact NT 5.0");
 GetSystemInfo(&sys);
 check(sys.wProcessorArchitecture==PROCESSOR_ARCHITECTURE_INTEL,"x86 guest");
 check(power_of_two(sys.dwPageSize) && power_of_two(sys.dwAllocationGranularity) &&
       sys.dwAllocationGranularity>=sys.dwPageSize,"page and allocation granularity");
 check(sys.dwNumberOfProcessors>0,"processor count");
 present=GetProcessAffinityMask(GetCurrentProcess(),&proc,&machine);
 check(present && proc && machine && (proc & ~machine)==0,"process affinity subset");
 ZeroMemory(&mem,sizeof(mem)); mem.dwLength=sizeof(mem); GlobalMemoryStatus(&mem);
 check(mem.dwTotalPhys>0 && mem.dwAvailPhys<=mem.dwTotalPhys,"read-only memory status");
 printf("OBSERVED page=%lu granularity=%lu processors=%lu\n",
        (unsigned long)sys.dwPageSize,(unsigned long)sys.dwAllocationGranularity,
        (unsigned long)sys.dwNumberOfProcessors);
 if(power_of_two(sys.dwPageSize) && sys.dwPageSize <= 65536U) {
  page=VirtualAlloc(NULL,sys.dwPageSize,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
  check(page!=NULL,"disposable page allocation");
  if(page) {
   ((volatile unsigned char*)page)[0]=0x5a;
   check(((volatile unsigned char*)page)[0]==0x5a,"disposable page readback");
   ZeroMemory(&mbi,sizeof(mbi));
   check(VirtualQuery(page,&mbi,sizeof(mbi))==sizeof(mbi) &&
         mbi.State==MEM_COMMIT && mbi.Protect==PAGE_READWRITE,"committed page query");
   check(VirtualProtect(page,sys.dwPageSize,PAGE_READONLY,&previous) &&
         previous==PAGE_READWRITE,"disposable page protection");
   ZeroMemory(&mbi,sizeof(mbi));
   check(VirtualQuery(page,&mbi,sizeof(mbi))==sizeof(mbi) &&
         mbi.Protect==PAGE_READONLY,"read-only page query");
   check(VirtualFree(page,0,MEM_RELEASE),"disposable page released");
  }
 } else check(0,"page probe precondition");
 present=EnumDeviceDrivers(drivers,sizeof(drivers),&needed);
 check(present && needed>0 && needed<=sizeof(drivers) &&
       needed%sizeof(drivers[0])==0,"bounded loaded driver enumeration");
 if(present && needed>0 && needed<=sizeof(drivers) && needed%sizeof(drivers[0])==0) {
  for(i=0;i<needed/sizeof(drivers[0]);i++) {
   if(drivers[i] && GetDeviceDriverBaseNameA(drivers[i],name,sizeof(name))) ++named;
  }
  /* Do not disclose kernel addresses or driver paths in logs. */
  printf("OBSERVED driver_entries=%lu retrievable_names=%lu\n",
         (unsigned long)(needed/sizeof(drivers[0])),(unsigned long)named);
  check(named>0,"at least one loaded driver name available");
 }
 printf("PHXHWTEST %u PASS %u FAIL\n",passed,failed);
 return failed?1:0;
}
