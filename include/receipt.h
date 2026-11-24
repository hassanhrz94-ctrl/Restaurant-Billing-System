/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: receipt.h
 * Description: Declarations for generating professional customer receipts
 *              on the console terminal and saving them into TXT files.
 * Contributor: MEMBER 4 (Receipt and Reports)
 * ============================================================================
 */

#ifndef RECEIPT_H
#define RECEIPT_H

#include "common.h"

/* Prints a cleanly formatted official receipt in the terminal console */
void printTerminalReceipt(const Order *order);

/* Writes the official customer receipt to a TXT file in the receipts/ folder */
/* Returns true on success, false if file creation/write failed */
bool saveReceiptToFile(const Order *order, char *outFilePath, int maxPathLen);

#endif /* RECEIPT_H */
