#include <stdio.h>  
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>  // Required for time functions

// Function to get the current date in "YYYY-MM-DD" format
void getCurrentDate(char* dateBuffer) {
    time_t t = time(NULL); // Get current time
    struct tm tm = *localtime(&t); // Convert to local time structure

    // Format the date as YYYY-MM-DD
    snprintf(dateBuffer, 11, "%d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

// Function to get the current time in "HH:MM:SS" format (24-hour)
void getCurrentTime(char* timeBuffer) {
    time_t t = time(NULL); // Get current time
    struct tm tm = *localtime(&t); // Convert to local time structure

    // Format the time as HH:MM:SS (24-hour format)
    snprintf(timeBuffer, 9, "%02d:%02d:%02d", tm.tm_hour, tm.tm_min, tm.tm_sec);
}

static int orderId = 1;  // Static variable to keep track of Order ID

// Function to get the next order ID and increment it
int getNextOrderId() {
    return orderId++;  // Return current order ID and increment it for the next order
}

// Menu structure
typedef struct Menu {
    char id[5]; // To store IDs as "F1", "D1", etc.
    char name[50];
    float price;
    struct Menu* next;
} Menu;

// Order structure
typedef struct Order {
    char menuId[5]; // To store the menuId as "F1", "D1", etc.
    int quantity;
    struct Order* next;
} Order;

// SalesData structure to track sales information
typedef struct SalesData {
    char id[5]; // Menu ID (e.g., F1, D1)
    int quantitySold;  // Total quantity sold for this item
    float totalSales;  // Total sales amount for this item (quantity * price)
    struct SalesData* next;
} SalesData;

// Function declarations
void formatName(char* name);
int isValidPrice(float price);
void clearInputBuffer();
void displayMainMenu();
void displayMenu(Menu* head);
Menu* createFoodMenu();
Menu* createSnackMenu();
Menu* findMenuById(Menu* head, const char* id);
void takeOrder(Menu *foodMenuHead, Menu *snackMenuHead, Order **orderHead, SalesData *salesHead);
void printReceipt(Order* orderHead, Menu* foodMenuHead, Menu* snackMenuHead, float total, float payment, const char* date, const char* time, int orderId);
int getValidatedInt(int min, int max);
float getValidatedFloat(float min);
int isValidInteger(const char *input);
int isValidFloat(const char *input);
void adminPanel(Menu *foodMenuHead, Menu *snackMenuHead, SalesData *salesHead, Order *orderHead);
void deleteMenuItem(Menu** head, const char* id, SalesData* salesHead, Order* orderHead);
int isValidMenuId(const char* id);
void convertToUpper(char* str);
SalesData* createSalesData(Menu* foodMenuHead, Menu* snackMenuHead);  // Function to create sales data
void updateSalesData(SalesData* salesHead, Order* orderHead, Menu* foodMenuHead, Menu* snackMenuHead);  // Function to update sales data
void generateSalesReport(SalesData* salesHead, Menu* foodMenuHead, Menu* snackMenuHead);
// Function prototype declaration
void sortSalesData(SalesData* head);

// Clear leftover input
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Function to check if the menu item name is valid
int isValidName(const char* name) {
    if (strlen(name) < 2) return 0;  // Invalid if the name is too short

    int spaceFlag = 0;
    for (int i = 0; name[i] != '\0'; i++) {
        if (!isalpha((unsigned char)name[i]) && name[i] != ' ') return 0;  // Invalid if non-alphabetic or symbol
        if (name[i] == ' ') {
            if (spaceFlag) return 0;  // Invalid if consecutive spaces
            spaceFlag = 1;
        } else {
            spaceFlag = 0;
        }
    }
    return 1;  // Valid if it passed all checks
}

// Function to format the menu item name (capitalize first letter of each word)
void formatName(char* name) {
    int length = strlen(name);
    int inWord = 0;

    for (int i = 0; i < length; i++) {
        if (isalpha((unsigned char)name[i])) {  
            if (!inWord) {
                name[i] = toupper(name[i]);  // Capitalize the first letter of the word
                inWord = 1;
            } else {
                name[i] = tolower(name[i]);  // Make other letters lowercase
            }
        } else {
            inWord = 0;  // If not a letter, we're outside a word
        }
    }
}

// Function to validate if the price is valid (greater than 0)
int isValidPrice(float price) {
    return price > 0.0;  // Valid if the price is greater than zero
}

int isValidInteger(const char *input) {
    int i = 0;
    if (input[0] == '\0') return 0;
    if (input[0] == '-' || input[0] == '+') i++;
    for (; input[i] != '\0'; i++) {
        if (!isdigit((unsigned char)input[i])) return 0;
    }
    return 1;
}

int isValidFloat(const char *input) {
    int i = 0, hasDecimal = 0;
    if (input[0] == '\0') return 0;
    if (input[0] == '-' || input[0] == '+') i++;
    for (; input[i] != '\0'; i++) {
        if (input[i] == '.') {
            if (hasDecimal) return 0;
            hasDecimal = 1;
        } else if (!isdigit((unsigned char)input[i])) {
            return 0;
        }
    }
    return 1;
}

int getValidatedInt(int min, int max) {
    char buffer[100];
    int value;
    while (1) {
        if (scanf("%99s", buffer) == 1 && isValidInteger(buffer)) {
            value = atoi(buffer);
            if (value >= min && value <= max) {
                clearInputBuffer();
                return value;
            }
        }
        printf("Invalid input! Please enter a number from %d to %d: ", min, max);
        clearInputBuffer();
    }
}

float getValidatedFloat(float min) {
    char buffer[100];
    float value;
    while (1) {
        if (scanf("%99s", buffer) == 1 && isValidFloat(buffer)) {
            value = atof(buffer);
            if (value >= min) {
                clearInputBuffer();
                return value;
            }
        }
        printf("Invalid amount! Please enter at least RM %.2f: ", min);
        clearInputBuffer();
    }
}

// Check if menu ID is valid (either "F" or "D" followed by a number)
int isValidMenuId(const char* id) {
    if (strlen(id) < 2) return 0;
    char firstChar = toupper(id[0]);  // Convert to uppercase to handle case insensitivity
    if (firstChar != 'F' && firstChar != 'D') return 0;
    for (int i = 1; i < strlen(id); i++) {
        if (!isdigit(id[i])) return 0;
    }
    return 1;
}

// Convert input string to uppercase for case-insensitive comparison
void convertToUpper(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// The remaining functions would go here...

void displayMainMenu() {
    printf("\n--------------------------------------------------\n");
    printf("      WELCOME TO MALAY FOOD ORDERING SYSTEM        \n");
    printf("--------------------------------------------------\n");
    printf("                  MAIN MENU TASK                  \n");
    printf("--------------------------------------------------");
    printf("\n1. Order Customer\n2. Admin\n3. Exit\n ");
    printf("--------------------------------------------------\n");
    printf("Enter task 1-3: ");
}

void displayMenu(Menu* head) {
    printf("==================================================\n");
    printf("                RK BISTRO MENU\n");
    printf("==================================================\n");
    printf("MenuID | Menu Name                  | Price (RM)\n");
    printf("--------------------------------------------------\n");

    Menu* current = head;
    while (current != NULL) {
        printf("%-7s| %-27s| %.2f\n", current->id, current->name, current->price);
        current = current->next;
    }
    printf("--------------------------------------------------\n");
}

Menu* createFoodMenu() {
    // Improved memory management and item creation (if any item fails to allocate, free and handle the error)
    Menu* head = NULL;
    Menu* temp = NULL;
    int ids[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
    char* names[] = {
        "Nasi Lemak Kosong", "Nasi Lemak Telur", "Nasi Lemak Ayam Crispy",
        "Nasi Lemak Chicken Chop", "Chicken Chop", "Rojak Manis", "Rojak Mi",
        "Bakso Mihun", "Bakso Mi", "Bakso Maggi", "Sup Tahu",
        "Rojak Tahu & Tempe", "Rojak Tahu", "Rojak Tempe"
    };
    float prices[] = {3.0, 4.0, 6.0, 10.0, 9.5, 5.0, 5.0, 6.0, 6.0, 6.0, 3.0, 4.0, 4.0, 4.0};

    for (int i = 0; i < 14; i++) {
        Menu* newNode = malloc(sizeof(Menu));
        if (!newNode) {
            printf("Memory allocation failed for new menu item!\n");
            continue;
        }
        sprintf(newNode->id, "F%d", ids[i]);
        strcpy(newNode->name, names[i]);
        newNode->price = prices[i];
        newNode->next = NULL;
        if (!head) head = temp = newNode;
        else { temp->next = newNode; temp = newNode; }
    }
    return head;
}

Menu* createSnackMenu() {
    // Same improvements applied for snack menu as above
    Menu* head = NULL;
    Menu* temp = NULL;
    int ids[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
    char* names[] = {
        "Cendol Biasa", "Cendol Kacang", "Cendol Jagung", "Cendol Special",
        "Cendol Pulut", "Cendol Pulut Special", "Cendol Boba", "Cendol Boba Special",
        "Cendol Double Special", "ABC", "Boba Kecik", "Boba Besar",
        "Roti Kukus", "Jagung Manis"
    };
    float prices[] = {3.0, 3.5, 3.5, 4.0, 4.0, 5.0, 4.0, 5.0, 6.0, 4.0, 4.0, 6.0, 2.5, 3.5};

    for (int i = 0; i < 14; i++) {
        Menu* newNode = malloc(sizeof(Menu));
        if (!newNode) {
            printf("Memory allocation failed for new snack item!\n");
            continue;
        }
        sprintf(newNode->id, "D%d", ids[i]);
        strcpy(newNode->name, names[i]);
        newNode->price = prices[i];
        newNode->next = NULL;
        if (!head) head = temp = newNode;
        else { temp->next = newNode; temp = newNode; }
    }
    return head;
}

// Function to find a menu item by its ID
Menu* findMenuById(Menu* head, const char* id) {
    Menu* current = head;
    while (current != NULL) {
        if (strcmp(current->id, id) == 0) {
            return current;  // Return the menu item if the ID matches
        }
        current = current->next;  // Move to the next item in the list
    }
    return NULL;  // Return NULL if no match was found
}

// Function to take an order
void takeOrder(Menu *foodMenuHead, Menu *snackMenuHead, Order **orderHead, SalesData *salesHead) {
    Order* orderTail = NULL;
    int choice;
    float total = 0.0;
    *orderHead = NULL;

    char date[11];  // To hold the current date string
    char time[9];   // To hold the current time string

    // Get the current date and time
    getCurrentDate(date);  // Get the current date
    getCurrentTime(time);  // Get the current time

    // Get the next order ID
    int currentOrderId = getNextOrderId();

    do {
        int categoryChoice;
        printf("--------------------------------------------------\n");
        printf("                     CATEGORY                    \n");
        printf("--------------------------------------------------\n");
        printf("1. Food\n2. Snack, Cendol & Boba\n");
        printf("--------------------------------------------------\n");
        printf("Enter category 1-2: ");
        categoryChoice = getValidatedInt(1, 2);

        Menu* selectedMenu = (categoryChoice == 1) ? foodMenuHead : snackMenuHead;
        displayMenu(selectedMenu);

        char menuId[5];
        Menu* menuItem = NULL;

        while (1) {
            printf("Enter Menu ID: ");
            scanf("%s", menuId);
            convertToUpper(menuId);

            menuItem = findMenuById(selectedMenu, menuId);
            if (menuItem) break;
            printf("Menu ID not found. Please refer to the menu table.\n");
        }

        int quantity;
        printf("Enter Quantity (min 1, max 50): ");
        quantity = getValidatedInt(1, 50);

        Order* newOrder = malloc(sizeof(Order));
        if (!newOrder) {
            printf("Memory allocation failed!\n");
            return;
        }
        strcpy(newOrder->menuId, menuId);
        newOrder->quantity = quantity;
        newOrder->next = NULL;

        if (*orderHead == NULL) {
            *orderHead = orderTail = newOrder;
        } else {
            orderTail->next = newOrder;
            orderTail = newOrder;
        }

        total += menuItem->price * quantity;
        printf("\nItem added succesfully...\n");
        printf("--------------------------------------------------\n");
        printf("Do you want to?\n");
        printf("1. Add more order\n2. Pay Now\n ");
        printf("--------------------------------------------------\n");
        printf("Enter 1-2: ");
        choice = getValidatedInt(1, 2);

    } while (choice == 1);

    if (*orderHead == NULL) {
        printf("Returning to main menu....\n");
        return;
    }

    printf("--------------------------------------------------\n");
    printf("                  AMOUNT TO PAY                   \n");
    printf("--------------------------------------------------\n");
    printf("Your Order Total: RM %.2f\n", total);
    printf("Enter Amount Pay: RM ");
    float payment = getValidatedFloat(total);

    // Call printReceipt with date, time, and orderId
    printReceipt(*orderHead, foodMenuHead, snackMenuHead, total, payment, date, time, currentOrderId);

    // **Update the sales data here**
    updateSalesData(salesHead, *orderHead, foodMenuHead, snackMenuHead);  // Update sales data after the order

    *orderHead = NULL;
}

// Function to print the receipt
void printReceipt(Order* orderHead, Menu* foodMenuHead, Menu* snackMenuHead, float total, float payment, const char* date, const char* time, int orderId) {
    float balance = payment - total;

    // Printing header with the correct format
    printf("\n--------------------------------------------------------------------------------\n");
    printf("                                 ORDER RECEIPT");
    printf("\n--------------------------------------------------------------------------------\n");
    printf("                                   RK BISTRO\n");
    printf("                                NO4, GERAI RAKYAT\n");
    printf("                       MASJID JELUTONG PARIT RAJA, JOHOR\n");
    printf("--------------------------------------------------------------------------------\n");

    // Date and time aligned correctly
    printf("ORDER ID: %-5d\t\t\t\t\tDATE: %-10s TIME: %-8s\n", orderId, date, time);
    printf("--------------------------------------------------------------------------------\n");
    printf("%-7s | %-29s | %-8s | %-8s | %s\n", "MENU ID", "MENU NAME", "QUANTITY", "PRICE(RM)", "TOTAL PRICE(RM)");
    printf("--------------------------------------------------------------------------------\n");

    Order* current = orderHead;
    while (current != NULL) {
        Menu* item = findMenuById(foodMenuHead, current->menuId);
        if (!item) item = findMenuById(snackMenuHead, current->menuId);
        printf("%-7s | %-30s| %-9d| %-10.2f| %.2f\n", 
               item->id, item->name, current->quantity, item->price, item->price * current->quantity);
        current = current->next;
    }

   printf("--------------------------------------------------------------------------------\n");
    printf("Total: RM %.2f\n", total);
    printf("Amount Paid: RM %.2f\n", payment);
    printf("Balance: RM %.2f\n", balance);
    printf("--------------------------------------------------------------------------------\n");
    printf("                           THANK YOU FOR YOUR ORDER!\n");
    printf("                            COME AGAIN TOMORROW :)\n");
    printf("--------------------------------------------------------------------------------\n");
}

// Function to add a menu item to either food or snack menu
void addMenu(Menu **head, SalesData **salesHead, const char* category) {
    Menu* newMenuItem = malloc(sizeof(Menu));
    if (!newMenuItem) {
        printf("Memory allocation failed!\n");
        return;
    }

    // Get the highest current ID in the menu
    Menu* current = *head;
    int highestId = 0;
    while (current != NULL) {
        int idNum = atoi(&current->id[1]); // Skip the first character (F or D) and convert the number
        if (idNum > highestId) highestId = idNum;
        current = current->next;
    }

    // Determine the new ID
    char newId[5];
    sprintf(newId, "%c%d", (category[0] == 'F') ? 'F' : 'D', highestId + 1); // F or D + next number

    // Get new menu item details from the admin
    char name[50];
    while (1) {
        printf("Enter new menu name (press C to cancel): ");
        scanf(" %[^\n]%*c", name); // Allow spaces in the name

        // If the user enters 'C' or 'c', cancel the operation and return
        if (strcasecmp(name, "C") == 0) {
            printf("Operation canceled. Returning to admin menu...\n");
            return;  // Exit the function, go back to the admin panel
        }

        if (isValidName(name)) {
            formatName(name);  // Format name to have the first letter capitalized
            break; // Valid name
        } else {
            printf("Invalid name! Menu Name only accepts words and spaces.\n");
        }
    }

    float price;
    while (1) {
        printf("Enter Price :RM ");
        price = getValidatedFloat(0.01);
        if (isValidPrice(price)) {
            break; // Valid price
        } 
    }

    // Assign the name and price, and add the item to the menu
    strcpy(newMenuItem->name, name);
    newMenuItem->price = price;

    // Ask for confirmation before adding the item
    char confirm;
    printf("\nAre you sure you want to add '%s' with Price RM %.2f (Y/N): ", name, price);
    scanf(" %c", &confirm);
    if (confirm == 'Y' || confirm == 'y') {
        // Assign the ID and add the new item to the menu
        strcpy(newMenuItem->id, newId);
        newMenuItem->next = NULL;

        // If the menu is empty, make the new item the head; otherwise, append it to the list
        if (*head == NULL) {
            *head = newMenuItem;
        } else {
            Menu* temp = *head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newMenuItem;
        }

        // Create corresponding sales data for the new menu item
        SalesData* newSalesData = malloc(sizeof(SalesData));
        if (!newSalesData) {
            printf("Memory allocation failed for sales data!\n");
            return;
        }
        strcpy(newSalesData->id, newMenuItem->id);
        newSalesData->quantitySold = 0;
        newSalesData->totalSales = 0.0;
        newSalesData->next = NULL;

        // If the sales data list is empty, set the new sales data as the head
        if (*salesHead == NULL) {
            *salesHead = newSalesData;
        } else {
            SalesData* tempSales = *salesHead;
            while (tempSales->next != NULL) {
                tempSales = tempSales->next;
            }
            tempSales->next = newSalesData;
        }

        // Confirmation message after adding the item
          printf("\n--------------------------------------------------\n");
        printf("\nNew menu item added successfully with ID %s!\n", newId);
    } else {
        printf("\n--------------------------------------------------\n");
        printf("Operation canceled. Returning to admin menu...\n");
    }
}

// Function to update a menu item (name or price)
void updateMenu(Menu *foodMenuHead, Menu *snackMenuHead) {
    char id[5];
    int choice;

    // Select menu category
    printf("--------------------------------------------------\n");
    printf("                 UPDATE MENU ITEM                \n");
    printf("--------------------------------------------------\n");
    printf("Select Menu Category:\n1. Food\n2. Snack, Cendol & Boba\n ");
    printf("--------------------------------------------------\n");
    printf("Enter Category 1-2: ");
    choice = getValidatedInt(1, 2);

    // Choose the correct menu based on user input
    Menu* selectedMenu = (choice == 1) ? foodMenuHead : snackMenuHead;

    // Display menu
    displayMenu(selectedMenu);

    // Get the menu ID to update
    while (1) {
        printf("Enter Menu ID to update (Press C to cancel): ");
        scanf("%4s", id);
        convertToUpper(id);  // Convert input to uppercase

        if (strcmp(id, "C") == 0 || strcmp(id, "c") == 0) {
            printf("\n--------------------------------------------------\n");
            printf("\nOperation canceled.\n");
            return;
        }

        if (!isValidMenuId(id)) {
            printf("Invalid Menu ID. Please try again.\n");
            continue;
        }

        Menu* menuItem = findMenuById(selectedMenu, id);
        if (menuItem) {
            // Prompt to select what to update
            printf("--------------------------------------------------\n");
            printf("What would you like to change?\n1. Name\n2. Price\n3. Both\n");
            printf("--------------------------------------------------\n");
            printf("Enter Category 1-3: ");
            int updateChoice = getValidatedInt(1, 3);

            if (updateChoice == 1) {
                // Update Name
                char newName[50];
                while (1) {
                    printf("Enter New Name (press C to cancel): ");
                    scanf(" %[^\n]%*c", newName);  // Allow spaces in name

                    // If the user enters 'C' or 'c', cancel the operation and return
                    if (strcasecmp(newName, "C") == 0) {
                        printf("Operation canceled. Returning to admin menu...\n");
                        return;  // Exit the function, go back to the admin panel
                    }

                    if (isValidName(newName)) {
                        formatName(newName);  // Format name to have the first letter capitalized
                        break; // Valid name
                    } else {
                        printf("Invalid name! Menu Name only accepts words and spaces.\n");
                    }
                }
                
                // Ask for confirmation before updating the name
                char confirm;
                printf("\nAre you sure you want to update the name to '%s' (Y/N): ", newName);
                scanf(" %c", &confirm);
                if (confirm == 'Y' || confirm == 'y') {
                    strcpy(menuItem->name, newName);
                    printf("\n--------------------------------------------------\n");
                    printf("\nName updated successfully!\n");
                } else {
                    printf("\n--------------------------------------------------\n");
                    printf("\nOperation canceled.\n");
                }

            } else if (updateChoice == 2) {
                // Update Price
                float newPrice;
                printf("Enter New Price: RM ");
                newPrice = getValidatedFloat(0.01);
                printf("Are you sure you want to update the price to RM %.2f (Y/N): ", newPrice);
                char confirm;
                scanf(" %c", &confirm);
                if (confirm == 'Y' || confirm == 'y') {
                    menuItem->price = newPrice;
                    printf("\n--------------------------------------------------\n");
                    printf("\nPrice updated successfully!\n");
                } else {
                    printf("\n--------------------------------------------------\n");
                    printf("\nOperation canceled.\n");
                }

            } else if (updateChoice == 3) {
                // Update Both Name and Price
                char newName[50];
                float newPrice;

                while (1) {
                    printf("Enter New Name (press C to cancel): ");
                    scanf(" %[^\n]%*c", newName);  // Allow spaces in name

                    // If the user enters 'C' or 'c', cancel the operation and return
                    if (strcasecmp(newName, "C") == 0) {
                        printf("Operation canceled. Returning to admin menu...\n");
                        return;  // Exit the function, go back to the admin panel
                    }

                    if (isValidName(newName)) {
                        formatName(newName);  // Format name to have the first letter capitalized
                        break; // Valid name
                    } else {
                        printf("Invalid name! Menu Name only accepts words and spaces.\n");
                    }
                }
                
                // Ask for confirmation before updating both name and price
                char confirm;
                printf("Are you sure you want to update the name to '%s' (Y/N): ", newName);
                scanf(" %c", &confirm);
                if (confirm == 'Y' || confirm == 'y') {
                    strcpy(menuItem->name, newName);

                    printf("Enter New Price: RM ");
                    newPrice = getValidatedFloat(0.01);
                    printf("Are you sure you want to update the price to RM %.2f (Y/N): ", newPrice);
                    scanf(" %c", &confirm);
                    if (confirm == 'Y' || confirm == 'y') {
                        menuItem->price = newPrice;
                        printf("\n--------------------------------------------------\n");
                        printf("\nName and Price updated successfully!\n");
                    } else {
                        printf("\n--------------------------------------------------\n");
                        printf("\nOperation canceled.\n");
                    }
                } 
            }
            return;
        } else {
            printf("Menu item with ID %s not found.\n", id);
            continue;
        }
    }
}

void deleteMenuItem(Menu** head, const char* id, SalesData* salesHead, Order* orderHead) {
    Menu* current = *head;
    Menu* prev = NULL;
    
    // Find the item to delete
    while (current != NULL) {
        if (strcmp(current->id, id) == 0) {
            // Remove from list
            if (prev == NULL) {
                *head = current->next;  // Deleting the first item
            } else {
                prev->next = current->next;
            }
            
            // Shift the IDs of the subsequent menu items
            Menu* temp = current->next;
            while (temp != NULL) {
                // Decrease the number in the ID (e.g., F3 -> F2)
                int idNum = atoi(&temp->id[1]);  // Extract the number from "F3", "D4", etc.
                sprintf(temp->id, "%c%d", temp->id[0], idNum - 1);  // Update ID
                temp = temp->next;
            }
            
            free(current);  // Free memory of the deleted item
            return;
        }
        prev = current;
        current = current->next;
    }
}



// Function to delete a menu item by its ID (with a clearer name)
void deleteItemName(Menu **foodMenuHead, Menu **snackMenuHead, SalesData *salesHead, Order *orderHead) {
    char idToDelete[5];
    int menuChoice;
    
    // Ask admin to select the menu category (Food or Snack)
    printf("\n--------------------------------------------------\n");
    printf("                 DELETE MENU ITEM                  \n");
    printf("--------------------------------------------------\n");
    printf("Select Menu Category:\n1. Food\n2. Snack, Cendol & Boba\n");
    printf("--------------------------------------------------\n");
    printf("Enter Category 1-2: ");
    menuChoice = getValidatedInt(1, 2);
    printf("--------------------------------------------------\n");

    // Choose the menu based on category
    Menu** selectedMenu = (menuChoice == 1) ? foodMenuHead : snackMenuHead;
    
    // Display the selected menu
    displayMenu(*selectedMenu);

    // Loop to continuously ask for Menu ID to delete
    while (1) {
        printf("Enter Menu ID to delete (Press C to cancel): ");
        scanf("%4s", idToDelete);
        convertToUpper(idToDelete);  // Convert to uppercase to handle case insensitivity

        // Handle cancellation of the deletion
        if (strcmp(idToDelete, "C") == 0 || strcmp(idToDelete, "c") == 0) {
            printf("Deletion cancelled.\n");
            break;
        }

        // Validate Menu ID format
        if (!isValidMenuId(idToDelete)) {
            printf("Menu ID not found. Please refer to the menu table.\n");
            continue;
        }

        // Find the menu item to delete using the entered Menu ID
        Menu* itemToDelete = findMenuById(*selectedMenu, idToDelete);

        // If item is found, prompt for confirmation
        if (itemToDelete) {
            char confirm;
            printf("\nAre you sure you want to delete the item '%s' (Y/N): ", itemToDelete->name);
            scanf(" %c", &confirm);
            if (confirm == 'Y' || confirm == 'y') {
                // Perform the deletion
                deleteMenuItem(selectedMenu, idToDelete, salesHead, orderHead);
                  printf("\n--------------------------------------------------\n");
                printf("\nItem deleted successfully.\n");

                // Display the updated menu after deletion
                displayMenu(*selectedMenu);
            }
            break;
        }
    }
}

// Function for the admin panel with options to add, update, and delete menu items
void adminPanel(Menu *foodMenuHead, Menu *snackMenuHead, SalesData *salesHead, Order *orderHead) {
    int choice;
    do {
        printf("\n--------------------------------------------------\n");
        printf("                   ADMIN MENU                    \n");
        printf("--------------------------------------------------\n");
        printf("1. Add Menu Item\n2. Update Menu Item\n3. Delete Menu Item\n4. Back to Main Menu\n");
        printf("--------------------------------------------------\n");
        printf("Enter choice 1-4: ");
        choice = getValidatedInt(1, 4);

        if (choice == 1) {
            // Add Menu Item
            int menuChoice;
            printf("\n--------------------------------------------------\n");
            printf("                  ADD MENU ITEM                    \n");
            printf("--------------------------------------------------\n");
            printf("Select Menu Category:\n1. Food\n2. Snack, Cendol & Boba\n");
            printf("--------------------------------------------------\n");
            printf("Enter Category 1-2: ");
            menuChoice = getValidatedInt(1, 2);
            printf("--------------------------------------------------\n");

            if (menuChoice == 1) {
                addMenu(&foodMenuHead, &salesHead, "Food");
            } else if (menuChoice == 2) {
                addMenu(&snackMenuHead, &salesHead, "Snack");
            }

        } else if (choice == 2) {
            // Update Menu Item
            updateMenu(foodMenuHead, snackMenuHead);

        } else if (choice == 3) {
            // Delete Menu Item (call the deleteItemName function)
            deleteItemName(&foodMenuHead, &snackMenuHead, salesHead, orderHead);
        }
    } while (choice != 4);  // Option to exit the admin panel
}

// Function to create sales data for all menu items (food and snacks)
SalesData* createSalesData(Menu* foodMenuHead, Menu* snackMenuHead) {
    SalesData* head = NULL;
    SalesData* temp = NULL;

    // Add sales data for food items
    Menu* currentMenu = foodMenuHead;
    while (currentMenu != NULL) {
        SalesData* newNode = malloc(sizeof(SalesData));
        if (!newNode) {
            printf("Memory allocation failed for new sales data!\n");
            continue;
        }

        strcpy(newNode->id, currentMenu->id);
        newNode->quantitySold = 0;  // Initialize with zero sales
        newNode->totalSales = 0.0;  // Initialize with zero total sales
        newNode->next = NULL;

        if (head == NULL) {
            head = temp = newNode;
        } else {
            temp->next = newNode;
            temp = newNode;
        }

        currentMenu = currentMenu->next;
    }

    // Add sales data for snack items
    currentMenu = snackMenuHead;
    while (currentMenu != NULL) {
        SalesData* newNode = malloc(sizeof(SalesData));
        if (!newNode) {
            printf("Memory allocation failed for new sales data!\n");
            continue;
        }

        strcpy(newNode->id, currentMenu->id);
        newNode->quantitySold = 0;
        newNode->totalSales = 0.0;
        newNode->next = NULL;

        if (head == NULL) {
            head = temp = newNode;
        } else {
            temp->next = newNode;
            temp = newNode;
        }

        currentMenu = currentMenu->next;
    }

    return head;
}

// Function to update sales data based on the orders placed
void updateSalesData(SalesData* salesHead, Order* orderHead, Menu* foodMenuHead, Menu* snackMenuHead) {
    Order* currentOrder = orderHead;
    while (currentOrder != NULL) {
        // Find the menu item corresponding to the order's menu ID
        Menu* menuItem = findMenuById(foodMenuHead, currentOrder->menuId);
        if (!menuItem) {
            menuItem = findMenuById(snackMenuHead, currentOrder->menuId);
        }

        // Find the sales data corresponding to the menu item
        SalesData* salesItem = salesHead;
        while (salesItem != NULL) {
            if (strcmp(salesItem->id, menuItem->id) == 0) {
                // Update sales data based on the order
                salesItem->quantitySold += currentOrder->quantity;  // Add the quantity sold
                salesItem->totalSales += menuItem->price * currentOrder->quantity;  // Add the total sales amount
                break;
            }
            salesItem = salesItem->next;
        }

        currentOrder = currentOrder->next;  // Move to the next order
    }
}

// Function to sort the SalesData based on quantitySold in descending order
void sortSalesData(SalesData* head) {
    SalesData *current, *maxNode, *temp;
    int tempQuantitySold;
    float tempTotalSales;
    char tempId[5];

    // Traverse through the entire sales data list
    for (current = head; current != NULL; current = current->next) {
        maxNode = current;
        // Compare with the rest of the list
        for (temp = current->next; temp != NULL; temp = temp->next) {
            if (temp->quantitySold > maxNode->quantitySold) {  // Check for larger quantitySold
                maxNode = temp;  // Found a node with higher quantitySold
            }
        }

        // Swap the data between current node and maxNode
        if (maxNode != current) {
            // Swap the IDs
            strcpy(tempId, current->id);
            strcpy(current->id, maxNode->id);
            strcpy(maxNode->id, tempId);

            // Swap the quantitySold
            tempQuantitySold = current->quantitySold;
            current->quantitySold = maxNode->quantitySold;
            maxNode->quantitySold = tempQuantitySold;

            // Swap the totalSales
            tempTotalSales = current->totalSales;
            current->totalSales = maxNode->totalSales;
            maxNode->totalSales = tempTotalSales;
        }
    }
}

// Function to generate the sales report with rankings after sorting
void generateSalesReport(SalesData* salesHead, Menu* foodMenuHead, Menu* snackMenuHead) {
    printf("--------------------------------------------------------------------------------------------------------\n");
    printf("                                          SALES REPORT TODAY               \n"); 
    printf("--------------------------------------------------------------------------------------------------------\n");

    // Sort the SalesData before generating the report
    sortSalesData(salesHead);

    // Display the FOOD category sales report with ranking
    printf("                                                 FOOD                     \n"); 
    printf("--------------------------------------------------------------------------------------------------------\n");
    // Title for the Food Sales Report with ID included
    printf("%-8s | %-7s | %-30s | %-15s | %-15s\n", "Rank", "ID", "Menu Name", "Quantity Sold", "Total Sales (RM)");
    printf("--------------------------------------------------------------------------------------------------------\n");

    SalesData* salesItem = salesHead;
    int rank = 1;  // Initialize ranking for Food menu
    float totalFoodSales = 0.0;  // Initialize total sales for food category

    while (salesItem != NULL) {
        Menu* item = findMenuById(foodMenuHead, salesItem->id);
        if (item) {
            // Display the rank, menu ID, name, quantity sold, and total sales
            printf("%-8d | %-7s | %-30s | %-15d | %-15.2f\n", rank, item->id, item->name, salesItem->quantitySold, salesItem->totalSales);
            totalFoodSales += salesItem->totalSales;  // Add to total sales for food
            rank++;  // Increment the rank after each item
        }
        salesItem = salesItem->next;
    }

    // Display total sales for Food
    printf("--------------------------------------------------------------------------------------------------------\n");
    printf("TOTAL SALES FOOD :RM %.2f\n", totalFoodSales);
    printf("--------------------------------------------------------------------------------------------------------\n");

    // Display the SNACK, CENDOL & BOBA category sales report with ranking
    printf("                                         SNACK, CENDOL & BOBA    \n"); 
    printf("--------------------------------------------------------------------------------------------------------\n");
    // Title for the Snack Sales Report with ID included
    printf("%-8s | %-7s | %-30s | %-15s | %-15s\n", "Rank", "ID", "Menu Name", "Quantity Sold", "Total Sales (RM)");
    printf("--------------------------------------------------------------------------------------------------------\n");

    salesItem = salesHead;  // Reset salesItem for Snack category
    rank = 1;  // Reset ranking for Snack menu
    float totalSnackSales = 0.0;  // Initialize total sales for snack category

    while (salesItem != NULL) {
        Menu* item = findMenuById(snackMenuHead, salesItem->id);
        if (item) {
            // Display the rank, menu ID, name, quantity sold, and total sales
            printf("%-8d | %-7s | %-30s | %-15d | %-15.2f\n", rank, item->id, item->name, salesItem->quantitySold, salesItem->totalSales);
            totalSnackSales += salesItem->totalSales;  // Add to total sales for snacks
            rank++;  // Increment the rank after each item
        }
        salesItem = salesItem->next;
    }

    // Display total sales for Snacks, Cendol & Boba
    printf("--------------------------------------------------------------------------------------------------------\n");
    printf("TOTAL SALES SNACKS, CENDOL & BOBA :RM %.2f\n", totalSnackSales);
    printf("\n--------------------------------------------------------------------------------------------------------\n");

    // Display the Top 5 Menu Items from both categories (Food and Snack, Cendol & Boba)
    printf("=========================================================================================================\n");
    printf("                                     TOP 5 MENU AT RK BISTRO \n");
    printf("=========================================================================================================\n");
    // Title for the Top 5 Menu report with ID included
    printf("%-8s | %-7s | %-30s | %-15s | %-15s\n", "Rank", "ID", "Menu Name", "Quantity Sold", "Total Sales (RM)");
    printf("--------------------------------------------------------------------------------------------------------\n");

    salesItem = salesHead;  // Reset salesItem to the beginning of the sorted list
    rank = 1;  // Reset ranking
    int topCount = 0;

    // Loop through the sorted sales data and display top 5 items
    while (salesItem != NULL && topCount < 5) {
        Menu* item = findMenuById(foodMenuHead, salesItem->id);
        if (!item) {
            item = findMenuById(snackMenuHead, salesItem->id);
        }
        
        if (item) {
            // Display the rank, menu ID, name, quantity sold, and total sales
            printf("%-8d | %-7s | %-30s | %-15d | %-15.2f\n", rank, item->id, item->name, salesItem->quantitySold, salesItem->totalSales);
            rank++;
            topCount++;
        }
        salesItem = salesItem->next;
    }

    printf("=========================================================================================================\n");

    // Display Total Sales for today (combined for both Food and Snack, Cendol & Boba)
    float totalSalesToday = totalFoodSales + totalSnackSales;
    printf("SALES OF THE DAY: RM %.2f\n", totalSalesToday);
    printf("=========================================================================================================\n");
}

int main() {
    Menu *foodMenuHead = createFoodMenu();
    Menu *snackMenuHead = createSnackMenu();
    SalesData *salesHead = createSalesData(foodMenuHead, snackMenuHead);
    Order *orderHead = NULL;

    int task;
    do {
        displayMainMenu();
        task = getValidatedInt(1, 3);

        if (task == 1) {
            takeOrder(foodMenuHead, snackMenuHead, &orderHead, salesHead);
        } else if (task == 2) {
            adminPanel(foodMenuHead, snackMenuHead, salesHead, orderHead);
        }
    } while (task != 3);  // Exit the program

    // Show the final sales report upon exit
    generateSalesReport(salesHead, foodMenuHead, snackMenuHead);

    return 0;
}
