/* System header files */
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

/*Constants for file reading */
#define MAX_FILE_NAME 100+1
#define MAX_LINE 514
#define MAX_NAME_LENGTH 25+1
#define MAX_INVENTORY_SIZE 60   /* Max number of IT equipment items in inventory */
#define MAX_EQUIP_TYPES 6       /* Max number of different equipment types in an order */


/* Enum to represent different types of IT equipment */
typedef enum {
    DESKTOP = 1,
    LAPTOP,
    PRINTER,
    MONITOR,
    KEYBOARD,
    MOUSE
} tEquipmentType;


/* Structure to represent an order item */
typedef struct {
    tEquipmentType equipmentType;  /* Type of equipment requested */
    int amount;                    /* Quantity requested */
} tOrderItem;

/* Structure to represent a model IT equipment */
typedef struct {
	char brand[MAX_NAME_LENGTH];    /* Brand of the model */
	char name[MAX_NAME_LENGTH];     /* Name of the model */
    tEquipmentType equipmentType;   /* Type of equipment */
} tEquipmentModel;


/* Structure to represent a IT equipment */
typedef struct {
	int id;                 /* Unique identifier for IT equipment */
	bool isAssigned;        /* true if the equipment is assigned, false if available */
    tEquipmentModel model;  /* Model of equipment */
} tEquipment;


/* Functions protoequipmentTypes declaration for auxiliary functions */
/* Function to load inventory data from file */
void loadInventoryDataFromFile(const char* filename, tEquipment inventory[], int* numEquipments, bool* isRead);
/* Function that displays which inventory items can be used to fulfill the order*/
void showOrderItems(tEquipment inventory[], int numEquipments, tOrderItem order[], int orderSize);

/* Functions prototypes declaration for exercises */
/* Exercise 1 */
int countAvailableEquipment(tEquipment inventory[], int numEquipments, tEquipmentType equipmentType);

/* Exercise 2 */
bool canFulfillOrder(tEquipment inventory[], int numEquipments, tOrderItem order[], int numOrderItems);

/* main */
int main(int argc, char **argv)
{
    tEquipment inventory[MAX_INVENTORY_SIZE];
	char filename[MAX_FILE_NAME];
	tOrderItem order[MAX_EQUIP_TYPES ];
	tOrderItem orderItemTmp;
	int numEquipments = 0;
	int numOrderItems = 0; 
	int i = 0;
	bool isRead;
	bool canBeFulfilled;
	
	/* load data from file */ 
    printf("LOAD DATA FROM FILE. ENTER FILE NAME:\n");
    scanf("%s", filename);	
    loadInventoryDataFromFile(filename, inventory, &numEquipments, &isRead);

	if (isRead) { /* Data successfully loaded */

		/* Data Input */
		printf("DATA INPUT\n");
		do {
			printf("NUMBER OF DIFFERENT EQUIPMENTS IN THE ORDER (1-6):\n");
			scanf("%d", &numOrderItems);

			/* If the input is not valid, show an error message and prompt again */
			if (numOrderItems < 1 || numOrderItems > MAX_EQUIP_TYPES ) {
				printf("INVALID DATA, TRY AGAIN!\n");
			}
			
		} while (numOrderItems < 1 || numOrderItems > MAX_EQUIP_TYPES );
		
		/* Exercise 3 */
		/* Read each order line */
		/* It is not necessary to verify the validity of the input data, it is assumed that the user enters them correctly */
		/* Iterate through each order item based on the number of different equipment types*/
		for (i = 0; i < numOrderItems; i++) {
			/* Print current Item equipmentType */
			printf("EQUIPMENT %d\n", i + 1);
			/* Ask for the equipment type (read as a number, it is an enum) */
			printf("EQUIPMENT TYPE (1=DESKTOP, 2=LAPTOP, 3=PRINTER, 4=MONITOR, 5=KEYBOARD, 6=MOUSE):\n");
			scanf("%u", &orderItemTmp.equipmentType);
			/* Ask for the amount of units */
			printf("AMOUNT:\n");
			scanf("%d", &orderItemTmp.amount);
			/* Store the item in the order (C vectors start at 0) */
			order[i] = orderItemTmp;
		}
		
		/* Data Processing */
		/* Exercise 4 */
		/* Check if the entire order can be fulfilled based on available inventory */
		canBeFulfilled = canFulfillOrder(inventory, numEquipments, order, numOrderItems);
		
		/* Data Output */
		printf("DATA OUTPUT\n");
		if (canBeFulfilled) {
			/* The whole order can be supplied */
			printf("THE ORDER CAN BE FULFILLED\n");
			/* List valid inventory items for the order */
			showOrderItems(inventory, numEquipments, order, numOrderItems);
		} else {
			/* Not enough available equipment */
			printf("THE ORDER CANNOT BE FULFILLED\n");
		}
	}
	else {
		/* No data recovered */
		printf("UNABLE TO LOAD INVENTORY\n");	
	}
	
	return 0;
}


/* Function to load inventory data from file */
void loadInventoryDataFromFile(const char* filename, tEquipment inventory[], int* numEquipments, bool* isRead) {
	FILE* fin = NULL;
    char line[MAX_LINE];
    tEquipment newItem;
	tEquipmentModel modelTmp;
	
	int intToBool;
	
    /* Open the input file */
    if ((fin = fopen(filename, "r")) != NULL) {
		
		 /* Read all the inventory */
        *numEquipments = 0;
		
        /* Read all the resorts */  
        while (!feof(fin) && *numEquipments < MAX_INVENTORY_SIZE) {
            /* Remove any content from the line */
            line[0] = '\0';

            /* Read one line (maximum MAX_LINE chars) and store it in "line" variable */
            fgets(line, MAX_LINE - 1, fin);

            /* Ensure that the string is ended by 0 */
            line[MAX_LINE - 1] = '\0';

            if (strlen(line) > 0) {
                /* Read the equipment data: ID, is assigned, brand, model name and equipmentType of equipment. */
                sscanf(line, "%d %d %u %s %s", &newItem.id, &intToBool, &modelTmp.equipmentType, modelTmp.brand, modelTmp.name);
				newItem.isAssigned = (bool)intToBool;
				/* Assign the model data to the equipment item */
				newItem.model = modelTmp;
				/* Add item to inventory vector */
                inventory[*numEquipments] = newItem;
                /* Increment the counter */
                *numEquipments = *numEquipments + 1;	
            }
        }
        /* Close the file */
        fclose(fin);
        *isRead = true;
    } 
	else {
        *isRead = false;
    }
}

/* Function that displays which inventory items can be used to fulfill the order*/
void showOrderItems(tEquipment inventory[], int numEquipments, tOrderItem order[], int orderSize) {
    int i, j;
    int assigned;
 
	printf ("\n");
	/* Iterate through each item in the order */
    for (i = 0; i < orderSize; i++) {
        assigned = 0;
        j = 0;

		/* Search the inventory for matching available equipment */
        while (j < numEquipments && assigned < order[i].amount) {
			/* Check if the equipment is not assigned and matches the requested equipmentType */
            if (!inventory[j].isAssigned && inventory[j].model.equipmentType == order[i].equipmentType) {
				/* Print the matching equipment's details */
                printf("ID: %d - EQUIPMENT TYPE: %u - BRAND: %s - MODEL: %s\n",
                       inventory[j].id,
					   inventory[j].model.equipmentType,
                       inventory[j].model.brand,
                       inventory[j].model.name);
                       
                /* Mark the equipment as assigned to avoid repeating it */
                inventory[j].isAssigned = true;
                
				/* One more item found for this order entry */
                assigned++;
            }
			/*  Move to the next item in the inventory */
            j++;
        }
    }
}

/* Exercise 1 */
/* Count the available (not assigned) units of one equipment type */
int countAvailableEquipment(tEquipment inventory[], int numEquipments, tEquipmentType equipmentType) {
	int i = 0;
	int count = 0;

	/* Go through every equipment in the inventory */
	for (i = 0; i < numEquipments; i++) {
		/* Same type AND not assigned to anybody -> it is available */
		if (inventory[i].model.equipmentType == equipmentType && !inventory[i].isAssigned) {
			count++;
		}
	}

	return count;
}


/* Exercise 2 */
/* Check if the whole order can be fulfilled with the inventory */
bool canFulfillOrder(tEquipment inventory[], int numEquipments, tOrderItem order[], int numOrderItems) {
	int i = 0;
	int available = 0;
	bool canFulfill = true;

	/* Check every item of the order */
	for (i = 0; i < numOrderItems; i++) {
		/* How many units of this type are available? (uses Exercise 1) */
		available = countAvailableEquipment(inventory, numEquipments, order[i].equipmentType);

		/* Not enough units -> the order cannot be fulfilled */
		if (available < order[i].amount) {
			canFulfill = false;
		}
	}

	return canFulfill;
}