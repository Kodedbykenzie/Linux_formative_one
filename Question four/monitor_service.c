#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <stdbool.h>

volatile bool running = true;

void handle_sigint(int sig) {
    printf("\n[Monitor Service] Monitor Service shutting down safely.\n");
    running = false;
}

void handle_sigusr1(int sig) {
    printf("\n[Monitor Service] System status requested by administrator.\n");
}

void handle_sigterm(int sig) {
    printf("\n[Monitor Service] Emergency shutdown signal received.\n");
    exit(0);
}

int main() {
    // Register signal handlers
    signal(SIGINT, handle_sigint);
    signal(SIGUSR1, handle_sigusr1);
    signal(SIGTERM, handle_sigterm);

    printf("[Monitor Service] Service started. PID: %d\n", getpid());

    while (running) {
        printf("[Monitor Service] System running normally...\n");
        sleep(5);
    }

    printf("[Monitor Service] Exiting...\n");
    return 0;
}
