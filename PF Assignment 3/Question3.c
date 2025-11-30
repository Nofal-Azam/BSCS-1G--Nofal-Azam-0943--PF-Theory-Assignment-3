#include <stdio.h>
#include <string.h>

struct EmployeeData {
    int employeeID;
    char Name[50];
    char Designation[50];
    float Salary;
};


void inputEmployees(struct EmployeeData employee[], int n);
void displayEmployees(struct EmployeeData employee[], int n);
void findHighestSalary(struct EmployeeData employee[], int n);
void searchEmployee(struct EmployeeData employee[], int n);

int main() {
    int n, choice;
    printf("Enter number of employees: ");
    scanf("%d", &n);

    struct EmployeeData employee[n];
    do{
    	printf(">>>>>MENU<<<<<\n");
    	printf("1.Enter Employees\n2.Display Employees\n3.Find Highest Salary\n4.Search Employee\n5.Exit\n");
    	printf("What do you want to do( Enter 5 to EXIT ): ");
    	scanf("%d", &choice);
    	switch(choice){
    		case 1: inputEmployees(employee, n); break;
    		case 2: displayEmployees(employee, n); break;
    		case 3: findHighestSalary(employee, n); break;
    		case 4: searchEmployee(employee, n); break;
    		case 5: printf("GOODBYE!!"); break;
    		default: printf("Invalid Input!!! Enter Again: ");
		}
	}while(choice!=5);
    
    return 0;
}

void inputEmployees(struct EmployeeData employee[], int n) {
    for (int i = 0; i < n; i++) {
        printf("\nEnter details for Employee %d:\n", i + 1);
        printf("ID: ");
        scanf("%d", &employee[i].employeeID);
        getchar();

        printf("Name: ");
        fgets(employee[i].Name, 50, stdin);
        employee[i].Name[strcspn(employee[i].Name, "\n")] = '\0';

        printf("Designation: ");
        scanf("%s", employee[i].Designation);

        printf("Salary: ");
        scanf("%f", &employee[i].Salary);
    }
}

void displayEmployees(struct EmployeeData employee[], int n) {
    printf("\nEmployee Records: \n");

    for (int i = 0; i < n; i++) {
        printf("Employee ID: %d\n", employee[i].employeeID);
	    printf("Name: %s\n", employee[i].Name);    
		printf("Designation: %s\n", employee[i].Designation);    
		printf("Salary: %.2f\n", employee[i].Salary);
    }
}

void findHighestSalary(struct EmployeeData employee[], int n) {
    int maxIndex = 0;
    for (int i = 1; i < n; i++) {
        if (employee[i].Salary > employee[maxIndex].Salary) {
            maxIndex = i;
        }
    }

    printf("\n\nEmployee with Highest Salary:\n");
    printf("ID: %d\n", employee[maxIndex].employeeID);
    printf("Name: %s\n", employee[maxIndex].Name);
    printf("Designation: %s\n", employee[maxIndex].Designation);
    printf("Salary: %.2f\n", employee[maxIndex].Salary);
}

void searchEmployee(struct EmployeeData employee[], int n) {
    int choice;
    printf("\n\nSearch Employee by:\n1. ID\n2. Name\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        int searchID;
        printf("Enter ID to search: ");
        scanf("%d", &searchID);

        for (int i = 0; i < n; i++) {
            if (employee[i].employeeID == searchID) {
                printf("\nRecord Found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                       employee[i].employeeID, employee[i].Name, employee[i].Designation, employee[i].Salary);
                return;
            }
        }
    }
    else if (choice == 2) {
        char searchName[50];
        printf("Enter Name to search: ");
        scanf("%s", searchName);

        for (int i = 0; i < n; i++) {
            if (strcmp(employee[i].Name, searchName) == 0) {
                printf("\nRecord Found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                       employee[i].employeeID, employee[i].Name, employee[i].Designation, employee[i].Salary);
                return;
            }
        }
    }
    else {
        printf("Invalid choice!\n");
        return;
    }

    printf("Employee Not Found.\n");
}
