#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A constant for the maximum number of employees
#define MAX_EMPLOYEES 100

// Define the Employee structure
typedef struct {
    int id;
    char name[50];
    float salary;
} Employee;

// Global array to store employee records
Employee employees[MAX_EMPLOYEES];
int employee_count = 0; // Tracks the number of employees currently in the system

// Function prototypes
void add_employee();
void view_employees();
void delete_employee();
void search_employee();

// Main function - the entry point of the program
int main() {
    int choice;

    // Main program loop
    while (1) {
        // Display the menu
        printf("\n--- Employee Management System ---\n");
        printf("1. Add Employee\n");
        printf("2. View All Employees\n");
        printf("3. Delete Employee\n");
        printf("4. Search Employee by ID\n");
        printf("5. Exit\n");
        printf("----------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Consume the newline character left in the buffer by scanf()
        // This is a common practice to prevent issues with subsequent scanf() or fgets() calls
        fflush(stdin);

        // Process the user's choice
        switch (choice) {
            case 1:
                add_employee();
                break;
            case 2:
                view_employees();
                break;
            case 3:
                delete_employee();
                break;
            case 4:
                search_employee();
                break;
            case 5:
                printf("Exiting program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

// Function to add a new employee
void add_employee() {
    // Check if the employee array is full
    if (employee_count >= MAX_EMPLOYEES) {
        printf("Error: Maximum employee limit reached.\n");
        return;
    }

    // Prompt for and read employee details
    printf("\n--- Add New Employee ---\n");
    printf("Enter Employee ID: ");
    scanf("%d", &employees[employee_count].id);
    fflush(stdin);

    printf("Enter Employee Name: ");
    fgets(employees[employee_count].name, sizeof(employees[employee_count].name), stdin);
    // Remove the newline character added by fgets()
    employees[employee_count].name[strcspn(employees[employee_count].name, "\n")] = 0;

    printf("Enter Employee Salary: ");
    scanf("%f", &employees[employee_count].salary);
    fflush(stdin);

    // Increment the employee count
    employee_count++;
    printf("Employee added successfully!\n");
}

// Function to view all employee records
void view_employees() {
    // Check if there are any employees to display
    if (employee_count == 0) {
        printf("\nNo employees to display.\n");
        return;
    }

    // Print a header for the employee list
    printf("\n--- Employee List ---\n");
    printf("%-5s %-20s %-10s\n", "ID", "Name", "Salary");
    printf("--------------------------------------\n");

    // Loop through the array and print each employee's details
    for (int i = 0; i < employee_count; i++) {
        printf("%-5d %-20s $%.2f\n", employees[i].id, employees[i].name, employees[i].salary);
    }
    printf("--------------------------------------\n");
}

// Function to delete an employee record by ID
void delete_employee() {
    int id_to_delete;
    int found = 0; // Flag to check if the employee was found
    
    // Check if there are any employees to delete
    if (employee_count == 0) {
        printf("\nNo employees to delete.\n");
        return;
    }

    printf("\n--- Delete Employee ---\n");
    printf("Enter Employee ID to delete: ");
    scanf("%d", &id_to_delete);
    fflush(stdin);

    // Find the employee with the matching ID
    for (int i = 0; i < employee_count; i++) {
        if (employees[i].id == id_to_delete) {
            found = 1;
            // Shift all subsequent employees back by one position
            for (int j = i; j < employee_count - 1; j++) {
                employees[j] = employees[j+1];
            }
            employee_count--; // Decrement the employee count
            printf("Employee with ID %d deleted successfully.\n", id_to_delete);
            break;
        }
    }

    // If the loop completes and the employee was not found
    if (!found) {
        printf("Error: Employee with ID %d not found.\n", id_to_delete);
    }
}

// Function to search for an employee by ID
void search_employee() {
    int id_to_search;
    int found = 0;

    // Check if there are any employees to search
    if (employee_count == 0) {
        printf("\nNo employees to search.\n");
        return;
    }

    printf("\n--- Search Employee ---\n");
    printf("Enter Employee ID to search: ");
    scanf("%d", &id_to_search);
    fflush(stdin);

    // Loop through all employees to find a match
    for (int i = 0; i < employee_count; i++) {
        if (employees[i].id == id_to_search) {
            found = 1;
            printf("\nEmployee Found:\n");
            printf("ID: %d\n", employees[i].id);
            printf("Name: %s\n", employees[i].name);
            printf("Salary: $%.2f\n", employees[i].salary);
            break; // Exit the loop once the employee is found
        }
    }

    // If the employee was not found
    if (!found) {
        printf("Error: Employee with ID %d not found.\n", id_to_search);
    }
}
