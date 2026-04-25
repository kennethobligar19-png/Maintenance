#ifndef MEDICINE_H
#define MEDICINE_H
#include <time.h>

typedef struct {
    char name[50];
    int dosage;
    int perDay;
    int intervalHours;
    char description[100];
    time_t lastTaken;
} Medicine;

// ===== Menus =====
void medicineSystem(char username[]);
void maintenanceMenu(char filename[]);
void updateMenu(char filename[]);

// ===== FILE / DATA HELPERS =====
int listMedicines(char filename[], Medicine meds[]);
int medicineExists(char filename[], char newName[]);

// ===== CREATE/ADD FILE =====
void addMedicine(char filename[]);

// ===== VIEW / DISPLAY =====
void viewMedicines(char filename[]);
void printTimeInfo(Medicine m);

// ===== UPDATE OPERATIONS =====
void takeMedicine(char filename[]);
void editMedicine(char filename[]);



#endif
