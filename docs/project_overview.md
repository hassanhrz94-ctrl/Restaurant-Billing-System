# FOOD CORNER – RESTAURANT BILLING SYSTEM
## Comprehensive Project Overview

---

### 1. Executive Summary

**FOOD CORNER** is a console-based Point of Sale (POS) and Restaurant Billing System developed entirely in standard C (C11). The project is engineered as a university CSE group project for a 4-member team, demonstrating core software engineering principles, modular structured programming, defensive input validation, robust file handling, and memory safety without relying on third-party frameworks, external databases, or web servers.

The application allows a restaurant cashier to manage customer orders smoothly: browsing the food catalog, dynamically assembling and modifying orders, calculating subtotals with 5% government VAT and 10% promotional discounts, simulating diverse payment methods (Cash, Card, Mobile Banking), generating formatted customer receipts saved to physical `.txt` files, and viewing session-wide sales reports.

---

### 2. Project Metadata

- **Project Name:** Food Corner – Restaurant Billing System
- **Tagline:** *"Your Food, Our Passion!"*
- **Application Type:** Local Desktop Terminal POS Application
- **Language Standard:** C (C11 / ISO/IEC 9899:2011)
- **Target Platforms:** Windows (MinGW / GCC) and Unix/Linux (GCC / Clang)
- **Academic Context:** First/Second-Year CSE Structured Programming Group Project
- **Currency:** Bangladeshi Taka (BDT / ৳)

---

### 3. Core Technical Constraints & Architecture

To maintain strict adherence to university academic project guidelines:
1. **Pure C Implementation:** 100% C code. No C++, Python, JavaScript, HTML, CSS, or shell scripts are used for application logic.
2. **Zero External Dependencies:** Only standard C library headers (`<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<stdbool.h>`, `<time.h>`) are utilized.
3. **In-Memory Data Structures:** All data (menu items, customer orders, cumulative session totals) are stored using fixed-size C `struct`s and arrays.
4. **Persistent File Output:** Successfully paid orders are archived as individual text receipts (`receipts/receipt_<id>.txt`) using standard file streams (`fopen`, `fprintf`, `fclose`).
5. **Session-Based Analytics:** Sales metrics (total revenue, VAT collected, promotional discounts granted, payment method counts) are tracked in volatile application memory for the active runtime session and intentionally reset upon termination.

---

### 4. Food Menu Catalog

The system includes a predefined 15-item food catalog spanning Burgers, Sandwiches, Main Courses, Snacks, and Beverages:

| ID | Food Item Name | Category | Price (BDT) |
|:--:|:---------------|:---------|------------:|
| 1  | Chicken Burger | Burger | 250.00 |
| 2  | Beef Burger | Burger | 300.00 |
| 3  | Cheese Burger | Burger | 280.00 |
| 4  | Club Sandwich | Sandwich | 220.00 |
| 5  | Chicken Sandwich | Sandwich | 180.00 |
| 6  | Chicken Pizza | Main Course | 550.00 |
| 7  | Beef Pizza | Main Course | 650.00 |
| 8  | French Fries | Snacks | 150.00 |
| 9  | Chicken Pasta | Main Course | 350.00 |
| 10 | Fried Chicken | Snacks | 220.00 |
| 11 | Cold Coffee | Beverage | 150.00 |
| 12 | Coca-Cola | Beverage | 50.00 |
| 13 | Orange Juice | Beverage | 120.00 |
| 14 | Mineral Water | Beverage | 30.00 |
| 15 | Lemonade | Beverage | 80.00 |

---

### 5. Business & Financial Logic

The billing calculations strictly enforce restaurant business rules:

1. **Subtotal Calculation:**
   $$\text{Subtotal} = \sum_{i=1}^{N} (\text{Item Price}_i \times \text{Quantity}_i)$$
2. **Value Added Tax (VAT):**
   $$\text{VAT} = \text{Subtotal} \times 0.05 \quad (5\%)$$
3. **Promotional Discount:**
   $$\text{Discount} = \begin{cases} 
   \text{Subtotal} \times 0.10 & \text{if Subtotal} \ge 1000.00 \text{ BDT} \\
   0.00 & \text{otherwise}
   \end{cases}$$
4. **Net Payable Bill:**
   $$\text{Final Bill} = \max(0.00, \; \text{Subtotal} + \text{VAT} - \text{Discount})$$
5. **Cash Change Return:**
   $$\text{Change} = \text{Amount Received} - \text{Final Bill} \quad (\text{Valid only when Amount Received} \ge \text{Final Bill})$$

---

### 6. C Programming Concepts Demonstrated

The codebase serves as an educational showcase of foundational C programming concepts:

- **Variables & Basic Data Types:** `int`, `double`, `char`, `bool`, `size_t`.
- **Preprocessors & Header Guards:** `#ifndef`, `#define`, `#endif`, `#include`.
- **Structures (`struct`):** Hierarchical nested structures (`FoodItem`, `OrderItem`, `Order`, `SalesReport`).
- **Arrays:** Contiguous memory arrays for food items and order items.
- **Pointers & Memory Referencing:** Passing structure pointers (`Order *order`) to avoid expensive stack copies and enable direct in-place mutation.
- **Control Flow:**
  - `if-else` conditionals for validation and discount rules.
  - `switch-case` for clean multi-branch menu navigation.
  - `while` and `for` loops for iteration and input reprompting.
- **Safe Input & String Handling:**
  - Rejection of unsafe `gets()`.
  - Use of `fgets()` combined with `strtol()` and `strtod()` for bulletproof input parsing.
  - Safe string manipulation via `snprintf()`, `strncpy()`, `strstr()`, and `strlen()`.
- **File I/O (`<stdio.h>`):** File creation, formatting, error checking, and closure (`fopen`, `fprintf`, `fclose`).
- **Date & Time Operations (`<time.h>`):** Formatting system timestamps via `localtime()` and `strftime()`.
- **Defensive Error Handling:** Range verification, division-by-zero avoidance, buffer flushing.

---

### 7. Limitations & Future Roadmap

#### Current Limitations
- **Volatile Storage:** Cumulative sales analytics and pending order states reside in memory and reset upon application termination.
- **Single Terminal Instance:** Concurrency and multiple simultaneous POS registers are not supported.
- **Console Interface:** Relies on ASCII character formatting rather than a graphical windowed UI.

#### Future Enhancements
- Binary file persistence (`fwrite`/`fread`) or SQLite integration for multi-day historical sales records.
- User authentication and role-based permissions (Cashier vs. Store Manager).
- Table reservation and dining room table-tracking capabilities.
- Direct network ESC/POS thermal printer driver integration.
