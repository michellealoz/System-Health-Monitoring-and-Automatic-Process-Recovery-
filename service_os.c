#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    printf(" SERVICE PROCESS - PID: %d\n", GetCurrentProcessId());
    printf("============================\n");
    
    srand((unsigned)time(NULL));
    int action = rand() % 3;
    int runtime = 8 + (rand() % 5); // Run for 8-12 seconds
    
    printf("Service starting... (Will run for %d seconds)\n", runtime);
    Sleep(3000);  // 3 seconds startup
    
    printf("Service running main operations...\n");
    Sleep(runtime * 1000);  // Main runtime
    
    if (action == 0) {
        printf(" CRASH: Division by zero\n");
        Sleep(2000);  // 2 seconds before crash
        int x = 10 / 0;
        return 1;
    }
    else if (action == 1) {
        printf(" CRASH: Null pointer access\n");
        Sleep(2000);  // 2 seconds before crash
        int *ptr = NULL;
        *ptr = 42;
        return 1;
    }
    else {
        printf(" NORMAL: Service completed successfully\n");
        Sleep(2000);  // 2 seconds graceful shutdown
        return 0;
    }
}