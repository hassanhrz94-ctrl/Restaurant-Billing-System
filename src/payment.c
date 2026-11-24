/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: payment.c
 * Description: Payment processing implementation supporting 3 methods:
 *              Cash (with change calculation & insufficient cash detection),
 *              Card (safe simulation), and Mobile Banking (bKash/Nagad/Rocket).
 * Contributor: MEMBER 3 (Billing and Payment)
 * ============================================================================
 */

#include "../include/payment.h"
#include "../include/billing.h"
#include "../include/common.h"

/**
 * Handles simulated card payment.
 * Emphasizes that this is an academic safe simulation without asking for private data.
 */
bool processCardPayment(Order *order) {
    printf("\n--- CARD PAYMENT METHOD (Simulated) ---\n");
    printf(" Payable Amount: %.2f %s\n", order->finalAmount, CURRENCY_SYMBOL);
    printf(" Select Card Type:\n");
    printf("   [1] Visa\n");
    printf("   [2] MasterCard\n");
    printf("   [3] American Express\n");
    printf("   [4] Cancel Card Payment\n");

    int cardChoice = getSafeInt("Select option (1 - 4): ", 1, 4);
    if (cardChoice == 4) {
        printf("[INFO] Card payment cancelled.\n");
        return false;
    }

    const char *cardType = "Visa";
    if (cardChoice == 2) cardType = "MasterCard";
    else if (cardChoice == 3) cardType = "Amex";

    printf("\n[SIMULATION] Please tap / insert your %s card at the POS terminal...\n", cardType);
    printf("[SIMULATION] Communicating with bank server... (Simulated)\n");
    printf("[SIMULATION] Transaction Approved!\n");
    printf("[NOTICE] No real bank credentials, card numbers, or PINs were collected.\n");

    /* Finalize payment status */
    snprintf(order->paymentMethod, sizeof(order->paymentMethod), "Card (%s)", cardType);
    order->amountReceived = order->finalAmount;
    order->changeAmount = 0.0;
    order->isPaid = true;

    printf("\n>>> PAYMENT COMPLETED SUCCESSFULLY VIA CARD! <<<\n");
    return true;
}

/**
 * Handles simulated mobile banking payment (bKash, Nagad, Rocket).
 */
bool processMobileBankingPayment(Order *order) {
    printf("\n--- MOBILE BANKING PAYMENT (Simulated) ---\n");
    printf(" Payable Amount: %.2f %s\n", order->finalAmount, CURRENCY_SYMBOL);
    printf(" Select Mobile Provider:\n");
    printf("   [1] bKash\n");
    printf("   [2] Nagad\n");
    printf("   [3] Rocket\n");
    printf("   [4] Cancel Mobile Payment\n");

    int providerChoice = getSafeInt("Select provider (1 - 4): ", 1, 4);
    if (providerChoice == 4) {
        printf("[INFO] Mobile banking payment cancelled.\n");
        return false;
    }

    const char *providerName = "bKash";
    if (providerChoice == 2) providerName = "Nagad";
    else if (providerChoice == 3) providerName = "Rocket";

    char simulatedPhone[32];
    printf("Enter customer %s mobile number (e.g. 017xxxxxxxx): ", providerName);
    readSafeLine(simulatedPhone, sizeof(simulatedPhone));

    /* Generate a realistic simulated Transaction ID */
    char simulatedTxnId[32];
    snprintf(simulatedTxnId, sizeof(simulatedTxnId), "TXN%dM%ld",
             order->orderId, (long)(time(NULL) % 100000));

    printf("\n[SIMULATION] Requesting payment verification from %s...\n", providerName);
    printf("[SIMULATION] Generated Transaction ID: %s\n", simulatedTxnId);
    printf("[SIMULATION] Payment verification confirmed!\n");
    printf("[NOTICE] No real PINs, passwords, or OTPs were requested.\n");

    /* Finalize payment status */
    snprintf(order->paymentMethod, sizeof(order->paymentMethod), "Mobile (%s)", providerName);
    order->amountReceived = order->finalAmount;
    order->changeAmount = 0.0;
    order->isPaid = true;

    printf("\n>>> PAYMENT COMPLETED SUCCESSFULLY VIA %s! <<<\n", providerName);
    return true;
}

/**
 * Handles cash payment processing:
 * - Asks for cash amount tendered.
 * - Rejects insufficient cash.
 * - Calculates change to return.
 */
bool processCashPayment(Order *order) {
    printf("\n--- CASH PAYMENT METHOD ---\n");
    printf(" Payable Amount: %.2f %s\n", order->finalAmount, CURRENCY_SYMBOL);

    while (1) {
        double received = getSafeDouble("Enter cash received from customer (BDT, 0 to cancel): ", 0.0, 1000000.0);

        if (received == 0.0) {
            printf("[INFO] Cash payment cancelled.\n");
            return false;
        }

        /* Check whether customer has provided sufficient cash */
        if (received < order->finalAmount) {
            double deficit = order->finalAmount - received;
            printf("\n[ERROR] Insufficient cash! Received: %.2f %s | Still required: %.2f %s\n",
                   received, CURRENCY_SYMBOL, deficit, CURRENCY_SYMBOL);
            printf("Please provide at least the required amount or cancel.\n\n");
            continue;
        }

        /* Calculate change */
        double change = received - order->finalAmount;

        order->amountReceived = received;
        order->changeAmount = change;
        strncpy(order->paymentMethod, "Cash", sizeof(order->paymentMethod) - 1);
        order->paymentMethod[sizeof(order->paymentMethod) - 1] = '\0';
        order->isPaid = true;

        printf("\n================ PAYMENT SUMMARY ================\n");
        printf(" Total Bill:       %10.2f %s\n", order->finalAmount, CURRENCY_SYMBOL);
        printf(" Cash Received:    %10.2f %s\n", order->amountReceived, CURRENCY_SYMBOL);
        printf(" Change to Return: %10.2f %s\n", order->changeAmount, CURRENCY_SYMBOL);
        printf("==================================================\n");
        printf(">>> PAYMENT COMPLETED SUCCESSFULLY VIA CASH! <<<\n");

        return true;
    }
}

/**
 * Main coordinator function for payment selection and processing.
 * Returns true if payment was completed successfully, false if cancelled.
 */
bool processOrderPayment(Order *order) {
    if (order == NULL || order->itemCount == 0) {
        printf("[ERROR] Cannot process payment for an empty order!\n");
        return false;
    }

    /* Ensure billing totals are fresh and accurate */
    calculateOrderBilling(order);
    displayBillingBreakdown(order);

    while (1) {
        printf("================ SELECT PAYMENT METHOD ================\n");
        printf("  [1] Cash Payment\n");
        printf("  [2] Card Payment (Credit/Debit - Simulated)\n");
        printf("  [3] Mobile Banking (bKash / Nagad / Rocket - Simulated)\n");
        printf("  [4] Abort Payment and Return to Main Menu\n");
        printf("=======================================================\n");

        int method = getSafeInt("Select payment method (1 - 4): ", 1, 4);

        switch (method) {
            case 1:
                if (processCashPayment(order)) {
                    return true;
                }
                break;

            case 2:
                if (processCardPayment(order)) {
                    return true;
                }
                break;

            case 3:
                if (processMobileBankingPayment(order)) {
                    return true;
                }
                break;

            case 4: {
                bool confirmAbort = getYesNoConfirmation("Abort payment? Order will NOT be marked as completed. (Y/N): ");
                if (confirmAbort) {
                    printf("\n[INFO] Payment aborted by cashier.\n");
                    return false;
                }
                break;
            }

            default:
                break;
        }
    }
}
