/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: report.h
 * Description: Declarations for session-based sales tracking and analytics:
 *              completed orders, items sold, revenue, VAT, discounts, and averages.
 * Contributor: MEMBER 4 (Receipt and Reports)
 * ============================================================================
 */

#ifndef REPORT_H
#define REPORT_H

#include "common.h"

/* Initializes session sales tracking counters to zero */
void initSalesReport(void);

/* Records a newly completed, fully paid order into the sales report */
void recordCompletedOrder(const Order *order);

/* Displays the session sales report dashboard on the terminal */
void displaySalesReport(void);

/* Returns a read-only pointer to the active session sales report structure */
const SalesReport* getSessionSalesReport(void);

#endif /* REPORT_H */
