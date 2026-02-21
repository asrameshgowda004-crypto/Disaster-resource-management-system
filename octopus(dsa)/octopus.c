#include <stdio.h>
#include <string.h>

#define MAX 10

struct City {
    char name[30];
    int population;
    int injured;
    int ambulances;
    int priority;
};

struct City city[MAX];
int n = 0;

/* Load city data using file path */
void loadCityData() {
    FILE *fp;
    char filepath[100];
    int i;

    printf("\nEnter path of city data file: ");
    scanf("%s", filepath);

    fp = fopen(filepath, "r");
    if (fp == NULL) {
        printf("\nError: Unable to open file.\n");
        return;
    }

    fscanf(fp, "%d", &n);
    for (i = 0; i < n; i++) {
        fscanf(fp, "%s %d", city[i].name, &city[i].population);
        city[i].injured = 0;
        city[i].ambulances = 0;
        city[i].priority = 0;
    }

    fclose(fp);
    printf("\nCity data loaded successfully from given path.\n");
}

/* Enter disaster details */
void enterDisasterDetails() {
    char cname[30];
    int inj, i, found = 0;

    printf("\nEnter affected city name: ");
    scanf("%s", cname);

    printf("Enter number of injured people: ");
    scanf("%d", &inj);

    for (i = 0; i < n; i++) {
        if (strcmp(city[i].name, cname) == 0) {
            city[i].injured = inj;
            found = 1;
            break;
        }
    }

    if (found)
        printf("\nDisaster details updated successfully.\n");
    else
        printf("\nCity not found.\n");
}

/* Calculate ambulance and priority */
void calculateResources() {
    int i;

    for (i = 0; i < n; i++) {
        city[i].ambulances = city[i].injured / 5;
        if (city[i].injured % 5 != 0)
            city[i].ambulances++;

        city[i].priority = city[i].injured;
    }

    printf("\nResource calculation completed.\n");
}

/* Display final results */
void displayResults() {
    int i;

    printf("\n--- Disaster Resource Allocation & Priority ---\n");
    printf("City\tPopulation\tInjured\tAmbulances\tPriority\n");

    for (i = 0; i < n; i++) {
        printf("%s\t%d\t\t%d\t%d\t\t%d\n",
               city[i].name,
               city[i].population,
               city[i].injured,
               city[i].ambulances,
               city[i].priority);
    }
}

/* Main function */
int main() {
    int choice;

    do {
        printf("\n===== OCTOPUS : Disaster Resource Management Bot =====\n");
        printf("1. Load City Data (Paste File Path)\n");
        printf("2. Enter Disaster Details\n");
        printf("3. Calculate Resources\n");
        printf("4. Display Priority List\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                loadCityData();
                break;
            case 2:
                enterDisasterDetails();
                break;
            case 3:
                calculateResources();
                break;
            case 4:
                displayResults();
                break;
            case 5:
                printf("\nExiting Octopus System...\n");
                break;
            default:
                printf("\nInvalid choice. Try again.\n");
        }
    } while (choice != 5);

    return 0;
}
