# FOOD CORNER – RESTAURANT BILLING SYSTEM

[![C Standard](https://img.shields.io/badge/Language-C11-blue.svg)](https://en.wikipedia.org/wiki/C11_(C_standard_revision))
[![Compiler](https://img.shields.io/badge/Compiler-GCC%20%2F%20MinGW-green.svg)](https://gcc.gnu.org/)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)](https://en.wikipedia.org/wiki/Cross-platform_software)
[![Project Type](https://img.shields.io/badge/Project-University%20CSE%20Group%20Project-orange.svg)]()
[![Team Size](https://img.shields.io/badge/Team-4%20Members-purple.svg)]()

> *"Your Food, Our Passion!"*  
> An educational, modular, robust, and professional console-based Point of Sale (POS) and Restaurant Billing System developed in pure C.

---
start in console- cd "c:\projects\Restaurant Billing System"
.\food_corner.exe
## 📋 Table of Contents

1. [Project Overview](#-project-overview)
2. [Project Objectives](#-project-objectives)
3. [Key Features](#-key-features)
4. [Predefined Food Menu](#-predefined-food-menu)
5. [C Programming Concepts Demonstrated](#-c-programming-concepts-demonstrated)
6. [Architecture & Project Structure](#-architecture--project-structure)
7. [Installation & Requirements](#-installation--requirements)
8. [Compilation & Execution](#-compilation--execution)
9. [Example Operational Workflow](#-example-operational-workflow)
10. [Sample Customer Receipt](#-sample-customer-receipt)
11. [Session Sales Report](#-session-sales-report)
12. [Four-Member Team Division](#-four-member-team-division)
13. [Limitations & Future Improvements](#-limitations--future-improvements)
14. [Academic Declaration](#-academic-declaration)

---

## 🍽️ Project Overview

**Food Corner – Restaurant Billing System** is an interactive, console-based desktop POS application developed for university computer science and engineering coursework. It replicates the day-to-day point-of-sale operations of a real-world restaurant: allowing cashiers to browse the food menu, create custom customer orders, update and remove items, calculate subtotals with government VAT (5%) and promotional discounts (10%), accept multiple simulated payment methods, generate formatted customer receipts saved to `.txt` files, and track real-time sales performance.

### ⚠️ Technical Architecture Notice
- **Pure C Language:** Built strictly with standard C11. No Python, Java, PHP, JavaScript, HTML, CSS, or shell scripts are used.
- **No External Database / Backend:** All runtime data is managed locally through C `struct`s, pointers, and memory arrays.
- **Physical Text Archiving:** Customer invoices are saved permanently into individual `.txt` files in the `receipts/` directory using C standard file I/O (`fopen`, `fprintf`, `fclose`).
- **Session-Based Analytics:** Sales reporting is kept in-memory for the running application session and intentionally resets when the application terminates.

---

## 🎯 Project Objectives

- Simulate end-to-end POS workflow of a fast-casual dining restaurant.
- Eliminate application crashes through defensive, bounded input parsing.
- Enforce strict commercial business rules (VAT, threshold discounts, change calculation).
- Demonstrate professional modular C software engineering across a 4-member student team.
- Provide full cross-platform compatibility for Windows (MinGW/GCC) and Linux/macOS.

---

## ✨ Key Features

- **Professional Terminal Interface:** Clean ASCII banners, alignment grids, formatted tables, and user prompts.
- **15-Item Categorized Food Catalog:** Burgers, Sandwiches, Main Courses, Snacks, and Beverages.
- **Search Capability:** Instant lookup of food item details by unique numeric ID.
- **Dynamic Order Management:**
  - Auto-generated session Order IDs (`#1001`, `#1002`, ...).
  - Duplicate item protection: automatically updates quantities instead of repeating line items.
  - In-place quantity editing and line item removal with array compaction.
  - Guard against empty orders proceeding to checkout.
- **Automated Financial Engine:**
  - **Subtotal:** Sum of all item line totals.
  - **5% Government VAT:** `Subtotal × 0.05`.
  - **10% Promotional Discount:** Applied automatically when subtotal reaches or exceeds `1000.00 BDT`.
  - **Final Bill:** `Subtotal + VAT - Discount` (guaranteed non-negative).
- **Multi-Method Simulated Payment:**
  - **Cash:** Validates tendered amount $\ge$ final bill; reports exact shortfall if insufficient; calculates change.
  - **Card:** Safe POS terminal tap simulation for Visa, MasterCard, and Amex.
  - **Mobile Banking:** Simulated bKash, Nagad, and Rocket payments with unique generated Transaction IDs.
- **Dual Receipt Output:** Instant formatted terminal preview + automated `.txt` file export (`receipts/receipt_<id>.txt`).
- **Session Sales Performance Dashboard:** Completed order count, units sold, gross VAT, discounts granted, net revenue, and Average Order Value (AOV).

---

## 📜 Predefined Food Menu

Currency: **Bangladeshi Taka (BDT / ৳)**

| ID | Food Name | Category | Price (BDT) |
|:--:|:----------|:---------|------------:|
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

*Special Offer: 10% Discount on orders of 1000.00 BDT or more! All prices are subject to 5% VAT.*

---

## 💡 C Programming Concepts Demonstrated

| Concept | Implementation in Food Corner |
|:---|:---|
| **Variables & Types** | `int`, `double` for currency, `char` buffers, `bool` flags, `size_t` |
| **Structures (`struct`)** | `FoodItem`, `OrderItem`, `Order`, `SalesReport` |
| **Pointers & Memory** | Passing structure pointers (`Order *order`) for efficient, in-place updates |
| **Arrays** | Static menu catalog array, order items array, string character arrays |
| **Control Flow** | Nested `if-else`, `switch-case` menu dispatchers, `for` and `while` validation loops |
| **String Handling** | `fgets()`, `strtol()`, `strtod()`, `snprintf()`, `strncpy()`, `strstr()`, `strlen()` |
| **File Handling** | `fopen()`, `fprintf()`, `fclose()` for `.txt` receipt archiving |
| **Date & Time** | `time()`, `localtime()`, `strftime()` via `<time.h>` |
| **Preprocessor** | Header guards (`#ifndef`), `#define` constants, cross-platform macros |
| **Defensive I/O** | Buffer flushing, trailing newline removal, zero-division guarding |

---

## 📂 Architecture & Project Structure

```
Food-Corner/
│
├── src/                          # C Source Implementation Files
│   ├── main.c                    # Program entry point & dashboard loop
│   ├── menu.c                    # UI banners, menu navigation & input utils
│   ├── food.c                    # 15-item catalog & search implementation
│   ├── order.c                   # Order creation, modification & summary
│   ├── billing.c                 # Subtotal, VAT & discount calculations
│   ├── payment.c                 # Cash change & Card/Mobile simulations
│   ├── receipt.c                 # Terminal formatting & TXT file output
│   └── report.c                  # Cumulative session sales analytics
│
├── include/                      # C Header Files (.h)
│   ├── common.h                  # Shared structures, constants & utilities
│   ├── menu.h                    # Dashboard UI prototypes
│   ├── food.h                    # Food catalog prototypes
│   ├── order.h                   # Order management prototypes
│   ├── billing.h                 # Billing engine prototypes
│   ├── payment.h                 # Payment handler prototypes
│   ├── receipt.h                 # Receipt generation prototypes
│   └── report.h                  # Sales analytics prototypes
│
├── receipts/                     # Generated Customer Receipt Text Files (.txt)
│   ├── receipt_1001.txt          # Sample generated receipt #1001
│   ├── receipt_1002.txt          # Sample generated receipt #1002
│   └── receipt_1003.txt          # Sample generated receipt #1003
│
├── docs/                         # Detailed Academic Documentation
│   ├── project_overview.md       # Project scope, requirements & metadata
│   ├── system_workflow.md        # Architecture, diagrams & state flow
│   └── team_responsibilities.md  # 4-Member work breakdown & viva defense
│
├── presentation/                 # Presentation Materials
│   └── presentation_guide.md     # 12-Slide deck outline & speaker notes
│
├── Makefile                      # Cross-platform GCC build configuration
├── .gitignore                    # Git tracking ignore rules
└── README.md                     # Comprehensive project documentation
```

---

## 🛠️ Installation & Requirements

### System Requirements
- **Operating System:** Windows 7/8/10/11, Ubuntu/Debian/Linux, or macOS.
- **C Compiler:** GCC (MinGW for Windows, native GCC for Linux/macOS) supporting C11 standard.
- **Build Tool:** GNU `make` (optional, direct GCC commands work out of the box).
- **RAM / Storage:** < 10 MB.

---

## ⚙️ Compilation & Execution

### Option 1: Direct GCC Command (Recommended)

Open a terminal or PowerShell in the project root directory and run:

```bash
gcc -std=c11 -Wall -Wextra -pedantic src/*.c -Iinclude -o food_corner.exe
```

*On Linux / macOS:*
```bash
gcc -std=c11 -Wall -Wextra -pedantic src/*.c -Iinclude -o food_corner
```

### Option 2: Using Makefile

```bash
# Build the application
make

# Build and execute directly
make run

# Clean build artifacts
make clean
```

### Running the Application

```bash
# Windows
.\food_corner.exe

# Linux / macOS
./food_corner
```

---

## 🔄 Example Operational Workflow

```
[Main Menu] -> Choose [2] Create New Order
      │
      ├──> Order #1001 Started
      ├──> Action [1] Add Food Item -> ID 1 (Chicken Burger), Qty 3
      ├──> Action [1] Add Food Item -> ID 6 (Chicken Pizza), Qty 2
      ├──> Action [4] View Order Summary -> Subtotal: 1850.00 BDT
      ├──> Action [6] Confirm Order & Proceed to Billing -> (Y)
      │
[Billing Engine]
      ├──> Subtotal:              1850.00 BDT
      ├──> VAT (5%):              + 92.50 BDT
      ├──> Discount (10% Promo):  - 185.00 BDT  [Subtotal >= 1000 BDT]
      └──> Final Bill:            1757.50 BDT
      │
[Payment Gateway]
      ├──> Choose [1] Cash Payment
      ├──> Tendered: 2000.00 BDT
      └──> Change:   242.50 BDT
      │
[Output & Analytics]
      ├──> Render formatted receipt on terminal
      ├──> Save to receipts/receipt_1001.txt
      └──> Accumulate into session sales performance report
```

---

## 🧾 Sample Customer Receipt

Generated file: `receipts/receipt_1001.txt`

```text
==============================================================
                  FOOD CORNER
               Your Food, Our Passion!
             Dhanmondi, Dhaka, Bangladesh
--------------------------------------------------------------
 OFFICIAL CUSTOMER RECEIPT / TAX INVOICE
 Order ID:      #1001
 Date & Time:   2026-11-25 00:44:28
 Payment Mode:  Cash
--------------------------------------------------------------
 Item Description           Qty   Price(BDT)      Total(BDT)
--------------------------------------------------------------
 Chicken Burger               3       250.00          750.00
 Chicken Pizza                2       550.00         1100.00
--------------------------------------------------------------
 Subtotal:                                         1850.00 BDT
 VAT (5%):                                   +        92.50 BDT
 Discount (10% Promo):                       -       185.00 BDT
==============================================================
 NET AMOUNT PAID:                                  1757.50 BDT
==============================================================
 Cash Tendered:                                    2000.00 BDT
 Change Returned:                                   242.50 BDT
--------------------------------------------------------------

             Thank you for dining with us!
           We look forward to serving you again!
==============================================================
```

---

## 📊 Session Sales Report

Access from Main Menu -> Option [3]:

```text
====================================================================
  SESSION SALES & PERFORMANCE REPORT                              
====================================================================
 Session Status: Active
 Report Generated At: 2026-11-25 00:44:28

+---------------------------------------+--------------------+
| Metric Name                           | Value              |
+---------------------------------------+--------------------+
| Total Completed Orders                |              3     |
| Total Individual Food Items Sold      |             11     |
| Total Gross VAT Collected (5%)        |      169.50 BDT    |
| Total Promotional Discounts Granted   |      295.00 BDT    |
| Total Net Revenue Collected           |     3264.50 BDT    |
| Average Order Value (AOV)             |     1088.17 BDT    |
+---------------------------------------+--------------------+

+-----------------------+--------------+---------------------+
| Payment Method        | Orders Count | Total Revenue       |
+-----------------------+--------------+---------------------+
| Cash Payments         |            1 |     1757.50 BDT     |
| Card Payments         |            1 |      462.00 BDT     |
| Mobile Banking        |            1 |     1045.00 BDT     |
+-----------------------+--------------+---------------------+

 [IMPORTANT NOTE FOR EVALUATION]
 This sales summary is tracked locally in-memory for the active session.
 Because no external database is used (as per project specifications),
 this summary resets whenever the application closes.
```

---

## 👥 Four-Member Team Division

| Role | Member | Assigned Files | Functional Responsibilities |
|:---|:---|:---|:---|
| **Member 1** | Team Lead | `main.c`, `menu.c`, `menu.h`, `food.c`, `food.h`, `common.h` | System coordination, UI dashboard banners, defensive input parser (`getSafeInt`, `getSafeDouble`), 15-item catalog and lookup search. |
| **Member 2** | Developer | `order.c`, `order.h` | Order structure, adding items with duplicate auto-merge, quantity modification, item removal with array compaction, order review. |
| **Member 3** | Developer | `billing.c`, `billing.h`, `payment.c`, `payment.h` | Subtotal sum, 5% VAT, 10% promotional discount rules, Cash tender validation and change, Card and Mobile Banking simulations. |
| **Member 4** | Developer | `receipt.c`, `receipt.h`, `report.c`, `report.h` | Terminal receipt rendering, C file handling (`fopen`/`fprintf`/`fclose`), `receipts/` directory management, cumulative session analytics. |

*Detailed breakdown, code defense guide, and examiner viva Q&A can be found in [docs/team_responsibilities.md](file:///c:/projects/Restaurant%20Billing%20System/docs/team_responsibilities.md).*

---

## ⚠️ Limitations & Future Improvements

### Current Limitations
1. **In-Memory Analytics:** Sales metrics reset upon software termination due to the absence of a permanent database.
2. **Single Terminal:** Designed for single-cashier local execution.
3. **Console Interface:** Text-based terminal layout rather than a native graphical GUI.

### Future Improvements
1. **Binary Storage:** Use C binary streams (`fwrite`/`fread`) to persist cumulative sales across application restarts.
2. **Role-Based Login:** Admin and Cashier accounts with credential protection.
3. **Table Management:** Support for dine-in table reservations and room management.
4. **Thermal Printer Integration:** Direct output to standard ESC/POS USB/Network receipt printers.

---

## 🎓 Academic Declaration

This project was conceived, designed, and implemented as a 4-member group project for the undergraduate **Structured Programming Language (C Programming)** course in Computer Science & Engineering (CSE). All source code complies with academic integrity guidelines, adheres to ISO C11 standards, and is organized for university presentation and viva defense.
