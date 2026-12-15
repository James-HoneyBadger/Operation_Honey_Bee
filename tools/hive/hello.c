#include <stdio.h>
#include <windows.h>

int main(void) {
    OSVERSIONINFOA os = {0};
    os.dwOSVersionInfoSize = sizeof(os);
    if (!GetVersionExA(&os))
        return 1;
    printf("Hello from Operation Honey Bee!\n");
    printf("Windows %lu.%lu build %lu, %s\n", os.dwMajorVersion, os.dwMinorVersion,
           os.dwBuildNumber, os.szCSDVersion);
    printf("GCC %s, %u-bit Win32\n", __VERSION__, (unsigned)(8 * sizeof(void *)));
    return 0;
}
