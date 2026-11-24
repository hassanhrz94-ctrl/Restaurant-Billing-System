/**
 * ============================================================================
 * FOOD CORNER - RESTAURANT BILLING SYSTEM
 * File: payment.h
 * Description: Declarations for payment handling: Cash, Card, and Mobile Banking.
 *              Includes payment validation, cash change calculation, and status.
 * Contributor: MEMBER 3 (Billing and Payment)
 * ============================================================================
 */

#ifndef PAYMENT_H
#define PAYMENT_H

#include "common.h"

/* Main entry for payment processing workflow. Returns true if payment was completed successfully */
bool processOrderPayment(Order *order);

/* Processes cash payment: validates cash received >= bill amount, calculates change */
bool processCashPayment(Order *order);

/* Simulates card payment confirmation */
bool processCardPayment(Order *order);

/* Simulates mobile banking (bKash/Nagad/Rocket) payment confirmation */
bool processMobileBankingPayment(Order *order);

#endif /* PAYMENT_H */
