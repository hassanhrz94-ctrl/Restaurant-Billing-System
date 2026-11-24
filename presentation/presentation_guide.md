# FOOD CORNER – PRESENTATION DECK & DEFENSE GUIDE
## 12-Slide Outline, Speaker Scripts & Examiner Q&A

---

### Slide 1: Title Slide
- **Title:** FOOD CORNER – Restaurant Billing System
- **Subtitle:** Console-Based Point of Sale (POS) Application in C
- **Course:** Structured Programming Language / CSE Group Project
- **Team:** 4 Members (Member 1, Member 2, Member 3, Member 4)
- **Tagline:** *"Your Food, Our Passion!"*
- **Speaker:** Member 1

---

### Slide 2: Project Background & Objectives
- **Context:** Local restaurant POS simulation designed for desktop terminal environments.
- **Core Objectives:**
  - Automate customer ordering and cashier checkout.
  - Transparent billing calculations: 5% VAT, 10% promotional discounts.
  - Multi-channel simulated payment processing (Cash, Card, Mobile Banking).
  - Physical text receipt generation (`receipts/receipt_<id>.txt`).
  - Session-based sales and revenue performance metrics.
- **Technical Restrictions:** 100% pure C (C11), zero external DBs, zero APIs, pure file handling and structures.
- **Speaker:** Member 1

---

### Slide 3: System Architecture & Modular Design
- **Architecture Diagram:**
  - `main.c` (Application Coordinator)
  - `menu.c` / `menu.h` (UI & Dashboard)
  - `food.c` / `food.h` (15-Item Catalog)
  - `order.c` / `order.h` (Cart Lifecycle)
  - `billing.c` / `billing.h` (Financial Calculations)
  - `payment.c` / `payment.h` (Payment Gateway Simulation)
  - `receipt.c` / `receipt.h` (Receipt Rendering & File I/O)
  - `report.c` / `report.h` (Session Sales Analytics)
  - `common.h` (Shared Structs & Constants)
- **Speaker:** Member 1

---

### Slide 4: Food Catalog & Predefined Menu
- **Menu Items:** Exactly 15 items spanning Burgers, Sandwiches, Main Courses, Snacks, and Beverages.
- **Storage:** Predefined static array of `FoodItem` structures.
- **Features:** Lookup by ID, formatted tabular display, category separation.
- **Speaker:** Member 1

---

### Slide 5: Order Management Lifecycle
- **Order Structure:** `Order` containing array of `OrderItem` structs (up to 50 items).
- **Core Capabilities:**
  - Auto-generated session order IDs (#1001, #1002, ...).
  - Duplicate detection: existing item quantities are incremented automatically.
  - Dynamic quantity updates.
  - Item removal with left-shift array compaction.
  - Empty-order guard: Cashier cannot proceed to checkout without items.
- **Speaker:** Member 2

---

### Slide 6: Defensive Input Validation & Memory Safety
- **Why Traditional Input Crashes:** `scanf()` leaves newlines in stdin; invalid strings cause infinite loops; `gets()` causes buffer overflows.
- **Our Solution:**
  - `readSafeLine()`: Bounded input using `fgets()`, strips trailing `\r` and `\n`, flushes extra characters.
  - `getSafeInt()` & `getSafeDouble()`: Strict string-to-number conversion via `strtol()` / `strtod()`, full boundary checks.
  - Safe string copy: `snprintf()` and `strncpy()` with explicit null termination.
- **Speaker:** Member 2

---

### Slide 7: Billing Engine & Financial Rules
- **Subtotal:** Sum of $(\text{Item Price} \times \text{Quantity})$.
- **5% Government VAT:** $\text{Subtotal} \times 0.05$.
- **10% Promotional Discount:** Applied automatically when $\text{Subtotal} \ge 1000.00$ BDT.
- **Final Bill:** $\text{Subtotal} + \text{VAT} - \text{Discount}$.
- **Data Types:** All financial arithmetic performed using `double` for precision.
- **Speaker:** Member 3

---

### Slide 8: Multi-Channel Payment Simulation
- **Supported Methods:**
  1. **Cash:** Asks for cash tendered; rejects insufficient cash with shortfall feedback; computes exact change.
  2. **Card:** Simulated terminal tap with Visa, MasterCard, and Amex support.
  3. **Mobile Banking:** Simulated bKash, Nagad, and Rocket payments with generated Transaction IDs.
- **Academic Safety:** No real card numbers, passwords, or PINs are collected.
- **Speaker:** Member 3

---

### Slide 9: Customer Receipt Generation & File I/O
- **Dual Output:**
  1. Clean formatted terminal receipt.
  2. Permanent file archive: `receipts/receipt_<orderId>.txt`.
- **C File Handling:** `fopen()`, `fprintf()`, `fclose()`.
- **Directory Protection:** `ensureDirectoryExists("receipts")` auto-creates target folder.
- **Speaker:** Member 4

---

### Slide 10: Cumulative Session Sales Analytics
- **Metrics Tracked:**
  - Total completed orders.
  - Total food units sold.
  - Total gross VAT collected.
  - Total promotional discounts granted.
  - Total net revenue.
  - Payment method breakdown (Cash vs. Card vs. Mobile).
  - Average Order Value (AOV).
- **Evaluation Note:** In-memory session tracking intentionally resets when application closes.
- **Speaker:** Member 4

---

### Slide 11: Compilation, Verification & Testing Results
- **GCC Compilation:** `gcc -std=c11 -Wall -Wextra -pedantic src/*.c -Iinclude -o food_corner.exe` (0 warnings, 0 errors).
- **Test Scenarios Passed:**
  - Empty order rejection.
  - Invalid food ID rejection.
  - Invalid quantity rejection.
  - Existing item quantity increment.
  - Dynamic quantity updating & item deletion.
  - Insufficient cash rejection.
  - 10% discount eligibility verification.
  - Multi-order session accumulation & accurate sales report.
- **Speaker:** Member 4

---

### Slide 12: Conclusion & Q&A
- **Summary:** Complete, functional, robust POS system built with structured C programming.
- **Learning Outcomes:** Modular architecture, memory safety, pointer mechanics, C file handling.
- **Floor Open for Questions!**
- **Speaker:** All Team Members
