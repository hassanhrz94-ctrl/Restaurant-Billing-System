# FOOD CORNER – SYSTEM WORKFLOW & ARCHITECTURE
## End-to-End Operational Lifecycle & Data Flow

---

### 1. High-Level System Architecture

The Food Corner Restaurant Billing System is structured into modular layers adhering to separation of concerns:

```mermaid
flowchart TD
    Main[main.c - Application Controller] --> Menu[menu.c - Welcome & Navigation]
    Main --> Food[food.c - 15-Item Catalog & Lookup]
    Main --> Order[order.c - Order Lifecycle Management]
    Order --> Billing[billing.c - VAT & Discount Engine]
    Billing --> Payment[payment.c - Cash / Card / Mobile Simulation]
    Payment --> Receipt[receipt.c - Console & File Receipts]
    Payment --> Report[report.c - Cumulative Session Analytics]
```

---

### 2. Cashier Operational Workflow

The step-by-step cashier journey covers all daily operations from boot to checkout:

```mermaid
flowchart TD
    Start([Launch food_corner.exe]) --> Init[Initialize Menu, Analytics, receipts/ Folder]
    Init --> Welcome[Display Welcome Banner]
    Welcome --> Dash{Main Dashboard}
    
    Dash -->|Choice 1| ViewMenu[View 15-Item Menu / Search by ID]
    ViewMenu --> Dash
    
    Dash -->|Choice 2| OrderFlow[Start Customer Order #ID]
    OrderFlow --> AddItems[Add Food Items with Quantities]
    AddItems --> Modify{Adjust Order?}
    Modify -->|Update Qty| UpdateItem[Modify Item Quantity]
    Modify -->|Remove| RemoveItem[Remove Item from Order]
    Modify -->|Add More| AddItems
    Modify -->|Review| OrderSummary[Display Order Table]
    
    UpdateItem --> Modify
    RemoveItem --> Modify
    OrderSummary --> Modify
    
    Modify -->|Cancel Order| CancelOrder[Abort Order & Return]
    CancelOrder --> Dash
    
    Modify -->|Confirm Order| BillCalc[Calculate Subtotal, 5% VAT, 10% Discount]
    BillCalc --> PayChoice{Select Payment}
    
    PayChoice -->|Cash| CashPay[Input Cash & Calculate Change]
    PayChoice -->|Card| CardPay[Simulate POS Terminal Tap]
    PayChoice -->|Mobile| MobilePay[Simulate bKash / Nagad / Rocket]
    PayChoice -->|Abort| AbortPay[Cancel Payment]
    
    AbortPay --> Dash
    CashPay --> PaySuccess[Mark Order as Paid]
    CardPay --> PaySuccess
    MobilePay --> PaySuccess
    
    PaySuccess --> GenReceipt[Print Console Receipt]
    GenReceipt --> SaveTXT[Save to receipts/receipt_ID.txt]
    SaveTXT --> UpdateReport[Accumulate into Session Sales Report]
    UpdateReport --> IncrementID[Increment Session Order ID]
    IncrementID --> Dash
    
    Dash -->|Choice 3| ViewReport[Display Session Sales & Performance Report]
    ViewReport --> Dash
    
    Dash -->|Choice 4| ExitPrompt{Confirm Exit?}
    ExitPrompt -->|Yes| End([Shutdown with Appreciation Banner])
    ExitPrompt -->|No| Dash
```

---

### 3. Detailed Subsystem Interactions

#### A. Order Creation & Item Deduping
When a cashier selects an item:
1. `getFoodItemById(foodId)` validates that the item is present in the predefined catalog (IDs 1–15).
2. `findOrderItemIndex(order, foodId)` scans existing lines:
   - **Found:** The existing line item's `quantity` is incremented, and `itemTotal` is recomputed in place without creating a duplicate row.
   - **Not Found:** A new slot in `order->items[]` is populated, and `order->itemCount` is incremented.
3. The cashier cannot proceed to billing if `order->itemCount == 0`.

#### B. Billing & Discount Logic
The billing module calculates financial figures using double-precision floating-point arithmetic:
- **Subtotal:** Sum of all `itemTotal` fields.
- **VAT:** Fixed at `5%` (`subtotal * 0.05`).
- **Discount:** If `subtotal >= 1000.00 BDT`, a `10%` discount is applied (`subtotal * 0.10`); otherwise `0.00 BDT`.
- **Net Bill:** `Subtotal + VAT - Discount`. Clamped to `0.00` if negative.

#### C. Payment Validation Engine
- **Cash Payments:** Cash received is compared against the final bill. If `received < finalAmount`, the transaction is rejected with the exact shortfall displayed, prompting the cashier to re-enter a valid amount or abort. Once sufficient cash is tendered, `change = received - finalAmount` is computed.
- **Card & Mobile Banking:** Safely simulated with descriptive feedback without requesting sensitive PINs or passwords.

#### D. File I/O Receipt Archival
Upon successful payment:
1. `ensureDirectoryExists("receipts")` creates the directory if missing.
2. `saveReceiptToFile()` opens `receipts/receipt_<orderId>.txt` in write mode (`"w"`).
3. The receipt includes the restaurant header, timestamp, ordered items, subtotal, VAT, discount, final amount, payment mode, cash received, change, and thank-you footer.
4. The stream is closed safely using `fclose()`.

#### E. Cumulative Sales Analytics
`recordCompletedOrder()` accumulates metrics into `g_sessionReport`:
- Increments `totalOrders`.
- Sums `totalItemsSold` across all line items.
- Accumulates `totalRevenue`, `totalVat`, and `totalDiscount`.
- Tracks method-specific counts and revenue for Cash, Card, and Mobile Banking.
- Computes Average Order Value (AOV): $\text{AOV} = \frac{\text{Total Revenue}}{\text{Total Orders}}$.
