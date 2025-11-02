#include <stdio.h>

#define ROWS 3
#define COLS 3

// Bit positions //
#define POWER_ON       1 << 0   // Bit 0 //
#define OVERLOAD       1 << 1   // Bit 1 //
#define MAINTENANCE    1 << 2   // Bit 2 //

// Function declarations //
void updateSector(int grid[ROWS][COLS]);
void querySector(int grid[ROWS][COLS]);
void runDiagnostic(int grid[ROWS][COLS]);

int main() {
    int grid[ROWS][COLS] = {0};  // All sectors initially OFF and Normal
    int choice;

    do {
        printf("\n===== IESCO Power Grid Monitoring System =====\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                updateSector(grid);
                break;
            case 2:
                querySector(grid);
                break;
            case 3:
                runDiagnostic(grid);
                break;
            case 4:
                printf("Exiting system... Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 4);

    return 0;
}

// Function to update a specific sector's flag //
void updateSector(int grid[ROWS][COLS]) {
    int row, col, flagChoice, action;
    printf("\nEnter sector coordinates (row col): ");
    scanf("%d %d", &row, &col);

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        printf("Invalid coordinates.\n");
        return;
    }

    printf("\nSelect flag to update:\n");
    printf("1. Power Status (ON/OFF)\n");
    printf("2. Overload Warning\n");
    printf("3. Maintenance Required\n");
    printf("Enter your choice: ");
    scanf("%d", &flagChoice);

    printf("Enter 1 to SET or 0 to CLEAR the flag: ");
    scanf("%d", &action);

    int mask;
    switch (flagChoice) {
        case 1: mask = POWER_ON; break;
        case 2: mask = OVERLOAD; break;
        case 3: mask = MAINTENANCE; break;
        default: 
            printf("Invalid flag choice.\n");
            return;
    }

    if (action == 1)
        grid[row][col] |= mask;   // SET bit //
    else
        grid[row][col] &= ~mask;  // CLEAR bit //

    printf("Sector (%d, %d) updated successfully.\n", row, col);
}

// Function to query a sector's current status //
void querySector(int grid[ROWS][COLS]) {
    int row, col;
    printf("\nEnter sector coordinates (row col): ");
    scanf("%d %d", &row, &col);

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        printf("Invalid coordinates.\n");
        return;
    }

    int status = grid[row][col];

    printf("\n--- Sector (%d, %d) Status ---\n", row, col);
    printf("Power: %s\n", (status & POWER_ON) ? "ON" : "OFF");
    printf("Overload: %s\n", (status & OVERLOAD) ? "YES" : "NO");
    printf("Maintenance Required: %s\n", (status & MAINTENANCE) ? "YES" : "NO");
}

// Function to scan the entire grid and show system statistics //
void runDiagnostic(int grid[ROWS][COLS]) {
    int overloadCount = 0, maintenanceCount = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] & OVERLOAD)
                overloadCount++;
            if (grid[i][j] & MAINTENANCE)
                maintenanceCount++;
        }
    }

    printf("\n===== System Diagnostic Report =====\n");
    printf("Total Overloaded Sectors: %d\n", overloadCount);
    printf("Total Maintenance Required: %d\n", maintenanceCount);
    printf("===================================\n");
}
