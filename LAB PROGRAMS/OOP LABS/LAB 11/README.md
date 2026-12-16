# Lab 11 — Inheritance, Polymorphism and Virtual Base Classes

**Course:** CS-21005 — Object-Oriented Programming  
**Department:** CSE, NIT Silchar  
**Semester:** 3rd | **Section:** A  
**Lab date:** 12 November 2026  
**Language:** C++17

Each question is implemented in a separate source file. Every file has its own `main()`, so compile and run the questions separately.

## Program index

| Q | File | Main concepts |
|---|---|---|
| 1 | `Q1_product_discount.cpp` | Single inheritance, validation and discount calculations |
| 2 | `Q2_student_scholarship.cpp` | Single inheritance and CGPA slabs |
| 3 | `Q3_student_result_multilevel.cpp` | Multilevel inheritance, pass/fail and grading |
| 4 | `Q4_order_payment_invoice.cpp` | Multiple inheritance and conditional discount |
| 5 | `Q5_electricity_bill.cpp` | Multiple inheritance and slab-wise billing |
| 6 | `Q6_vehicle_rental_polymorphism.cpp` | Hierarchical inheritance, pure virtual functions and runtime polymorphism |
| 7 | `Q7_employee_income_tax.cpp` | Single inheritance and progressive tax |
| 8 | `Q8_academic_performance_virtual.cpp` | Diamond inheritance and virtual base class |
| 9 | `Q9_food_delivery.cpp` | Hierarchical/multilevel inheritance and overriding |

## Compile and run

```bash
g++ -std=c++17 Q1_product_discount.cpp -o q1 && ./q1
g++ -std=c++17 Q2_student_scholarship.cpp -o q2 && ./q2
g++ -std=c++17 Q3_student_result_multilevel.cpp -o q3 && ./q3
g++ -std=c++17 Q4_order_payment_invoice.cpp -o q4 && ./q4
g++ -std=c++17 Q5_electricity_bill.cpp -o q5 && ./q5
g++ -std=c++17 Q6_vehicle_rental_polymorphism.cpp -o q6 && ./q6
g++ -std=c++17 Q7_employee_income_tax.cpp -o q7 && ./q7
g++ -std=c++17 Q8_academic_performance_virtual.cpp -o q8 && ./q8
g++ -std=c++17 Q9_food_delivery.cpp -o q9 && ./q9
```

---

## Q1. Online Shopping and Discount System

**Inheritance:** `DiscountedProduct : public Product` (single inheritance).

The base class stores product ID, name, unit price and quantity. The derived class adds the discount percentage.

```text
Total price      = Unit price × Quantity
Discount amount  = Total price × Discount percentage / 100
Final payable    = Total price − Discount amount
```

Negative price/quantity and discount outside 0–100 are rejected. Zero quantity and zero discount are valid.

**Example:** Rs. 500 × 3 = Rs. 1,500. A 10% discount is Rs. 150, so payable = Rs. 1,350.  
**Complexity:** O(1) time, O(1) space.

## Q2. University Student Scholarship System

**Inheritance:** `ScholarshipStudent : public Student`.

| CGPA | Scholarship |
|---|---:|
| 9.0–10.0 | 100% |
| 8.0–below 9.0 | 50% |
| 7.0–below 8.0 | 25% |
| Below 7.0 | 0% |

```text
Scholarship amount = Tuition fee × Rate / 100
Remaining fee      = Tuition fee − Scholarship amount
```

CGPA must be in 0–10 and tuition fee cannot be negative. The boundary values 7.0, 8.0 and 9.0 enter the higher scholarship band shown above.  
**Complexity:** O(1).

## Q3. Online Examination Result Processing

**Inheritance:** `Student → Examination → Result` (multilevel).

The program stores five marks, each in 0–100.

```text
Total      = Sum of five marks
Percentage = Total / 5
```

The student must score at least 40 in **every subject**. If any subject is below 40, status is FAIL and grade is F regardless of the overall percentage.

| Percentage | Grade |
|---|---|
| 90–100 | A+ |
| 80–below 90 | A |
| 70–below 80 | B |
| 60–below 70 | C |
| 40–below 60 | D |
| Below 40 | F |

**Example:** 90, 85, 70, 35, 95 gives 75% overall but grade F and FAIL because one subject is below 40.  
**Complexity:** O(5) = O(1).

## Q4. E-Commerce Order and Payment Processing

**Inheritance:** `Invoice : public Order, public Payment` (multiple).

A 5% discount applies only when payment mode is Prepaid **and** product amount is strictly greater than Rs. 5,000. COD does not receive this discount.

```text
Discount      = 5% of product amount, if eligible; otherwise 0
Final payable = Product amount − Discount + Delivery charge
```

Payment status is displayed as entered and is not automatically modified.  
**Complexity:** O(1).

## Q5. Smart Electricity Billing System

**Inheritance:** `ElectricityBill : public MeterReading, public Tariff` (multiple).

```text
Units = Current reading − Previous reading
```

Domestic tariff:

| Units | Rate |
|---|---:|
| First 100 | Rs. 3/unit |
| Next 100 | Rs. 5/unit |
| Above 200 | Rs. 8/unit |

A fixed meter charge of Rs. 50 is added. For completeness, the program also supports an `Other` category using a user-entered flat rate; the lab sheet only specifies slab rates for domestic consumers.

**Example:** 250 units costs (100×3) + (100×5) + (50×8) = Rs. 1,200; with meter charge, total = Rs. 1,250. Current reading cannot be lower than previous reading.  
**Complexity:** O(1).

## Q6. Vehicle Rental Management System

**Inheritance:** `Car`, `Bike`, `Bus` inherit from `Vehicle` (hierarchical).

`Vehicle::calculateRent()` is pure virtual, making Vehicle abstract. Derived rates are Car Rs. 2,000/day, Bike Rs. 500/day and Bus Rs. 5,000/day. Rentals longer than seven days receive 10% off the rental total; exactly seven days does not qualify.

The program stores `Vehicle*` pointers and invokes the overridden function through each base pointer. This is runtime polymorphism. The virtual destructor allows safe deletion through a base pointer.

**Complexity:** O(n) time and O(n) pointer storage for n rentals.

## Q7. Employee Income Tax Calculation

**Inheritance:** `IncomeTax : public Employee`.

The rates apply progressively, only to the income portion within each slab:

| Income portion | Rate |
|---|---:|
| Up to Rs. 4,00,000 | 0% |
| Rs. 4,00,001–8,00,000 | 5% |
| Rs. 8,00,001–12,00,000 | 10% |
| Rs. 12,00,001–16,00,000 | 15% |
| Rs. 16,00,001–20,00,000 | 20% |
| Rs. 20,00,001–24,00,000 | 25% |
| Above Rs. 24,00,000 | 30% |

**Example:** For Rs. 10,00,000: first Rs. 4,00,000 at 0% = 0; next Rs. 4,00,000 at 5% = Rs. 20,000; remaining Rs. 2,00,000 at 10% = Rs. 20,000. Total = **Rs. 40,000**.

Deductions, rebates, surcharge and cess are ignored as instructed. This is an academic slab exercise, not a complete real-world tax computation.  
**Complexity:** O(7) = O(1).

## Q8. University Academic Performance System

**Inheritance:** Academic and Sports inherit `virtual public Student`; Result inherits both.

```text
          Student
          /     \
     Academic   Sports
          \     /
           Result
```

Without virtual inheritance, Result would contain two Student subobjects—one along each path. Virtual inheritance makes both paths share one Student base subobject.

```text
Final score = 0.8 × Academic score + 0.2 × Sports score
```

Both input scores are validated in 0–100. Final score is out of 100.  
**Complexity:** O(1).

## Q9. Online Food Delivery System

**Inheritance structure:**

```text
             User
            /    \
      Customer  DeliveryPartner
          |
    PremiumCustomer
```

User stores ID, name and contact. Customer adds address and order amount. DeliveryPartner adds vehicle number and delivery earnings. PremiumCustomer overrides the delivery-charge function.

Standard delivery is Rs. 40. Premium delivery is free only for orders **above Rs. 499**; exactly Rs. 499 still incurs Rs. 40.

```text
Final amount = Food order amount + Delivery charge
```

The program includes an optional section to enter and display DeliveryPartner details.  
**Complexity:** O(1).

---

## Important viva questions

1. **Inheritance:** A mechanism through which a derived class acquires accessible members of a base class.
2. **Single inheritance:** One derived class inherits from one base class.
3. **Multilevel inheritance:** A derived class becomes the base of another class.
4. **Multiple inheritance:** One class inherits from multiple base classes.
5. **Hierarchical inheritance:** Several derived classes share one base class.
6. **Virtual function:** Supports runtime dispatch when overridden in a derived class.
7. **Pure virtual function:** Declared with `= 0`; makes its class abstract.
8. **Virtual destructor:** Ensures correct derived-class destruction through a base pointer.
9. **Diamond problem:** Duplicate common base subobjects can arise through two inheritance paths.
10. **Virtual inheritance:** Shares one common virtual base subobject in the most-derived object.
11. **Function overriding:** A derived class provides its own implementation of a base virtual function.
12. **Progressive tax:** Each rate applies only to the income portion inside its slab.

## Notes

- Compile each source separately; each has its own `main()`.
- Currency values are printed to two decimal places.
- Q5's `Other` category uses a user-entered flat rate because the sheet gives slab rates only for domestic consumers.
- These are educational programs, not production billing, payroll, tax or payment systems.
