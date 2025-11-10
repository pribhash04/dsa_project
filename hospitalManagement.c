#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient {
    int id;
    char name[50];
    struct Patient* next;
};

struct Patient* head = NULL;

// check-in = add patient at end
void checkIn(int id, char name[]) {
    struct Patient* newP = (struct Patient*)malloc(sizeof(struct Patient));
    newP->id = id;
    strcpy(newP->name, name);
    newP->next = NULL;

    if (head == NULL) {
        head = newP;
        return;
    }

    struct Patient* temp = head;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newP;
}

// discharge = remove by id
void discharge(int id) {
    struct Patient* temp = head;
    struct Patient* prev = NULL;

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Patient ID %d not found.\n", id);
        return;
    }

    if (prev == NULL) head = temp->next;
    else prev->next = temp->next;

    free(temp);
    printf("Patient ID %d discharged.\n", id);
}

// display all patients
void display() {
    printf("\nCurrent Patients:\n");
    struct Patient* temp = head;
    if (temp == NULL) {
        printf("(none)\n");
        return;
    }
    while (temp != NULL) {
        printf("ID: %d | Name: %s\n", temp->id, temp->name);
        temp = temp->next;
    }
}

int main() {
    int choice, id;
    char name[50];

    while (1) {
        printf("\n--- Hospital Management ---\n");
        printf("1. Check-in Patient\n");
        printf("2. Discharge Patient\n");
        printf("3. Display Patients\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter patient id: ");
                scanf("%d", &id);
                printf("Enter patient name: ");
                scanf("%s", name);
                checkIn(id, name);
                break;

            case 2:
                printf("Enter patient id to discharge: ");
                scanf("%d", &id);
                discharge(id);
                break;

            case 3:
                display();
                break;

            case 4:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}
