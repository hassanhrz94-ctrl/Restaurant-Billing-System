/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: order.c
 * Description: Order management implementation: order initialization,
 *              adding items, updating quantities, removing items, order review,
 *              and cashier interactive workflow.
 * Contributor: MEMBER 2 (Order Management)
 * ============================================================================
 */

#include "../include/order.h"
#include "../include/food.h"
#include "../include/common.h"

/**
 * Initializes a new order structure with a unique order ID and empty values.
 */
void initOrder(Order *order, int orderId) {
    if (order == NULL) {
        return;
    }

    order->orderId = orderId;
    order->itemCount = 0;
    order->subtotal = 0.0;
    order->vat = 0.0;
    order->discount = 0.0;
    order->finalAmount = 0.0;
    order->amountReceived = 0.0;
    order->changeAmount = 0.0;
    order->isPaid = false;
    order->paymentMethod[0] = '\0';

    /* Record timestamp of when order creation started */
    getCurrentDateTime(order->orderDateTime, sizeof(order->orderDateTime));
}

/**
 * Searches for a food item in the order's item list by its Food ID.
 * Returns the array index if found (0 to itemCount - 1), or -1 if not in the order.
 */
int findOrderItemIndex(const Order *order, int foodId) {
    if (order == NULL) {
        return -1;
    }

    for (int i = 0; i < order->itemCount; i++) {
        if (order->items[i].item.id == foodId) {
            return i;
        }
    }

    return -1;
}

/**
 * Adds a food item and quantity to the order.
 * If the item is already present in the order, its quantity is increased
 * instead of creating duplicate line entries.
 * Returns true on success, false on validation failure.
 */
bool addFoodToOrder(Order *order, int foodId, int quantity) {
    if (order == NULL) {
        return false;
    }

    /* Reject zero or negative quantities */
    if (quantity <= 0) {
        printf("[ERROR] Quantity must be at least 1!\n");
        return false;
    }

    /* Validate that food ID exists in the menu */
    const FoodItem *food = getFoodItemById(foodId);
    if (food == NULL) {
        printf("[ERROR] Invalid Food ID %d! Item does not exist in the menu.\n", foodId);
        return false;
    }

    /* Check if the item is already in the order */
    int existingIndex = findOrderItemIndex(order, foodId);

    if (existingIndex >= 0) {
        /* Update quantity for existing line item */
        order->items[existingIndex].quantity += quantity;
        order->items[existingIndex].itemTotal =
            order->items[existingIndex].quantity * order->items[existingIndex].item.price;

        printf("\n[SUCCESS] Updated existing item: '%s'\n", food->name);
        printf("          New total quantity: %d  (Item Total: %.2f %s)\n",
               order->items[existingIndex].quantity,
               order->items[existingIndex].itemTotal,
               CURRENCY_SYMBOL);
        return true;
    }

    /* Check if order has reached maximum capacity */
    if (order->itemCount >= MAX_ORDER_ITEMS) {
        printf("[ERROR] Order is full! Maximum %d distinct items allowed per order.\n", MAX_ORDER_ITEMS);
        return false;
    }

    /* Add new item entry */
    int index = order->itemCount;
    order->items[index].item = *food;
    order->items[index].quantity = quantity;
    order->items[index].itemTotal = quantity * food->price;
    order->itemCount++;

    printf("\n[SUCCESS] Added: %d x '%s' @ %.2f %s each\n",
           quantity, food->name, food->price, CURRENCY_SYMBOL);
    printf("          Item Total: %.2f %s\n",
           order->items[index].itemTotal, CURRENCY_SYMBOL);

    return true;
}

/**
 * Updates the quantity of an existing food item in the order.
 * Returns true on success, false if item was not in order or quantity is invalid.
 */
bool updateOrderItemQuantity(Order *order, int foodId, int newQuantity) {
    if (order == NULL) {
        return false;
    }

    if (newQuantity <= 0) {
        printf("[ERROR] New quantity must be greater than 0! (Use 'Remove Item' option to remove)\n");
        return false;
    }

    int index = findOrderItemIndex(order, foodId);
    if (index < 0) {
        printf("[ERROR] Food item with ID %d is not in the current order.\n", foodId);
        return false;
    }

    order->items[index].quantity = newQuantity;
    order->items[index].itemTotal = newQuantity * order->items[index].item.price;

    printf("\n[SUCCESS] Updated '%s' quantity to %d. (New Total: %.2f %s)\n",
           order->items[index].item.name,
           newQuantity,
           order->items[index].itemTotal,
           CURRENCY_SYMBOL);

    return true;
}

/**
 * Removes a food item from the active order and compacts the array.
 * Returns true on success, false if item was not found.
 */
bool removeOrderItem(Order *order, int foodId) {
    if (order == NULL || order->itemCount == 0) {
        printf("[ERROR] Order is currently empty!\n");
        return false;
    }

    int index = findOrderItemIndex(order, foodId);
    if (index < 0) {
        printf("[ERROR] Food item with ID %d was not found in this order.\n", foodId);
        return false;
    }

    char removedName[MAX_NAME_LEN];
    strncpy(removedName, order->items[index].item.name, sizeof(removedName) - 1);
    removedName[sizeof(removedName) - 1] = '\0';

    /* Shift subsequent items one position to the left to preserve contiguous array */
    for (int i = index; i < order->itemCount - 1; i++) {
        order->items[i] = order->items[i + 1];
    }

    order->itemCount--;

    printf("\n[SUCCESS] Successfully removed '%s' from the order.\n", removedName);
    return true;
}

/**
 * Displays a formatted table of all items currently in the active order,
 * with running subtotal and item count.
 */
void displayOrderSummary(const Order *order) {
    if (order == NULL) {
        return;
    }

    printHeader("CURRENT ORDER SUMMARY");
    printf(" Order ID: #%d\n", order->orderId);
    printf(" Created:  %s\n", order->orderDateTime);
    printf("+----+------+----------------------+-----+------------+------------+\n");
    printf("| #  | ID   | Item Name            | Qty | Unit Price | Total(BDT) |\n");
    printf("+----+------+----------------------+-----+------------+------------+\n");

    if (order->itemCount == 0) {
        printf("| %-68s |\n", "  [ Order is currently empty. No items added yet ]");
        printf("+----+------+----------------------+-----+------------+------------+\n\n");
        return;
    }

    double runningSubtotal = 0.0;
    int totalUnits = 0;

    for (int i = 0; i < order->itemCount; i++) {
        printf("| %-2d | %-4d | %-20s | %3d | %10.2f | %10.2f |\n",
               i + 1,
               order->items[i].item.id,
               order->items[i].item.name,
               order->items[i].quantity,
               order->items[i].item.price,
               order->items[i].itemTotal);

        runningSubtotal += order->items[i].itemTotal;
        totalUnits += order->items[i].quantity;
    }

    printf("+----+------+----------------------+-----+------------+------------+\n");
    printf("| %-38s | %3d | Subtotal:  | %10.2f |\n", "Distinct Items: ", totalUnits, runningSubtotal);
    printf("+--------------------------------------------+------------+------------+\n\n");
}

/**
 * Interactive driver function allowing the cashier to create and adjust an order:
 * adding items, updating quantities, removing items, reviewing the order, or cancelling.
 * Returns true if the order is confirmed to proceed to billing; false if cancelled.
 */
bool runOrderCreationWorkflow(Order *order, int orderId) {
    initOrder(order, orderId);

    printf("\n");
    printDivider('*', 68);
    printf("           STARTED NEW CUSTOMER ORDER: #%d\n", orderId);
    printDivider('*', 68);

    while (1) {
        printf("\n================ ORDER ACTIONS (Order #%d) ================\n", orderId);
        printf("  [1] Add Item to Order\n");
        printf("  [2] Update Item Quantity\n");
        printf("  [3] Remove Item from Order\n");
        printf("  [4] View Current Order Summary\n");
        printf("  [5] View Full Food Menu\n");
        printf("  [6] Confirm Order & Proceed to Billing\n");
        printf("  [7] Cancel Order\n");
        printf("============================================================\n");

        int choice = getSafeInt("Select an action (1 - 7): ", 1, 7);

        switch (choice) {
            case 1: {
                /* Add Item */
                printf("\n--- ADD FOOD ITEM ---\n");
                int foodId = getSafeInt("Enter Food ID (1 - 15, or 0 to see menu): ", 0, MENU_ITEM_COUNT);
                if (foodId == 0) {
                    displayFoodMenu();
                    foodId = getSafeInt("Enter Food ID to add (1 - 15): ", 1, MENU_ITEM_COUNT);
                }

                int quantity = getSafeInt("Enter Quantity (1 - 99): ", 1, 99);
                addFoodToOrder(order, foodId, quantity);
                break;
            }

            case 2: {
                /* Update Quantity */
                if (order->itemCount == 0) {
                    printf("\n[NOTICE] Order is empty. Add items first.\n");
                    break;
                }
                displayOrderSummary(order);
                printf("--- UPDATE ITEM QUANTITY ---\n");
                int foodId = getSafeInt("Enter Food ID to update: ", 1, 999);
                int newQty = getSafeInt("Enter New Quantity (1 - 99): ", 1, 99);
                updateOrderItemQuantity(order, foodId, newQty);
                break;
            }

            case 3: {
                /* Remove Item */
                if (order->itemCount == 0) {
                    printf("\n[NOTICE] Order is empty. Nothing to remove.\n");
                    break;
                }
                displayOrderSummary(order);
                printf("--- REMOVE ITEM ---\n");
                int foodId = getSafeInt("Enter Food ID to remove from order: ", 1, 999);
                removeOrderItem(order, foodId);
                break;
            }

            case 4: {
                /* View Summary */
                displayOrderSummary(order);
                break;
            }

            case 5: {
                /* View Menu */
                displayFoodMenu();
                break;
            }

            case 6: {
                /* Confirm Order */
                if (order->itemCount == 0) {
                    printf("\n[ERROR] Cannot proceed to billing! The order has no items.\n");
                    printf("        Please add at least one item or cancel the order.\n");
                    break;
                }

                displayOrderSummary(order);
                bool proceed = getYesNoConfirmation("Proceed to billing and payment for this order? (Y/N): ");
                if (proceed) {
                    return true; /* Order confirmed */
                }
                break;
            }

            case 7: {
                /* Cancel Order */
                bool confirmCancel = getYesNoConfirmation("Are you sure you want to cancel this order? (Y/N): ");
                if (confirmCancel) {
                    printf("\n[INFO] Order #%d has been cancelled.\n", orderId);
                    return false;
                }
                break;
            }

            default:
                break;
        }
    }
}
