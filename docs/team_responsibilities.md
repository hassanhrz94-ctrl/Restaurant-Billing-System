# FOOD CORNER – 4-MEMBER TEAM RESPONSIBILITIES
## Academic Work Breakdown, Module Ownership & Defense Guide

---

### 1. Overview & Team Structure

This project has been modularized to ensure an equal and clear distribution of responsibilities across a 4-member student team. Each member is assigned dedicated `.c` and `.h` files, distinct feature ownership, and specific concepts to explain during the academic defense.

```
+-----------------------------------------------------------------------------+
|                               FOOD CORNER POS                               |
+----------------------+----------------------+-------------------------------+
| Team Member          | Assigned Files       | Primary Functional Ownership  |
+----------------------+----------------------+-------------------------------+
| MEMBER 1             | main.c, menu.c,      | Dashboard, Navigation,        |
|                      | menu.h, food.c,      | Food Catalog & Menu Display   |
|                      | food.h, common.h     |                               |
+----------------------+----------------------+-------------------------------+
| MEMBER 2             | order.c, order.h     | Order Lifecycle, Item Adding, |
|                      |                      | Updating, Deleting & Summary  |
+----------------------+----------------------+-------------------------------+
| MEMBER 3             | billing.c, billing.h,| Subtotal, 5% VAT, 10% Discount|
|                      | payment.c, payment.h | Cash Change, Card/Mobile POS  |
+----------------------+----------------------+-------------------------------+
| MEMBER 4             | receipt.c, receipt.h,| Receipt Generation, TXT File  |
|                      | report.c, report.h   | Archiving & Session Analytics |
+----------------------+----------------------+-------------------------------+
```

---

### 2. Detailed Member Work Breakdown

#### MEMBER 1: Main Menu, Dashboard & Food Catalog Management
- **Source Files:** `src/main.c`, `src/menu.c`, `src/food.c`
- **Header Files:** `include/menu.h`, `include/food.h`, `include/common.h`
- **Core Responsibilities:**
  1. Implemented program entry point and central coordinator loop in `main.c`.
  2. Designed terminal UI banners, welcome splash screen, and main navigation dashboard in `menu.c`.
  3. Engineered defensive input validation helpers: `getSafeInt()`, `getSafeDouble()`, and `readSafeLine()` to eliminate crashes from invalid characters.
  4. Created the predefined 15-item food catalog stored in a static array of `FoodItem` structures in `food.c`.
  5. Implemented food item lookup by unique ID and the interactive search UI (`searchFoodItemUI()`).
  6. Implemented cross-platform directory creation helper (`ensureDirectoryExists()`).
- **Key Concepts to Defend:**
  - Structure definitions (`typedef struct`).
  - Preprocessor header guards (`#ifndef`, `#define`, `#endif`).
  - String tokenization, array indexing, and numeric parsing with `strtol()` / `strtod()`.
  - Defensive loop-based input validation.

#### MEMBER 2: Order Management & Cart Manipulation
- **Source Files:** `src/order.c`
- **Header Files:** `include/order.h`
- **Core Responsibilities:**
  1. Built the order initialization routine `initOrder()`, auto-generating session order IDs and timestamps.
  2. Implemented `findOrderItemIndex()` to look up whether an item is already present in the active order.
  3. Developed `addFoodToOrder()` with duplicate detection (increments quantity of existing items instead of adding duplicate rows).
  4. Created `updateOrderItemQuantity()` to allow cashiers to modify quantities dynamically.
  5. Built `removeOrderItem()` with array compaction (left-shifting subsequent elements to prevent empty slots).
  6. Implemented `displayOrderSummary()` to show running subtotals and line totals.
  7. Orchestrated the cashier interactive order creation workflow (`runOrderCreationWorkflow()`), ensuring empty orders cannot proceed to billing.
- **Key Concepts to Defend:**
  - Array compaction algorithm (shifting elements left after deletion).
  - Pointers to structures (`Order *order`) and arrow operator (`->`).
  - State validation (preventing empty orders and zero/negative quantities).
  - Array capacity boundary checking (`MAX_ORDER_ITEMS = 50`).

#### MEMBER 3: Billing Engine & Multi-Channel Payment Simulation
- **Source Files:** `src/billing.c`, `src/payment.c`
- **Header Files:** `include/billing.h`, `include/payment.h`
- **Core Responsibilities:**
  1. Designed the financial calculation engine in `calculateOrderBilling()`.
  2. Implemented subtotal calculation by summing line item totals.
  3. Implemented 5% government VAT calculation (`VAT_RATE = 0.05`).
  4. Implemented 10% promotional discount calculation (`DISCOUNT_RATE = 0.10`) for orders with subtotal $\ge 1000.00$ BDT (`DISCOUNT_THRESHOLD = 1000.00`).
  5. Ensured non-negative final bill calculation (`finalAmount = Subtotal + VAT - Discount`).
  6. Implemented Cash payment processing with insufficient cash detection and accurate change calculation.
  7. Implemented Card and Mobile Banking (bKash/Nagad/Rocket) payment simulations with transaction IDs.
  8. Created `displayBillingBreakdown()` for transparent financial review before checkout.
- **Key Concepts to Defend:**
  - Floating-point arithmetic and precision using `double`.
  - Conditional discount evaluation.
  - While loops for cash re-entry when tendered amount is insufficient.
  - Clean separation between billing calculation and payment execution.

#### MEMBER 4: Customer Receipt Generation, File I/O & Sales Analytics
- **Source Files:** `src/receipt.c`, `src/report.c`
- **Header Files:** `include/receipt.h`, `include/report.h`
- **Core Responsibilities:**
  1. Formatted and rendered professional ASCII tax receipts in the terminal (`printTerminalReceipt()`).
  2. Implemented file handling in `saveReceiptToFile()` to archive each order as `receipts/receipt_<id>.txt` using `fopen()`, `fprintf()`, and `fclose()`.
  3. Included robust file creation error checking.
  4. Created the session sales tracking module in `report.c` using a static `SalesReport` accumulator.
  5. Built `recordCompletedOrder()` to accumulate orders, units sold, gross VAT, discounts, and payment method breakdowns.
  6. Computed the Average Order Value (AOV) with division-by-zero protection.
  7. Formatted and rendered the cumulative session performance report (`displaySalesReport()`).
- **Key Concepts to Defend:**
  - Standard C File I/O operations (`fopen`, `"w"` mode, `fprintf`, `fclose`).
  - File pointer null checks to prevent crashes.
  - Cumulative metrics tracking without external databases.
  - Safe division guarding when `totalOrders == 0`.

---

### 3. University Viva & Presentation Defense Guide

#### Common Questions for All Members:
- **Q1: Why did your team use multiple `.c` and `.h` files instead of placing everything in `main.c`?**
  *Answer:* Modular programming promotes separation of concerns, improves code maintainability, allows simultaneous team collaboration, and adheres to professional software engineering standards.

- **Q2: Why did you use `fgets()` instead of `scanf()` or `gets()`?**
  *Answer:* `gets()` does not perform bounds checking and is deprecated due to severe buffer overflow vulnerabilities. `scanf()` with `%d` leaves newline characters in the input buffer and enters an infinite loop when non-numeric characters are entered. `fgets()` with `strtol()` provides safe, bounded input reading and clean input flushing.

- **Q3: How is data stored since there is no database?**
  *Answer:* Application data is maintained in-memory using C structures and fixed-size arrays during runtime. Completed orders are permanently archived into human-readable text files in the `receipts/` directory.

#### Specific Member Questions:
- **For Member 1:** *Explain how `getSafeInt()` works and how it handles characters like "abc"?*
  *Answer:* It reads the input into a string buffer with `fgets()`, then parses it with `strtol()`. `strtol()` sets `endPtr` to the first invalid character. If `endPtr == buffer` or `*endPtr != '\0'`, it detects invalid non-numeric input, prints an error message, and safely prompts the user again.

- **For Member 2:** *What happens when a customer orders an item that was already added earlier?*
  *Answer:* `findOrderItemIndex()` checks if the food ID already exists in the active order. If found, `addFoodToOrder()` updates the existing item's quantity and total rather than adding duplicate rows, keeping the receipt clean.

- **For Member 3:** *How is the discount calculated?*
  *Answer:* `calculateOrderBilling()` compares the order subtotal against `DISCOUNT_THRESHOLD` (1000.00 BDT). If $\text{subtotal} \ge 1000.00$, it grants a $10\%$ discount (`subtotal * 0.10`); otherwise discount is set to $0.00$.

- **For Member 4:** *What happens if the `receipts/` directory does not exist when saving a receipt?*
  *Answer:* Before calling `fopen()`, `ensureDirectoryExists("receipts")` invokes `_mkdir()` on Windows (or `mkdir()` on Unix) to create the folder automatically, preventing file-open failures.
