#include <stdio.h>
#include <string.h>

struct employee {
    int id;
    char name[50];
    char designation[50];
    float salary;
};

void displayemployees(struct employee e[], int n) {

    printf("ID      Name            Designation     Salary\n");


    for (int i = 0; i < n; i++) {
        printf("%-7d %-15s %-15s %.2f\n",
               e[i].id, e[i].name, e[i].designation, e[i].salary);
    }
}

void findhighestsalary(struct employee e[], int n) {
    int index = 0;

    for (int i = 1; i < n; i++) {
        if (e[i].salary > e[index].salary) {
            index = i;
        }
    }

    printf("\nEmployee With Highest Salary:\n");
    printf("\n");
    printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
           e[index].id, e[index].name, e[index].designation, e[index].salary);
}

void searchemployee(struct employee e[], int n) {
    int choice;
    printf("\nSearch by:\n1. ID\n2. Name\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        int id;
        printf("Enter ID: ");
        scanf("%d", &id);

        for (int i = 0; i < n; i++) {
            if (e[i].id == id) {
                printf("\nRecord Found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                       e[i].id, e[i].name, e[i].designation, e[i].salary);
                return;
            }
        }
        printf("No employee found with ID %d\n", id);
    }

    else if (choice == 2) {
        char name[50];
        printf("Enter Name: ");
        scanf("%s", name);

        for (int i = 0; i < n; i++) {
            if (strcmp(e[i].name, name) == 0) {
                printf("\nRecord Found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                       e[i].id, e[i].name, e[i].designation, e[i].salary);
                return;
            }
        }
        printf("No employee found with name %s\n", name);
    }

    else {
        printf("Invalid choice!\n");
    }
}

void applybonus(struct employee e[], int n, float threshold) {
    for (int i = 0; i < n; i++) {
        if (e[i].salary < threshold) {
            e[i].salary = e[i].salary + (e[i].salary * 0.10);
        }
    }
}

int main() {
    int n;

    printf("Enter number of employees: ");
    scanf("%d", &n);

    struct employee e[n];

    for (int i = 0; i < n; i++) {
        printf("\nEnter details for employee %d:\n", i + 1);

        printf("ID: ");
        scanf("%d", &e[i].id);

        printf("Name: ");
        scanf("%s", e[i].name);

        printf("Designation: ");
        scanf("%s", e[i].designation);

        printf("Salary: ");
        scanf("%f", &e[i].salary);
    }

    displayemployees(e, n);

    findhighestsalary(e, n);

    searchemployee(e, n);

    printf("\nApplying 10%% bonus to salaries below 50000...\n");
    applybonus(e, n, 50000);

    printf("\nUpdated Employee Records After Bonus:\n");
    displayemployees(e, n);

    return 0;
}

