// Laceyann Demus
// Bitwise Security System
// This program is supposed to simulate a bitwise security system using the bitwise operators.Tis program also shows whether the are turned ON or OFF when running he code.



#include <stdio.h>
/* Part 1: Define Bit Masks using bit shifting */
#define GUEST_ACCESS  (1 << 0)
#define REMOTE_ACCESS (1 << 1)
#define LOGGING       (1 << 2)
#define ENCRYPTION    (1 << 3)
#define FIREWALL      (1 << 4)
#define TWO_FACTOR    (1 << 5)
#define AUTO_UPDATE   (1 << 6)
#define ADMIN_MODE    (1 << 7)

/* Function Prototypes */

void enableFeature(unsigned int* config, unsigned int mask);
void disableFeature(unsigned int* config, unsigned int mask);
void toggleFeature(unsigned int* config, unsigned int mask);
int isFeatureEnabled(unsigned int config, unsigned int mask);
void displayConfiguration(unsigned int config);
void displayBinary(unsigned int config);
int isSecure(unsigned int config);

int main() {
    unsigned int securityConfig = 0;

    printf("====================================\n");
    printf("     CYBERSHIELD SECURITY SYSTEM    \n");
    printf("====================================\n\n");

    printf("Initial Configuration (Test 1 Start):\n");
    displayBinary(securityConfig);
    printf("\n");

    printf("Enabling Firewall, Logging, and Encryption...\n");
    enableFeature(&securityConfig, FIREWALL);
    enableFeature(&securityConfig, LOGGING);
    enableFeature(&securityConfig, ENCRYPTION);

    printf("Current Configuration:\n");
    displayBinary(securityConfig);
    printf("(Expected: 00011100)\n\n");

    printf("Disabling Logging (Test 2)...\n");
    disableFeature(&securityConfig, LOGGING);

    printf("Current Configuration:\n");
    displayBinary(securityConfig);
    printf("(Expected: 00011000)\n\n");


    printf("Toggling Firewall (Test 3)...\n");
    toggleFeature(&securityConfig, FIREWALL);

    printf("Current Configuration:\n");
    displayBinary(securityConfig);
    printf("(Expected: 00001000)\n\n");


    printf("Checking Security Features...\n");

    if (isFeatureEnabled(securityConfig, ENCRYPTION)) {
        printf("Encryption: ON\n");
    }
    else {
        printf("Encryption: OFF\n");
    }

    if (isFeatureEnabled(securityConfig, REMOTE_ACCESS)) {
        printf("Remote Access: ON\n");
    }
    else {
        printf("Remote Access: OFF\n");
    }
    printf("\n");


    displayConfiguration(securityConfig);
    if (isSecure(securityConfig)) {
        printf("System Status: SECURE\n");
    }
    else {
        printf("System Status: NOT SECURE (Admin, Encryption, and Firewall required)\n");
    }

    return 0;
}
/* Part 2: Turn a feature ON using bitwise OR */

void enableFeature(unsigned int* config, unsigned int mask) {
    *config |= mask;
}


void disableFeature(unsigned int* config, unsigned int mask) {
    *config &= ~mask;
}


void toggleFeature(unsigned int* config, unsigned int mask) {
    *config ^= mask;
}


int isFeatureEnabled(unsigned int config, unsigned int mask) {
    return (config & mask) != 0;
}

void displayConfiguration(unsigned int config) {
    printf("===== SECURITY CONFIGURATION =====\n");
    printf("Guest Access:              %s\n", isFeatureEnabled(config, GUEST_ACCESS) ? "ON" : "OFF");
    printf("Remote Access:             %s\n", isFeatureEnabled(config, REMOTE_ACCESS) ? "ON" : "OFF");
    printf("Logging:                   %s\n", isFeatureEnabled(config, LOGGING) ? "ON" : "OFF");
    printf("Encryption:                %s\n", isFeatureEnabled(config, ENCRYPTION) ? "ON" : "OFF");
    printf("Firewall:                  %s\n", isFeatureEnabled(config, FIREWALL) ? "ON" : "OFF");
    printf("Two-Factor Authentication: %s\n", isFeatureEnabled(config, TWO_FACTOR) ? "ON" : "OFF");
    printf("Automatic Updates:         %s\n", isFeatureEnabled(config, AUTO_UPDATE) ? "ON" : "OFF");
    printf("Administrator Mode:        %s\n", isFeatureEnabled(config, ADMIN_MODE) ? "ON" : "OFF");
    printf("==================================\n\n");
}

void displayBinary(unsigned int config) {
    for (int i = 7; i >= 0; i--) {
        int bit = (config >> i) & 1;
        printf("%d", bit);
    }
    printf("\n");
}


int isSecure(unsigned int config) {
    unsigned int required = ADMIN_MODE | ENCRYPTION | FIREWALL;
    return (config & required) == required;
}
