#include <windows.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int crash_count;
    int total_restarts;
    int avg_lifetime;
    char status[20];
    char recovery_strategy[20];
    PROCESS_INFORMATION pi;
    time_t start_time;
} Service;

Service service = {"Main Service", 0, 0, 10, "stopped", "restart", {0}, 0};

void update_dashboard() {
    FILE *f = fopen("dashboard_data.json", "w");
    if (f) {
        float success_rate = service.total_restarts > 0 ? 
            ((service.total_restarts - service.crash_count) * 100.0 / service.total_restarts) : 100.0;
        
        fprintf(f, "{\"total_restarts\":%d,\"crash_count\":%d,\"status\":\"%s\",\"current_pid\":%d,\"strategy\":\"%s\",\"success_rate\":%.1f}",
                service.total_restarts, service.crash_count, service.status, 
                service.pi.dwProcessId, service.recovery_strategy, success_rate);
        fclose(f);
        printf("Dashboard updated: %s | PID: %d | Strategy: %s\n", service.status, service.pi.dwProcessId, service.recovery_strategy);
    }
}

void analyze_and_recover(int exit_code) {
    int lifetime = (int)(time(NULL) - service.start_time);
    service.avg_lifetime = (service.avg_lifetime + lifetime) / 2;
    
    if (exit_code != 0) {
        service.crash_count++;
        strcpy(service.status, "crashed");
        
        if (service.crash_count > 2) {
            strcpy(service.recovery_strategy, "escalate");
            printf("CRITICAL: Service crashing repeatedly!\n");
        } else if (lifetime < 8) {
            strcpy(service.recovery_strategy, "delay");
            printf("Unstable - Adding 10s cooldown\n");
        } else {
            strcpy(service.recovery_strategy, "restart");
        }
    } else {
        strcpy(service.status, "completed");
        strcpy(service.recovery_strategy, "restart");
        service.crash_count = 0;
    }
}

void start_service() {
    STARTUPINFO si = {0};
    si.cb = sizeof(si);
    
    if (CreateProcess(NULL, "service_os.exe", NULL, NULL, FALSE, 
                     CREATE_NEW_CONSOLE, NULL, NULL, &si, &service.pi)) {
        strcpy(service.status, "running");
        service.start_time = time(NULL);
        service.total_restarts++;
        printf("STARTED Service (PID: %d)\n", service.pi.dwProcessId);
    } else {
        strcpy(service.status, "failed");
        printf("FAILED to start service\n");
    }
}

int main() {
    printf("AI-POWERED PROCESS ORCHESTRATOR\n");
    printf("================================\n");
    printf("Dashboard URL: http://localhost:8080\n");
    printf("Each service runs for 10-15 seconds\n");
    printf("Press Enter to start monitoring...");
    getchar();
    
    int max_restarts = 6;  // Reduced for demo
    int restarts = 0;
    
    update_dashboard();
    
    while (restarts < max_restarts) {
        printf("\n--- Deployment %d ---\n", restarts + 1);
        
        start_service();
        update_dashboard();
        
        printf("Service will run for 10-15 seconds. Check Task Manager now!\n");
        
        WaitForSingleObject(service.pi.hProcess, INFINITE);
        
        DWORD exit_code;
        GetExitCodeProcess(service.pi.hProcess, &exit_code);
        
        printf("Process exited with code: %d\n", exit_code);
        analyze_and_recover(exit_code);
        update_dashboard();
        
        CloseHandle(service.pi.hProcess);
        CloseHandle(service.pi.hThread);
        
        // Longer delays between restarts
        if (strcmp(service.recovery_strategy, "delay") == 0) {
            printf("Cooling down for 10 seconds...\n");
            Sleep(10000);
        } else if (strcmp(service.recovery_strategy, "escalate") == 0) {
            printf("Escalation protocol - waiting 8 seconds\n");
            Sleep(8000);
        } else {
            printf("Restarting in 5 seconds...\n");
            Sleep(5000);
        }
        
        restarts++;
    }
    
    printf("\nFINAL REPORT:\n");
    printf("Total restarts: %d | Crash count: %d | Success rate: %.1f%%\n", 
           service.total_restarts, 
           service.crash_count,
           ((service.total_restarts - service.crash_count) * 100.0) / service.total_restarts);
    
    printf("\nDashboard remains active at: http://localhost:8080\n");
    
    return 0;
}