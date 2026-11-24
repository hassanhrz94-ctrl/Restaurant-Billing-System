/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: receipt.c
 * Description: Formatted customer receipt generation for console display and
 *              saving receipts to individual TXT files in receipts/ directory.
 * Contributor: MEMBER 4 (Receipt and Reports)
 * ============================================================================
 */

#include "../include/receipt.h"
#include "../include/common.h"

/**
 * Prints a professional, formatted restaurant receipt to the console terminal.
 */
void printTerminalReceipt(const Order *order) {
    if (order == NULL) {
        return;
    }

    printf("\n");
    printDivider('=', 62);
    printf("                  %s\n", RESTAURANT_NAME);
    printf("               %s\n", RESTAURANT_TAGLINE);
    printf("             Dhanmondi, Dhaka, Bangladesh\n");
    printDivider('-', 62);
    printf(" RECEIPT / TAX INVOICE\n");
    printf(" Order ID:      #%d\n", order->orderId);
    printf(" Date & Time:   %s\n", order->orderDateTime);
    printf(" Payment Mode:  %s\n", order->paymentMethod);
    printDivider('-', 62);
    printf(" %-24s %5s  %11s  %14s\n", "Item Description", "Qty", "Price(BDT)", "Total(BDT)");
    printDivider('-', 62);

    for (int i = 0; i < order->itemCount; i++) {
        printf(" %-24s %5d  %11.2f  %14.2f\n",
               order->items[i].item.name,
               order->items[i].quantity,
               order->items[i].item.price,
               order->items[i].itemTotal);
    }

    printDivider('-', 62);
    printf(" Subtotal:                                    %12.2f %s\n",
           order->subtotal, CURRENCY_SYMBOL);
    printf(" VAT (5%%):                                   + %12.2f %s\n",
           order->vat, CURRENCY_SYMBOL);

    if (order->discount > 0.0) {
        printf(" Discount (10%% Promo):                       - %12.2f %s\n",
               order->discount, CURRENCY_SYMBOL);
    } else {
        printf(" Discount:                                    - %12.2f %s\n",
               0.0, CURRENCY_SYMBOL);
    }

    printDivider('=', 62);
    printf(" NET AMOUNT PAYABLE:                          %12.2f %s\n",
           order->finalAmount, CURRENCY_SYMBOL);
    printDivider('=', 62);

    /* Show cash tendered and change if paid with cash */
    if (strstr(order->paymentMethod, "Cash") != NULL) {
        printf(" Cash Tendered:                               %12.2f %s\n",
               order->amountReceived, CURRENCY_SYMBOL);
        printf(" Change Returned:                             %12.2f %s\n",
               order->changeAmount, CURRENCY_SYMBOL);
        printDivider('-', 62);
    }

    printf("\n             Thank you for dining with us!\n");
    printf("           We look forward to serving you again!\n");
    printDivider('=', 62);
    printf("\n");
}

/**
 * Saves the generated customer receipt into an individual text file (.txt).
 * Example file path: receipts/receipt_1001.txt
 * Returns true if file was successfully written, false on error.
 */
bool saveReceiptToFile(const Order *order, char *outFilePath, int maxPathLen) {
    if (order == NULL) {
        return false;
    }

    /* Verify or create the receipts directory */
    if (!ensureDirectoryExists("receipts")) {
        printf("[WARNING] Could not verify/create 'receipts' folder!\n");
    }

    /* Build destination file path */
    char filePath[MAX_PATH_LEN];
    snprintf(filePath, sizeof(filePath), "receipts/receipt_%d.txt", order->orderId);

    /* If caller provided buffer to receive path, copy it */
    if (outFilePath != NULL && maxPathLen > 0) {
        strncpy(outFilePath, filePath, maxPathLen - 1);
        outFilePath[maxPathLen - 1] = '\0';
    }

    /* Open file for writing using standard C file handling */
    FILE *file = fopen(filePath, "w");
    if (file == NULL) {
        printf("[ERROR] Failed to create receipt file at: %s\n", filePath);
        return false;
    }

    /* Write formatted receipt text */
    fprintf(file, "==============================================================\n");
    fprintf(file, "                  %s\n", RESTAURANT_NAME);
    fprintf(file, "               %s\n", RESTAURANT_TAGLINE);
    fprintf(file, "             Dhanmondi, Dhaka, Bangladesh\n");
    fprintf(file, "--------------------------------------------------------------\n");
    fprintf(file, " OFFICIAL CUSTOMER RECEIPT / TAX INVOICE\n");
    fprintf(file, " Order ID:      #%d\n", order->orderId);
    fprintf(file, " Date & Time:   %s\n", order->orderDateTime);
    fprintf(file, " Payment Mode:  %s\n", order->paymentMethod);
    fprintf(file, "--------------------------------------------------------------\n");
    fprintf(file, " %-24s %5s  %11s  %14s\n", "Item Description", "Qty", "Price(BDT)", "Total(BDT)");
    fprintf(file, "--------------------------------------------------------------\n");

    for (int i = 0; i < order->itemCount; i++) {
        fprintf(file, " %-24s %5d  %11.2f  %14.2f\n",
                order->items[i].item.name,
                order->items[i].quantity,
                order->items[i].item.price,
                order->items[i].itemTotal);
    }

    fprintf(file, "--------------------------------------------------------------\n");
    fprintf(file, " Subtotal:                                    %12.2f %s\n",
            order->subtotal, CURRENCY_SYMBOL);
    fprintf(file, " VAT (5%%):                                   + %12.2f %s\n",
            order->vat, CURRENCY_SYMBOL);

    if (order->discount > 0.0) {
        fprintf(file, " Discount (10%% Promo):                       - %12.2f %s\n",
                order->discount, CURRENCY_SYMBOL);
    } else {
        fprintf(file, " Discount:                                    - %12.2f %s\n",
                0.0, CURRENCY_SYMBOL);
    }

    fprintf(file, "==============================================================\n");
    fprintf(file, " NET AMOUNT PAID:                             %12.2f %s\n",
            order->finalAmount, CURRENCY_SYMBOL);
    fprintf(file, "==============================================================\n");

    if (strstr(order->paymentMethod, "Cash") != NULL) {
        fprintf(file, " Cash Tendered:                               %12.2f %s\n",
                order->amountReceived, CURRENCY_SYMBOL);
        fprintf(file, " Change Returned:                             %12.2f %s\n",
                order->changeAmount, CURRENCY_SYMBOL);
        fprintf(file, "--------------------------------------------------------------\n");
    }

    fprintf(file, "\n             Thank you for dining with us!\n");
    fprintf(file, "           We look forward to serving you again!\n");
    fprintf(file, "==============================================================\n");

    fclose(file);

    printf("[SUCCESS] Receipt successfully generated and saved to: %s\n", filePath);
    return true;
}
