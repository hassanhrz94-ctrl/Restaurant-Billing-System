/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: main.c
 * Description: Program entry point and central coordinator. Initializes
 *              subsystems, hosts the main dashboard loop, and directs
 *              the user through menu browsing, ordering, and reporting.
 * Contributor: MEMBER 1 (Main Menu and Food Management)
 * Course: CSE Group Project (4 Members)
 * ============================================================================
 */

#include "../include/common.h"
#include "../include/food.h"
#include "../include/menu.h"
#include "../include/order.h"
#include "../include/billing.h"
#include "../include/payment.h"
#include "../include/receipt.h"
#include "../include/report.h"

int main(void) {
    /* Initialize subsystems */
    initFoodMenu();
    initSalesReport();
    ensureDirectoryExists("receipts");

    /* Track auto-incrementing session order ID starting at 1001 */
    int nextOrderId = STARTING_ORDER_ID;

    /* Display the welcome banner */
    displayWelcomeScreen();

    bool running = true;
    while (running) {
        displayMainMenu();
        int choice = getSafeInt("Select a dashboard option (1 - 4): ", 1, 4);

        switch (choice) {
            case 1: {
                /* Option 1: View Food Menu & Search Item */
                displayFoodMenu();
                printf("  [1] Search Food Item by ID\n");
                printf("  [2] Return to Main Dashboard\n");
                int subChoice = getSafeInt("Select option (1 - 2): ", 1, 2);

                if (subChoice == 1) {
                    searchFoodItemUI();
                }
                pauseForUser();
                break;
            }

            case 2: {
                /* Option 2: Create New Customer Order */
                Order currentOrder;
                bool orderConfirmed = runOrderCreationWorkflow(&currentOrder, nextOrderId);

                if (orderConfirmed) {
                    /* Process payment for the confirmed order */
                    bool paymentSuccess = processOrderPayment(&currentOrder);

                    if (paymentSuccess) {
                        /* 1. Display terminal receipt */
                        printTerminalReceipt(&currentOrder);

                        /* 2. Save receipt to individual TXT file */
                        char savedPath[MAX_PATH_LEN];
                        saveReceiptToFile(&currentOrder, savedPath, sizeof(savedPath));

                        /* 3. Record order into session sales analytics */
                        recordCompletedOrder(&currentOrder);

                        /* Increment order ID for the next customer */
                        nextOrderId++;

                        printf("\n[SUCCESS] Order #%d finalized and completed successfully!\n", currentOrder.orderId);
                    } else {
                        printf("\n[NOTICE] Order #%d was aborted during payment.\n", currentOrder.orderId);
                    }
                } else {
                    printf("\n[NOTICE] Order #%d was cancelled by cashier.\n", nextOrderId);
                }

                pauseForUser();
                break;
            }

            case 3: {
                /* Option 3: View Cumulative Session Sales Report */
                displaySalesReport();
                pauseForUser();
                break;
            }

            case 4: {
                /* Option 4: Exit Application */
                bool confirmExit = getYesNoConfirmation("Are you sure you want to exit Food Corner POS? (Y/N): ");
                if (confirmExit) {
                    displayExitScreen();
                    running = false;
                }
                break;
            }

            default:
                break;
        }
    }

    return 0;
}
