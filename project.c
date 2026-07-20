#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Item {
    char name[50];
    int quantity;
};

void addDonation() {
    FILE *fp = fopen("inventory.txt", "a");
    struct Item item;

    printf("\n--- Add Donation ---\n");
    printf("Enter item name: ");
    scanf("%s", item.name);
    printf("Enter quantity: ");
    scanf("%d", &item.quantity);

    fprintf(fp, "%s %d\n", item.name, item.quantity);
    fclose(fp);

    printf("Donation added successfully!\n");
}

void viewInventory() {
    FILE *fp = fopen("inventory.txt", "r");
    struct Item item;

    printf("\n--- Current Inventory ---\n");

    if (fp == NULL) {
        printf("No data found!\n");
        return;
    }

    while (fscanf(fp, "%s %d", item.name, &item.quantity) != EOF) {
        printf("Item: %-10s Quantity: %d\n", item.name, item.quantity);
    }

    fclose(fp);
}

void distributeFood() {
    FILE *fp = fopen("inventory.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    struct Item item;
    char name[50];
    int qty, found = 0;

    printf("\n--- Distribute Food ---\n");
    printf("Enter item name: ");
    scanf("%s", name);
    printf("Enter quantity: ");
    scanf("%d", &qty);

    while (fscanf(fp, "%s %d", item.name, &item.quantity) != EOF) {
        if (strcmp(item.name, name) == 0) {
            found = 1;
            if (item.quantity >= qty) {
                item.quantity -= qty;
                printf("Food given to beneficiary!\n");
            } else {
                printf("Not enough stock!\n");
            }
        }
        fprintf(temp, "%s %d\n", item.name, item.quantity);
    }

    fclose(fp);
    fclose(temp);

    remove("inventory.txt");
    rename("temp.txt", "inventory.txt");

    if (!found)
        printf("Item not found!\n");
}

void lowStock() {
    FILE *fp = fopen("inventory.txt", "r");
    struct Item item;

    printf("\n--- Low Stock (less than 5) ---\n");

    while (fscanf(fp, "%s %d", item.name, &item.quantity) != EOF) {
        if (item.quantity < 5) {
            printf("%s -> %d\n", item.name, item.quantity);
        }
    }

    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\n=============================\n");
        printf(" FOOD BANK MANAGEMENT SYSTEM\n");
        printf("=============================\n");
        printf("1. Add Donation (Donor)\n");
        printf("2. Distribute Food (Volunteer)\n");
        printf("3. View Inventory\n");
        printf("4. Low Stock Alert\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addDonation(); break;
            case 2: distributeFood(); break;
            case 3: viewInventory(); break;
            case 4: lowStock(); break;
            case 5: exit(0);
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}