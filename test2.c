#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
DWORD WINAPI cpu_burner(LPVOID arg) {
    volatile double result = 1.0;
    while (1) {
        result = sin(result) * cos(result) + tan(result);
    }
    return 0;
}
int main() {
    SYSTEM_INFO sysinfo;
    GetSystemInfo(&sysinfo);
    DWORD num_cores = sysinfo.dwNumberOfProcessors;
    printf("Phat hien %lu loi CPU. Dang khoi chay %lu luong de stress test...\n", num_cores, num_cores);
    HANDLE* threads = (HANDLE*)malloc(num_cores * sizeof(HANDLE));
    for (DWORD i = 0; i < num_cores; i++) {
        threads[i] = CreateThread(NULL, 0, cpu_burner, NULL, 0, NULL);
        if (threads[i] == NULL) {
            printf("Loi: Khong the tao luong thu %lu\n", i);
            return 1;
        }
    }
    WaitForMultipleObjects(num_cores, threads, TRUE, INFINITE);
    for (DWORD i = 0; i < num_cores; i++) {
        CloseHandle(threads[i]);
    }
    free(threads);
    return 0;
}