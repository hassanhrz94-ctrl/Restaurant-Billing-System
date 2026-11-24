/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: food.c
 * Description: Predefined restaurant menu database (15 food items), item
 *              lookup by ID, search functionality, and formatted menu display.
 * Contributor: MEMBER 1 (Main Menu and Food Management)
 * ============================================================================
 */

#include "../include/food.h"
#include "../include/common.h"

/* Static array holding exactly 15 predefined restaurant food items */
static FoodItem g_foodMenu[MENU_ITEM_COUNT];
static bool g_menuInitialized = false;

/**
 * Initializes the predefined food menu containing exactly 15 items across
 * multiple categories (Burgers, Sandwiches, Main Course, Snacks, Beverages).
 */
void initFoodMenu(void) {
    if (g_menuInitialized) {
        return;
    }

    /* Initialize the 15 items with their ID, Name, Category, and Price in BDT */
    g_foodMenu[0]  = (FoodItem){ 1,  "Chicken Burger",   "Burger",      250.00 };
    g_foodMenu[1]  = (FoodItem){ 2,  "Beef Burger",      "Burger",      300.00 };
    g_foodMenu[2]  = (FoodItem){ 3,  "Cheese Burger",    "Burger",      280.00 };
    g_foodMenu[3]  = (FoodItem){ 4,  "Club Sandwich",    "Sandwich",    220.00 };
    g_foodMenu[4]  = (FoodItem){ 5,  "Chicken Sandwich", "Sandwich",    180.00 };
    g_foodMenu[5]  = (FoodItem){ 6,  "Chicken Pizza",    "Main Course", 550.00 };
    g_foodMenu[6]  = (FoodItem){ 7,  "Beef Pizza",       "Main Course", 650.00 };
    g_foodMenu[7]  = (FoodItem){ 8,  "French Fries",     "Snacks",      150.00 };
    g_foodMenu[8]  = (FoodItem){ 9,  "Chicken Pasta",    "Main Course", 350.00 };
    g_foodMenu[10] = (FoodItem){ 11, "Cold Coffee",      "Beverage",    150.00 };
    g_foodMenu[9]  = (FoodItem){ 10, "Fried Chicken",    "Snacks",      220.00 };
    g_foodMenu[11] = (FoodItem){ 12, "Coca-Cola",        "Beverage",     50.00 };
    g_foodMenu[12] = (FoodItem){ 13, "Orange Juice",     "Beverage",    120.00 };
    g_foodMenu[13] = (FoodItem){ 14, "Mineral Water",    "Beverage",     30.00 };
    g_foodMenu[14] = (FoodItem){ 15, "Lemonade",         "Beverage",     80.00 };

    g_menuInitialized = true;
}

/**
 * Returns the total count of food items in the predefined menu.
 */
int getFoodMenuCount(void) {
    return MENU_ITEM_COUNT;
}

/**
 * Searches for a food item using its unique numerical ID (1 to 15).
 * Returns a pointer to the FoodItem if found, or NULL if the ID is invalid.
 */
const FoodItem* getFoodItemById(int id) {
    /* Ensure the menu is initialized before searching */
    if (!g_menuInitialized) {
        initFoodMenu();
    }

    /* Iterate through the menu array to find a match */
    for (int i = 0; i < MENU_ITEM_COUNT; i++) {
        if (g_foodMenu[i].id == id) {
            return &g_foodMenu[i];
        }
    }

    return NULL; /* Food item not found */
}

/**
 * Returns a pointer to the entire food menu array.
 */
const FoodItem* getAllFoodItems(void) {
    if (!g_menuInitialized) {
        initFoodMenu();
    }
    return g_foodMenu;
}

/**
 * Displays the complete 15-item food menu in a clean, aligned tabular format.
 */
void displayFoodMenu(void) {
    if (!g_menuInitialized) {
        initFoodMenu();
    }

    printHeader("AVAILABLE FOOD MENU");
    printf("+------+----------------------+---------------+--------------+\n");
    printf("| %-4s | %-20s | %-13s | %12s |\n", "ID", "Food Name", "Category", "Price (BDT)");
    printf("+------+----------------------+---------------+--------------+\n");

    for (int i = 0; i < MENU_ITEM_COUNT; i++) {
        printf("| %-4d | %-20s | %-13s | %9.2f BDT |\n",
               g_foodMenu[i].id,
               g_foodMenu[i].name,
               g_foodMenu[i].category,
               g_foodMenu[i].price);
    }

    printf("+------+----------------------+---------------+--------------+\n");
    printf(" Special Offer: 10%% Discount on orders of 1000.00 BDT or more!\n");
    printf(" All prices are subject to 5%% VAT.\n\n");
}

/**
 * Interactive console function allowing a user/cashier to look up any food item
 * by entering its ID.
 */
void searchFoodItemUI(void) {
    printHeader("SEARCH FOOD ITEM BY ID");
    int searchId = getSafeInt("Enter Food ID to inspect (1 - 15, or 0 to return): ", 0, MENU_ITEM_COUNT);

    if (searchId == 0) {
        return;
    }

    const FoodItem *item = getFoodItemById(searchId);
    if (item != NULL) {
        printf("\n>>> Food Item Found:\n");
        printf("    ID:          %d\n", item->id);
        printf("    Name:        %s\n", item->name);
        printf("    Category:    %s\n", item->category);
        printf("    Price:       %.2f %s\n\n", item->price, CURRENCY_SYMBOL);
    } else {
        printf("\n[ERROR] No food item found with ID: %d\n\n", searchId);
    }
}
