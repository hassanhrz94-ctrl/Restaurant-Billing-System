/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: billing.h
 * Description: Declarations for financial calculations: subtotal, VAT (5%),
 *              promotional discount (10% on >= 1000 BDT), and final bill.
 * Contributor: MEMBER 3 (Billing and Payment)
 * ============================================================================
 */

#ifndef BILLING_H
#define BILLING_H

#include "common.h"

/* Calculates subtotal, VAT, discount, and final bill amount for an order */
void calculateOrderBilling(Order *order);

/* Displays a formatted billing breakdown of subtotal, VAT, discount, and total */
void displayBillingBreakdown(const Order *order);

#endif /* BILLING_H */
