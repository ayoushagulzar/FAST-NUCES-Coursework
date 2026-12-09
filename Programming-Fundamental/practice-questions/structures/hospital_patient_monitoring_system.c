/*
 * Question (Hospital Patient Monitoring System):
 * Define a structure Patient with id, name, age, ward type
 * (General / ICU / Emergency) and oxygen levels for 7 days. Define another
 * structure PatientStatus that holds a Patient, their average oxygen level and
 * a status ("Stable" if average >= 95, otherwise "Critical").
 * Write a menu-driven program with functions to:
 *   1. Input patient data
 *   2. Display critical patients (average oxygen < 92)
 *   3. Count ICU patients
 *   4. Show the patient with the best oxygen improvement (day 7 - day 1)
 *   5. Display the overall status of every patient
 *   6. Show patients whose oxygen dropped for 3 consecutive days
 *   7. Show the ward with the maximum number of patients
 *   8. Show the youngest critical patient
 *   9. Exit
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int id;
    char name[50];
    int age;
    char wardType[20];
    float oxygenLevel[7];
} Patient;

typedef struct {
    Patient original;
    float averageOxygen;
    char status[10]; // Stable / Critical
} PatientStatus;

// Function prototypes
void inputPatients(Patient p[], int n);
void displayCritical(Patient p[], int n);
void countICUPatients(Patient p[], int n);
Patient bestImprovement(Patient p[], int n);
PatientStatus evaluatePatientStatus(Patient p);
void continuousDrop(Patient p[], int n);
void wardWithMaxPatients(Patient p[], int n);
void youngestCritical(Patient p[], int n);

int main() {
    int n;
    printf("Enter number of patients: ");
    scanf("%d", &n);
    getchar();

    if (n <= 0) {
        printf("Number of patients must be positive.\n");
        return 1;
    }

    Patient patients[n];
    int choice = 0;
    int dataEntered = 0;

    while (choice != 9) {
        printf("\n======= Hospital Patient Monitoring Menu =======\n");
        printf("1. Input patient data\n");
        printf("2. Display critical patients\n");
        printf("3. Count ICU patients\n");
        printf("4. Show patient with best oxygen improvement\n");
        printf("5. Display overall patient status\n");
        printf("6. Show patients with oxygen drop for 3 consecutive days\n");
        printf("7. Show ward with maximum patients\n");
        printf("8. Show youngest critical patient\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        // Options 2-8 need patient data first
        if (choice >= 2 && choice <= 8 && !dataEntered) {
            printf("Please input patient data first (option 1).\n");
            continue;
        }

        switch (choice) {
            case 1:
                inputPatients(patients, n);
                dataEntered = 1;
                break;
            case 2:
                displayCritical(patients, n);
                break;
            case 3:
                countICUPatients(patients, n);
                break;
            case 4: {
                Patient top = bestImprovement(patients, n);
                printf("\nPatient with best improvement: %s (ID: %d)\n", top.name, top.id);
                break;
            }
            case 5:
                printf("\nOverall Patient Status:\n");
                for (int i = 0; i < n; i++) {
                    PatientStatus ps = evaluatePatientStatus(patients[i]);
                    printf("ID: %d, Name: %s, Avg Oxygen: %.2f, Status: %s\n",
                           ps.original.id, ps.original.name, ps.averageOxygen, ps.status);
                }
                break;
            case 6:
                continuousDrop(patients, n);
                break;
            case 7:
                wardWithMaxPatients(patients, n);
                break;
            case 8:
                youngestCritical(patients, n);
                break;
            case 9:
                printf("\nExiting program. Stay safe!\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

// Input patient data
void inputPatients(Patient p[], int n) {
    for (int i = 0; i < n; i++) {
        printf("\n========= Patient %d =========\n", i + 1);

        printf("Enter ID: ");
        scanf("%d", &p[i].id);
        getchar();

        printf("Enter Name: ");
        fgets(p[i].name, sizeof(p[i].name), stdin);
        p[i].name[strcspn(p[i].name, "\n")] = 0;

        printf("Enter Age: ");
        scanf("%d", &p[i].age);
        getchar();

        printf("Enter Ward Type (General / ICU / Emergency): ");
        fgets(p[i].wardType, sizeof(p[i].wardType), stdin);
        p[i].wardType[strcspn(p[i].wardType, "\n")] = 0;

        // Convert to uppercase for comparison
        for (int j = 0; p[i].wardType[j]; j++)
            p[i].wardType[j] = toupper(p[i].wardType[j]);

        for (int j = 0; j < 7; j++) {
            printf("Enter oxygen level Day %d: ", j + 1);
            scanf("%f", &p[i].oxygenLevel[j]);
            getchar();
        }
    }
}

// Display critical patients
void displayCritical(Patient p[], int n) {
    int found = 0;
    printf("\n=== Patients with average oxygen < 92 ===\n");
    for (int i = 0; i < n; i++) {
        float avg = 0;
        for (int j = 0; j < 7; j++) avg += p[i].oxygenLevel[j];
        avg /= 7.0;

        if (avg < 92) {
            found = 1;
            printf("\nID: %d, Name: %s, Age: %d, Ward: %s, Avg Oxygen: %.2f\n",
                   p[i].id, p[i].name, p[i].age, p[i].wardType, avg);
        }
    }
    if (!found) printf("No critical patients found.\n");
}

// Count ICU patients
void countICUPatients(Patient p[], int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(p[i].wardType, "ICU") == 0) count++;
    }
    printf("\nNumber of patients in ICU: %d\n", count);
}

// Patient with best improvement
Patient bestImprovement(Patient p[], int n) {
    int bestIndex = 0;
    float maxImprovement = p[0].oxygenLevel[6] - p[0].oxygenLevel[0];

    for (int i = 1; i < n; i++) {
        float improvement = p[i].oxygenLevel[6] - p[i].oxygenLevel[0];
        if (improvement > maxImprovement) {
            maxImprovement = improvement;
            bestIndex = i;
        }
    }
    return p[bestIndex];
}

// Evaluate patient status
PatientStatus evaluatePatientStatus(Patient p) {
    PatientStatus ps;
    ps.original = p;

    float sum = 0;
    for (int i = 0; i < 7; i++) sum += p.oxygenLevel[i];
    ps.averageOxygen = sum / 7.0;

    if (ps.averageOxygen >= 95) strcpy(ps.status, "Stable");
    else strcpy(ps.status, "Critical");

    return ps;
}

// Patients with oxygen drop for 3 consecutive days
void continuousDrop(Patient p[], int n) {
    printf("\nPatients with oxygen decreasing for 3 consecutive days:\n");
    int found = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= 4; j++) {
            if (p[i].oxygenLevel[j] > p[i].oxygenLevel[j + 1] &&
                p[i].oxygenLevel[j + 1] > p[i].oxygenLevel[j + 2]) {
                printf("%s (ID: %d)\n", p[i].name, p[i].id);
                found = 1;
                break;
            }
        }
    }
    if (!found) printf("None\n");
}

// Ward with max patients
void wardWithMaxPatients(Patient p[], int n) {
    int general = 0, icu = 0, emergency = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(p[i].wardType, "GENERAL") == 0) general++;
        else if (strcmp(p[i].wardType, "ICU") == 0) icu++;
        else if (strcmp(p[i].wardType, "EMERGENCY") == 0) emergency++;
    }

    int max = general;
    char ward[20] = "General";
    if (icu > max) { max = icu; strcpy(ward, "ICU"); }
    if (emergency > max) { max = emergency; strcpy(ward, "Emergency"); }

    printf("\nWard with maximum patients: %s (%d patients)\n", ward, max);
}

// Youngest critical patient
void youngestCritical(Patient p[], int n) {
    int found = 0;
    Patient youngest;
    for (int i = 0; i < n; i++) {
        float avg = 0;
        for (int j = 0; j < 7; j++) avg += p[i].oxygenLevel[j];
        avg /= 7.0;

        if (avg < 92) {
            if (!found || p[i].age < youngest.age) {
                youngest = p[i];
                found = 1;
            }
        }
    }
    if (found)
        printf("\nYoungest critical patient: %s (ID: %d, Age: %d)\n",
               youngest.name, youngest.id, youngest.age);
    else
        printf("\nNo critical patients found.\n");
}
