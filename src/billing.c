/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: billing.c
 * Description: Financial calculations module: subtotal summing, 5% VAT,
 *              10% discount on orders >= 1000 BDT, and final bill computation.
 * Contributor: MEMBER 3 (Billing and Payment)
 * ============================================================================
 */

#include "../include/billing.h"
#include "../include/common.h"

/**
 * Calculates subtotal, VAT, discount, and final bill amount for an active order.
 * - Subtotal: sum of (item price * quantity) across all ordered items.
 * - VAT: 5% of subtotal.
 * - Discount: 10% of subtotal if subtotal >= 1000.00 BDT; otherwise 0.00 BDT.
 * - Final Bill: Subtotal + VAT - Discount (guaranteed non-negative).
 */
void calculateOrderBilling(Order *order) {
    if (order == NULL) {
        return;
    }

    double subtotal = 0.0;

    /* Sum individual line item totals */
    for (int i = 0; i < order->itemCount; i++) {
        subtotal += order->items[i].itemTotal;
    }

    order->subtotal = subtotal;

    /* Calculate 5% VAT */
    order->vat = subtotal * VAT_RATE;

    /* Apply a 10% promotional discount when subtotal reaches or exceeds 1000 BDT */
    if (subtotal >= DISCOUNT_THRESHOLD) {
        order->discount = subtotal * DISCOUNT_RATE;
    } else {
        order->discount = 0.0;
    }

    /* Compute final bill payable */
    double finalPayable = order->subtotal + order->vat - order->discount;
    if (finalPayable < 0.0) {
        finalPayable = 0.0;
    }
    order->finalAmount = finalPayable;
}

/**
 * Displays a detailed breakdown of the billing calculations.
 */
void displayBillingBreakdown(const Order *order) {
    if (order == NULL) {
        return;
    }

    printHeader("BILLING BREAKDOWN");
    printf(" Order ID:               #%d\n", order->orderId);
    printf(" Subtotal (%d items):     %10.2f %s\n", order->itemCount, order->subtotal, CURRENCY_SYMBOL);
    printf(" VAT (%.0f%%):              + %10.2f %s\n", VAT_RATE * 100.0, order->vat, CURRENCY_SYMBOL);

    if (order->discount > 0.0) {
        printf(" Discount (%.0f%% on >= 1k): - %10.2f %s  [DISCOUNT APPLIED!]\n",
               DISCOUNT_RATE * 100.0, order->discount, CURRENCY_SYMBOL);
    } else {
        printf(" Discount:               - %10.2f %s  (Orders >= 1000 BDT get 10%% off)\n",
               0.0, CURRENCY_SYMBOL);
    }

    printDivider('-', 48);
    printf(" Total Payable Amount:     %10.2f %s\n", order->finalAmount, CURRENCY_SYMBOL);
    printDivider('=', 48);
    printf("\n");
}
