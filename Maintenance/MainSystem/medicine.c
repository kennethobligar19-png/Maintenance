#include <stdio.h>
#include <string.h>
#include <conio.h>
#include "medicine.h"
#include "../Utilities/clear.h"

// ===== MAIN MENU =====
void medicineSystem(char username[]) {
    char filename[60];
    int choice;

    sprintf(filename, "Database/%s.txt", username);

    while (1) {

        printf("\n===== Welcome %s! =====\n", username);
        printf("\n===== MAIN MENU =====\n");
        printf("1. Maintenance\n");
        printf("2. View Maintenance History\n");
        printf("3. Log out\n");
        printf("Choice: ");
        scanf("%d", &choice);

        clearScreen();

        if (choice == 1)
            maintenanceMenu(filename);
        else if (choice == 2)
            viewMedicines(filename);
        else if (choice == 3)
            break;
        else
            printf("Invalid choice.\n");
    }
}

// ================= MAINTENANCE MENU =================
void maintenanceMenu(char filename[]) {
    int choice;

    while (1) {
        printf("\n=== MAINTENANCE MENU ===\n");
        printf("1. Add Maintenance\n");
        printf("2. Update Maintenance\n");
        printf("3. Delete Maintenance\n");
        printf("4. View Maintenance\n");
        printf("5. Back\n");
        printf("Choice: ");
        scanf("%d", &choice);

        clearScreen();

        if (choice == 1)
            addMedicine(filename);
        else if (choice == 2)
            updateMenu(filename);
        else if (choice == 3) {
            Medicine meds[100];
            int count = listMedicines(filename, meds);

            if (count == 0) return;

            int del;
            printf("Select medicine to delete: ");
            scanf("%d", &del);

            FILE *fp = fopen(filename, "r");
            FILE *temp = fopen("temp.txt", "w");

            int i = 0;

            while (fscanf(fp, "%[^|]|%d|%d|%d|%[^|]|%lld\n",
                          meds[i].name, &meds[i].dosage,&meds[i].perDay,&meds[i].intervalHours,
                          meds[i].description,(long long*)&meds[i].lastTaken) != EOF) {

                if (i != del - 1) {
                    fprintf(temp, "%s|%d|%d|%d|%s|%lld\n",
                            meds[i].name, meds[i].dosage,meds[i].perDay, meds[i].intervalHours,
                            meds[i].description,(long long)meds[i].lastTaken);
                }
                i++;
            }

            fclose(fp);
            fclose(temp);

            remove(filename);
            rename("temp.txt", filename);

            printf("Deleted!\n");
        }
        else if (choice == 4) viewMedicines(filename);
        else if (choice == 5) break;
        else printf("Invalid choice.\n");
    }
}

// ================= UPDATE MENU =================
void updateMenu(char filename[]) {
    int choice;

    while (1) {
        printf("\n--- UPDATE MAINTENANCE ---\n");
        printf("1. Take Medicine\n");
        printf("2. Edit Maintenance Details\n");
        printf("3. Back\n");
        printf("Choice: ");
        scanf("%d", &choice);

        clearScreen();

        if (choice == 1)
            takeMedicine(filename);
        else if (choice == 2)
            editMedicine(filename);
        else if (choice == 3)
            break;
        else
            printf("Invalid choice.\n");
    }
}

int medicineExists(char filename[], char newName[]) {
    FILE *fp = fopen(filename, "r");
    Medicine m;

    if (!fp)
        return 0;

    while (fscanf(fp, "%[^|]|%d|%d|%d|%[^|]|%lld\n",
                  m.name, &m.dosage, &m.perDay,
                  &m.intervalHours, m.description,
                  (long long*)&m.lastTaken) != EOF) {

        if (strcmp(m.name, newName) == 0) {
            fclose(fp);
            return 1; // exists
        }
    }

    fclose(fp);
    return 0; // not found
}

int listMedicines(char filename[], Medicine meds[]) {
    FILE *fp = fopen(filename, "r");
    int count = 0;

    if (!fp) {
        printf("No medicines found.\n");
        return 0;
    }

    printf("\n--- Select Medicine ---\n");

    while (fscanf(fp, "%[^|]|%d|%d|%d|%[^|]|%lld\n",
                  meds[count].name,
                  &meds[count].dosage,
                  &meds[count].perDay,
                  &meds[count].intervalHours,
                  meds[count].description,
                  (long long*)&meds[count].lastTaken) != EOF) {

        printf("%d. %s\n", count + 1, meds[count].name);
        count++;
    }

    fclose(fp);
    return count;
}

void addMedicine(char filename[]) {
    FILE *fp = fopen(filename, "a");
    Medicine m;

    getchar();
    printf("\n--- Add Maintenance ---\n");

    printf("Medicine Name: ");
    fgets(m.name, sizeof(m.name), stdin);
    m.name[strcspn(m.name, "\n")] = 0;

    // DUPLICATE CHECK HERE
    if (medicineExists(filename, m.name)) {
        printf("Medicine already exists! Cannot add duplicate.\n");
        fclose(fp);
        return;
    }

    printf("Dosage (mg): ");
    scanf("%d", &m.dosage);

    printf("Times per day: ");
    scanf("%d", &m.perDay);

    printf("Interval (hours): ");
    scanf("%d", &m.intervalHours);

    getchar();
    printf("Description: ");
    fgets(m.description, sizeof(m.description), stdin);
    m.description[strcspn(m.description, "\n")] = 0;

    m.lastTaken = 0;

    fprintf(fp, "%s|%d|%d|%d|%s|%lld\n",
            m.name, m.dosage, m.perDay,
            m.intervalHours, m.description,
            (long long)m.lastTaken);

    fclose(fp);

    printf("Medicine added!\n");
}

void viewMedicines(char filename[]) {
    FILE *fp = fopen(filename, "r");
    Medicine m;
    char ch;

    if (!fp) {
        printf("No records.\n");
        return;
    }

    printf("\n--- Maintenance List ---\n");
    do{
        while (fscanf(fp, "%[^|]|%d|%d|%d|%[^|]|%lld\n", m.name, &m.dosage, &m.perDay,
                      &m.intervalHours, m.description,(long long*)&m.lastTaken) != EOF) {

            printf("\nName: %s\nDosage: %d mg\nTimes/day: %d\nInterval: %d hrs\nDesc: %s\n",
                   m.name, m.dosage, m.perDay,
                   m.intervalHours, m.description);
            printTimeInfo(m);
        }
        printf("\nPress Enter to Return.");
        ch = getch();
    } while(ch != 13);
    fclose(fp);
    clearScreen();
}

void printTimeInfo(Medicine m) {
    if (m.lastTaken == 0) {
        printf("Last Taken: Never\n");
        printf("Next Intake: Anytime\n");
        return;
    }

    char last[50], next[50];

    struct tm *lt = localtime(&m.lastTaken);
    strftime(last, sizeof(last), "%Y-%m-%d %I:%M %p", lt);

    time_t nextTime = m.lastTaken + (m.intervalHours * 3600);
    struct tm *nt = localtime(&nextTime);
    strftime(next, sizeof(next), "%Y-%m-%d %I:%M %p", nt);

    printf("Last Taken: %s\n", last);
    printf("Next Intake: %s\n", next);
}

void takeMedicine(char filename[]) {
    Medicine meds[100];
    int count = listMedicines(filename, meds);

    if (count == 0) return;

    int choice;
    printf("Select medicine number: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > count) {
        printf("Invalid selection.\n");
        return;
    }

    FILE *fp = fopen(filename, "r");
    FILE *temp = fopen("temp.txt", "w");

    int i = 0;
    time_t now = time(NULL);

    while (fscanf(fp, "%[^|]|%d|%d|%d|%[^|]|%lld\n",
                  meds[i].name,
                  &meds[i].dosage,
                  &meds[i].perDay,
                  &meds[i].intervalHours,
                  meds[i].description,
                  (long long*)&meds[i].lastTaken) != EOF) {

        if (i == choice - 1) {

            if (meds[i].lastTaken == 0) {
                clearScreen();
                printf("First intake recorded.\n");
                meds[i].lastTaken = now;
            }
            else {
                double passed = difftime(now, meds[i].lastTaken);
                double required = meds[i].intervalHours * 3600;

                double lower = required - (5 * 60);
                double upper = required + (5 * 60);

                if (passed < lower) {
                    printf("Too early!\n");
                }
                else if (passed > upper) {
                    printf("Too late!\n");
                }
                else {
                    printf("On time! Recorded.\n");
                    meds[i].lastTaken = now;
                }
            }
        }

        fprintf(temp, "%s|%d|%d|%d|%s|%lld\n",
                meds[i].name, meds[i].dosage, meds[i].perDay,
                meds[i].intervalHours, meds[i].description,
                (long long)meds[i].lastTaken);

        i++;
    }

    fclose(fp);
    fclose(temp);

    remove(filename);
    rename("temp.txt", filename);
}

// ================= EDIT =================
void editMedicine(char filename[]) {
    Medicine meds[100];
    int count = listMedicines(filename, meds);

    if (count == 0) return;

    int choice;
    printf("Select medicine to edit: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > count) {
        printf("Invalid selection.\n");
        return;
    }

    FILE *fp = fopen(filename, "r");
    FILE *temp = fopen("temp.txt", "w");

    int i = 0;

    while (fscanf(fp, "%[^|]|%d|%d|%d|%[^|]|%lld\n",
                  meds[i].name,
                  &meds[i].dosage,
                  &meds[i].perDay,
                  &meds[i].intervalHours,
                  meds[i].description,
                  (long long*)&meds[i].lastTaken) != EOF) {

        if (i == choice - 1) {
            printf("\n--- Editing %s ---\n", meds[i].name);

            printf("New dosage: ");
            scanf("%d", &meds[i].dosage);

            printf("New times per day: ");
            scanf("%d", &meds[i].perDay);

            printf("New interval (hours): ");
            scanf("%d", &meds[i].intervalHours);

            getchar();
            printf("New description: ");
            fgets(meds[i].description, sizeof(meds[i].description), stdin);
            meds[i].description[strcspn(meds[i].description, "\n")] = 0;
        }

        fprintf(temp, "%s|%d|%d|%d|%s|%lld\n",
                meds[i].name, meds[i].dosage, meds[i].perDay,
                meds[i].intervalHours, meds[i].description,
                (long long)meds[i].lastTaken);

        i++;
    }

    fclose(fp);
    fclose(temp);

    remove(filename);
    rename("temp.txt", filename);

    printf("Updated!\n");
}
