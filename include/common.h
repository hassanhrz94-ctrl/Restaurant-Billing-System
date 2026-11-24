/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: common.h
 * Description: Shared definitions, constants, structures, and utility helpers
 *              used across all modules of the application.
 * Course: CSE Group Project (4 Members)
 * ============================================================================
 */

#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

/* Restaurant Information Constants */
#define RESTAURANT_NAME     "FOOD CORNER"
#define RESTAURANT_TAGLINE  "Your Food, Our Passion!"
#define CURRENCY_SYMBOL     "BDT"

/* Menu and Order Constraints */
#define MENU_ITEM_COUNT     15
#define MAX_ORDER_ITEMS     50
#define MAX_NAME_LEN        50
#define MAX_CATEGORY_LEN    30
#define MAX_DATE_LEN        32
#define MAX_METHOD_LEN      25
#define MAX_PATH_LEN        260

/* Billing and Financial Rules */
#define VAT_RATE            0.05    /* 5% VAT rate */
#define DISCOUNT_RATE       0.10    /* 10% discount rate */
#define DISCOUNT_THRESHOLD  1000.00 /* Minimum subtotal for discount in BDT */

/* Session Starting Order ID */
#define STARTING_ORDER_ID   1001

/**
 * Structure representing a Food Item in the restaurant menu.
 */
typedef struct {
    int id;                         /* Unique Food Identifier (1 to 15) */
    char name[MAX_NAME_LEN];        /* Name of the food item */
    char category[MAX_CATEGORY_LEN];/* Food Category (Burger, Beverage, etc.) */
    double price;                   /* Unit price in BDT */
} FoodItem;

/**
 * Structure representing an individual line-item within an order.
 */
typedef struct {
    FoodItem item;                  /* Copy of the food item details */
    int quantity;                   /* Quantity ordered (must be positive) */
    double itemTotal;               /* Quantity * item.price */
} OrderItem;

/**
 * Structure representing a complete Customer Order.
 */
typedef struct {
    int orderId;                        /* Unique session order ID */
    OrderItem items[MAX_ORDER_ITEMS];   /* Array of line items */
    int itemCount;                      /* Current number of distinct items */
    double subtotal;                    /* Sum of all item totals */
    double vat;                         /* Calculated VAT (5%) */
    double discount;                    /* Calculated Discount (10% if >= 1000) */
    double finalAmount;                 /* subtotal + vat - discount */
    char paymentMethod[MAX_METHOD_LEN]; /* "Cash", "Card", "Mobile Banking" */
    double amountReceived;              /* Cash received from customer */
    double changeAmount;                /* Change returned to customer */
    char orderDateTime[MAX_DATE_LEN];   /* Formatted timestamp string */
    bool isPaid;                        /* Payment status flag */
} Order;

/**
 * Structure tracking the session-based cumulative sales summary.
 */
typedef struct {
    int totalOrders;            /* Count of successfully paid orders */
    int totalItemsSold;         /* Total individual food units sold */
    double totalRevenue;        /* Cumulative final bill revenue */
    double totalDiscount;       /* Cumulative discounts granted */
    double totalVat;            /* Cumulative VAT collected */
    int cashOrdersCount;        /* Number of orders paid via Cash */
    double cashRevenue;         /* Total revenue from Cash payments */
    int cardOrdersCount;        /* Number of orders paid via Card */
    double cardRevenue;         /* Total revenue from Card payments */
    int mobileOrdersCount;      /* Number of orders paid via Mobile Banking */
    double mobileRevenue;       /* Total revenue from Mobile Banking */
} SalesReport;

/* ============================================================================
 * Shared Console Input & Output Utility Prototypes
 * ============================================================================ */

/* Reads a line from stdin safely without buffer overflow, stripping trailing newline */
bool readSafeLine(char *buffer, int maxLen);

/* Prompts user and returns a validated integer between min and max */
int getSafeInt(const char *prompt, int min, int max);

/* Prompts user and returns a validated floating-point double >= min */
double getSafeDouble(const char *prompt, double min, double max);

/* Prompts user for a yes/no confirmation (returns true for Y/y, false for N/n) */
bool getYesNoConfirmation(const char *prompt);

/* Formats and prints styled console banners and divider lines */
void printDivider(char ch, int length);
void printHeader(const char *title);

/* Populates buffer with formatted current date and time */
void getCurrentDateTime(char *buffer, int maxLen);

/* Pauses execution until the user presses Enter */
void pauseForUser(void);

/* Cross-platform directory creation (creates receipts folder if missing) */
bool ensureDirectoryExists(const char *folderPath);

#endif /* COMMON_H */
