/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: food.h
 * Description: Declarations for food menu data structures, initialization,
 *              item lookup, and menu display.
 * Contributor: MEMBER 1 (Main Menu and Food Management)
 * ============================================================================
 */

#ifndef FOOD_H
#define FOOD_H

#include "common.h"

/* Initializes the predefined static array of 15 food items */
void initFoodMenu(void);

/* Returns the total number of items in the menu (15) */
int getFoodMenuCount(void);

/* Searches for a food item by its ID. Returns pointer to item or NULL if not found */
const FoodItem* getFoodItemById(int id);

/* Returns pointer to the static menu array */
const FoodItem* getAllFoodItems(void);

/* Displays the complete 15-item food menu in a formatted tabular layout */
void displayFoodMenu(void);

/* Interactive console function to search and view a specific food item by ID */
void searchFoodItemUI(void);

#endif /* FOOD_H */
