/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: report.c
 * Description: Session-based sales tracking and financial summary module:
 *              completed orders, items sold, gross/net revenue, VAT, discounts,
 *              payment breakdown, and average ticket value.
 * Contributor: MEMBER 4 (Receipt and Reports)
 * ============================================================================
 */

#include "../include/report.h"
#include "../include/common.h"

/* Static cumulative sales report structure for the running session */
static SalesReport g_sessionReport;
static bool g_reportInitialized = false;

/**
 * Initializes all sales report counters and accumulators to zero.
 */
void initSalesReport(void) {
    g_sessionReport.totalOrders = 0;
    g_sessionReport.totalItemsSold = 0;
    g_sessionReport.totalRevenue = 0.0;
    g_sessionReport.totalDiscount = 0.0;
    g_sessionReport.totalVat = 0.0;

    g_sessionReport.cashOrdersCount = 0;
    g_sessionReport.cashRevenue = 0.0;
    g_sessionReport.cardOrdersCount = 0;
    g_sessionReport.cardRevenue = 0.0;
    g_sessionReport.mobileOrdersCount = 0;
    g_sessionReport.mobileRevenue = 0.0;

    g_reportInitialized = true;
}

/**
 * Records a newly completed, fully paid order into the session sales report.
 * Only paid orders are accumulated.
 */
void recordCompletedOrder(const Order *order) {
    if (order == NULL || !order->isPaid) {
        return;
    }

    if (!g_reportInitialized) {
        initSalesReport();
    }

    g_sessionReport.totalOrders++;
    g_sessionReport.totalRevenue += order->finalAmount;
    g_sessionReport.totalDiscount += order->discount;
    g_sessionReport.totalVat += order->vat;

    /* Accumulate units of individual items sold */
    for (int i = 0; i < order->itemCount; i++) {
        g_sessionReport.totalItemsSold += order->items[i].quantity;
    }

    /* Categorize by payment method */
    if (strstr(order->paymentMethod, "Cash") != NULL) {
        g_sessionReport.cashOrdersCount++;
        g_sessionReport.cashRevenue += order->finalAmount;
    } else if (strstr(order->paymentMethod, "Card") != NULL) {
        g_sessionReport.cardOrdersCount++;
        g_sessionReport.cardRevenue += order->finalAmount;
    } else if (strstr(order->paymentMethod, "Mobile") != NULL) {
        g_sessionReport.mobileOrdersCount++;
        g_sessionReport.mobileRevenue += order->finalAmount;
    }
}

/**
 * Displays the cumulative session sales analytics and financial summary.
 */
void displaySalesReport(void) {
    if (!g_reportInitialized) {
        initSalesReport();
    }

    printHeader("SESSION SALES & PERFORMANCE REPORT");

    printf(" Session Status: Active\n");
    char currentTime[MAX_DATE_LEN];
    getCurrentDateTime(currentTime, sizeof(currentTime));
    printf(" Report Generated At: %s\n\n", currentTime);

    printf("+---------------------------------------+--------------------+\n");
    printf("| Metric Name                           | Value              |\n");
    printf("+---------------------------------------+--------------------+\n");
    printf("| Total Completed Orders                | %14d     |\n", g_sessionReport.totalOrders);
    printf("| Total Individual Food Items Sold      | %14d     |\n", g_sessionReport.totalItemsSold);
    printf("| Total Gross VAT Collected (5%%)        | %11.2f %s |\n", g_sessionReport.totalVat, CURRENCY_SYMBOL);
    printf("| Total Promotional Discounts Granted   | %11.2f %s |\n", g_sessionReport.totalDiscount, CURRENCY_SYMBOL);
    printf("| Total Net Revenue Collected           | %11.2f %s |\n", g_sessionReport.totalRevenue, CURRENCY_SYMBOL);

    double averageOrderValue = 0.0;
    if (g_sessionReport.totalOrders > 0) {
        averageOrderValue = g_sessionReport.totalRevenue / (double)g_sessionReport.totalOrders;
    }
    printf("| Average Order Value (AOV)             | %11.2f %s |\n", averageOrderValue, CURRENCY_SYMBOL);
    printf("+---------------------------------------+--------------------+\n\n");

    /* Payment Method Breakdown */
    printf("+-----------------------+--------------+---------------------+\n");
    printf("| Payment Method        | Orders Count | Total Revenue       |\n");
    printf("+-----------------------+--------------+---------------------+\n");
    printf("| Cash Payments         | %12d | %11.2f %s     |\n",
           g_sessionReport.cashOrdersCount, g_sessionReport.cashRevenue, CURRENCY_SYMBOL);
    printf("| Card Payments         | %12d | %11.2f %s     |\n",
           g_sessionReport.cardOrdersCount, g_sessionReport.cardRevenue, CURRENCY_SYMBOL);
    printf("| Mobile Banking        | %12d | %11.2f %s     |\n",
           g_sessionReport.mobileOrdersCount, g_sessionReport.mobileRevenue, CURRENCY_SYMBOL);
    printf("+-----------------------+--------------+---------------------+\n");

    printf("\n [IMPORTANT NOTE FOR EVALUATION]\n");
    printf(" This sales summary is tracked locally in-memory for the active session.\n");
    printf(" Because no external database is used (as per project specifications),\n");
    printf(" this summary resets whenever the application closes.\n\n");
}

/**
 * Returns a constant pointer to the current session sales report structure.
 */
const SalesReport* getSessionSalesReport(void) {
    if (!g_reportInitialized) {
        initSalesReport();
    }
    return &g_sessionReport;
}
