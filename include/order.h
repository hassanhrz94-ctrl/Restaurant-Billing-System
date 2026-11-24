/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: order.h
 * Description: Declarations for customer order lifecycle management:
 *              creating orders, adding/updating/removing items, order review.
 * Contributor: MEMBER 2 (Order Management)
 * ============================================================================
 */

#ifndef ORDER_H
#define ORDER_H

#include "common.h"

/* Initializes a new empty order structure with the given order ID */
void initOrder(Order *order, int orderId);

/* Finds the index of a food item in the order's item list; returns -1 if not present */
int findOrderItemIndex(const Order *order, int foodId);

/* Adds a food item to the order or increases quantity if item already exists */
bool addFoodToOrder(Order *order, int foodId, int quantity);

/* Updates the quantity of an existing item in the order */
bool updateOrderItemQuantity(Order *order, int foodId, int newQuantity);

/* Removes a food item from the current order */
bool removeOrderItem(Order *order, int foodId);

/* Displays current items, quantities, and totals in the active order */
void displayOrderSummary(const Order *order);

/* Interactive driver function that walks the cashier through building an order */
/* Returns true if the order was confirmed for billing, false if cancelled */
bool runOrderCreationWorkflow(Order *order, int orderId);

#endif /* ORDER_H */
