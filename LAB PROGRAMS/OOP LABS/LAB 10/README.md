# Lab 10 — Inheritance in C++

**Course:** CS-21005 — Object-Oriented Programming  
**Department:** CSE, NIT Silchar  
**Semester:** 3rd | **Section:** A  
**Lab date:** 05 November 2026  
**Language:** C++17

This lab covers single, multilevel, multiple, hierarchical and diamond inheritance. Each question is implemented in a separate source file.

## Program index

| Q | File | Main concepts |
|---|---|---|
| 1 | `Q1_savings_account.cpp` | Single inheritance, protected data, deposit/withdraw/interest |
| 2 | `Q2_employee_salary.cpp` | Single inheritance, salary calculation |
| 3 | `Q3_rectangle_cuboid.cpp` | Single inheritance, inherited dimensions |
| 4 | `Q4_student_academic_sports.cpp` | Multiple inheritance |
| 5 | `Q5_speed_calculator.cpp` | Multiple inheritance, unit conversion |
| 6 | `Q6_student_examination_result.cpp` | Multilevel inheritance |
| 7 | `Q7_vehicle_car_electric_car.cpp` | Multilevel inheritance |
| 8 | `Q8_person_employee_manager.cpp` | Multilevel inheritance |
| 9 | `Q9_banking_system.cpp` | Hierarchical inheritance, runtime polymorphism |
| 10 | `Q10_library_management.cpp` | Hierarchical inheritance |
| 11 | `Q11_diamond_constructor_destructor.cpp` | Diamond inheritance, construction/destruction order |
| 12 | `Q12_diamond_without_virtual.cpp` | Diamond inheritance without virtual base classes |

## Compile and run

Compile each source file separately because every file contains its own `main()`.

```bash
g++ -std=c++17 Q1_savings_account.cpp -o q1 && ./q1
g++ -std=c++17 Q2_employee_salary.cpp -o q2 && ./q2
g++ -std=c++17 Q3_rectangle_cuboid.cpp -o q3 && ./q3
g++ -std=c++17 Q4_student_academic_sports.cpp -o q4 && ./q4
g++ -std=c++17 Q5_speed_calculator.cpp -o q5 && ./q5
g++ -std=c++17 Q6_student_examination_result.cpp -o q6 && ./q6
g++ -std=c++17 Q7_vehicle_car_electric_car.cpp -o q7 && ./q7
g++ -std=c++17 Q8_person_employee_manager.cpp -o q8 && ./q8
g++ -std=c++17 Q9_banking_system.cpp -o q9 && ./q9
g++ -std=c++17 Q10_library_management.cpp -o q10 && ./q10
g++ -std=c++17 Q11_diamond_constructor_destructor.cpp -o q11 && ./q11
g++ -std=c++17 Q12_diamond_without_virtual.cpp -o q12 && ./q12
```

---

## Q1. BankAccount and SavingsAccount

**Inheritance:** `SavingsAccount : public BankAccount` (single inheritance).

The base class stores account number, holder name and balance. The derived class adds the annual interest rate. The base class provides deposit, withdrawal and display operations; the derived class calculates simple annual interest:

`interest = balance * rate / 100`

The interest is credited to the balance. Deposits must be positive, and withdrawals are rejected if the amount is invalid or greater than the available balance.

**Complexity:** Each operation is O(1).

## Q2. Employee salary calculation

**Inheritance:** `Salary : public Employee`.

The base class stores employee ID, name and basic salary. The derived class calculates:

- HRA = 20% of basic salary
- DA = 15% of basic salary
- PF = 12% of basic salary
- Gross = Basic + HRA + DA
- Net = Gross − PF

**Example:** For basic salary Rs. 20,000, HRA = 4,000, DA = 3,000, PF = 2,400, gross = Rs. 27,000 and net = Rs. 24,600.

## Q3. Rectangle and Cuboid

**Inheritance:** `Cuboid : public Rectangle`.

The base class stores length and breadth and calculates:

- Rectangle area = length × breadth
- Rectangle perimeter = 2 × (length + breadth)

The derived class adds height and calculates:

- Volume = length × breadth × height
- Total surface area = 2(lb + bh + lh)

All calculations take O(1) time.

## Q4. Student academic and sports performance

**Inheritance:** `FinalResult : public Academic, public Sports` (multiple inheritance).

Academic stores three subject marks, while Sports stores one sports mark. The combined maximum is 400.

`total = academic marks + sports marks`

`percentage = total / 4`

The program uses an illustrative grade scale: A+ ≥ 90, A ≥ 80, B ≥ 70, C ≥ 60, D ≥ 50, E ≥ 40, otherwise F. Use your instructor's grade scale if it differs.

## Q5. Time and distance calculator

**Inheritance:** `Speed : public Distance, public Time` (multiple inheritance).

Time is converted into hours:

`hours = h + m/60.0 + s/3600.0`

Then:

`speed(km/h) = distance(km) / hours`

`speed(m/s) = speed(km/h) / 3.6`

Zero travel time is checked before division. Minutes and seconds must each be in the range 0–59.

**Example:** 90 km travelled in 1 hour 30 minutes gives 60 km/h or approximately 16.667 m/s.

## Q6. Student–Examination–Result

**Inheritance:** `Student → Examination → Result` (multilevel inheritance).

Student stores roll number and name. Examination inherits those details and adds five subject marks. Result inherits Examination and calculates:

- Total = sum of five marks (maximum 500)
- Percentage = total / 5
- Grade using the same illustrative scale as Q4

The final display is formatted as a marksheet.

## Q7. Vehicle–Car–ElectricCar

**Inheritance:** `Vehicle → Car → ElectricCar` (multilevel inheritance).

Vehicle stores registration, manufacturer and price. Car adds seating capacity and mileage. ElectricCar adds battery capacity and energy consumption.

`range(km) = 100 × battery capacity(kWh) / consumption(kWh per 100 km)`

A zero or invalid consumption value is handled without division by zero.

## Q8. Person–Employee–Manager

**Inheritance:** `Person → Employee → Manager` (multilevel inheritance).

Manager inherits name, age, address, employee ID, department and basic salary, then adds bonus percentage and number of employees supervised.

`total salary = basic salary × (1 + bonus percentage / 100)`

## Q9. Banking system

**Inheritance:** Three derived classes inherit from BankAccount (hierarchical inheritance).

- SavingsAccount: simple annual interest at 4%, so final balance = P × (1 + 0.04t).
- CurrentAccount: deducts Rs. 1,000 per year. The sample prevents the displayed balance from becoming negative by flooring it at zero.
- FixedDepositAccount: annual compounding at 7%, so A = P × (1.07)^t.

A base-class pointer can refer to any of the derived account types. The program uses virtual functions to select the appropriate update and display label at runtime. A virtual destructor makes deletion through a base pointer safe.

**Note:** The lab statement asks for inheritance and calculations; the code uses the same principal and duration for all three example account types.

## Q10. Library Management System

**Inheritance:** Book, Magazine and ResearchPaper each inherit from LibraryItem (hierarchical inheritance).

The base class stores item ID, title and publication year. Each derived class adds its own fields and has separate input/display functions:

- Book: author and page count.
- Magazine: issue number and month.
- ResearchPaper: DOI, journal name and citation count.

The base input/display functions are reused by all derived classes to avoid duplicating common fields.

## Q11. Constructor and destructor order in diamond inheritance

Structure:

```text
       A
      / \\
     B   C
      \ /
       D
```

Here B and C each inherit A non-virtually, so a D object contains **two separate A subobjects**.

Expected output:

```text
Creating D object:
A constructor
B constructor
A constructor
C constructor
D constructor
D object is alive.
Leaving main...
D destructor
C destructor
A destructor
B destructor
A destructor
```

**Why this order?**

1. Base classes are constructed before derived classes.
2. Direct base classes are constructed in the order in which they appear in D's inheritance list: B, then C.
3. Constructing B first constructs its A base; constructing C then constructs its own A base.
4. D's constructor body runs after both base subobjects are ready.
5. Destruction happens in exact reverse order: D, C, C's A, B, B's A.

## Q12. Diamond inheritance without virtual base classes

Structure:

```text
       Person
       /    \\
   Student  Employee
       \    /
 TeachingAssistant
```

Student and Employee each inherit Person **non-virtually**. Therefore TeachingAssistant contains two independent Person subobjects:

- The Person subobject reached through Student.
- The Person subobject reached through Employee.

The example deliberately initializes them with different names and ages so the two paths are visible. It accesses each path through a member function and resolves duplicate member names with qualified names such as `Student::name` and `Employee::name`.

Without qualification, direct access such as `ta.name` is ambiguous because the compiler cannot determine which Person subobject is intended.

**Restriction observed:** This program does not use virtual inheritance or virtual functions.

---

## Inheritance summary

| Type | Meaning | Lab question |
|---|---|---|
| Single | One derived class inherits one base class | Q1–Q3 |
| Multiple | One derived class inherits multiple base classes | Q4–Q5 |
| Multilevel | Inheritance forms a chain | Q6–Q8 |
| Hierarchical | Multiple derived classes share one base class | Q9–Q10 |
| Diamond | Two inheritance paths lead to a common base | Q11–Q12 |

## Viva questions

1. **What is inheritance?** A mechanism by which a derived class acquires accessible members of a base class.
2. **What is the main benefit of inheritance?** Reuse and extension of existing class behaviour.
3. **What is the difference between public and private inheritance?** They determine how base-class public/protected members are exposed through the derived class.
4. **What is multiple inheritance?** A class deriving from more than one direct base class.
5. **What is multilevel inheritance?** A class derives from another derived class, forming an inheritance chain.
6. **What is hierarchical inheritance?** Several derived classes share a common base.
7. **What is the diamond problem?** A derived class can inherit the same base class through two paths, creating duplicate base subobjects and ambiguity.
8. **What does virtual inheritance do?** It allows the most-derived object to share one common virtual base subobject.
9. **Are virtual base classes used in Q11 and Q12?** No. Both intentionally demonstrate non-virtual diamond inheritance.
10. **In what order are constructors called?** Base classes first, then derived classes; direct bases follow their declaration order.
11. **In what order are destructors called?** Reverse of construction order.
12. **Why use a virtual destructor in a polymorphic base class?** So destruction through a base pointer correctly invokes derived destructors.
13. **What is function overriding?** A derived class provides its own implementation of a virtual base-class function with a matching signature.
14. **Why is zero time checked in Q5?** Division by zero would make average speed undefined.
15. **How is ambiguity resolved in Q12?** By specifying the inheritance path with a qualified name, such as `Student::name`.

## Common mistakes

- Making base-class data private when derived classes need direct access; use protected data or public/protected accessors.
- Forgetting to initialize the base class in a derived-class constructor.
- Confusing multiple inheritance with multilevel inheritance.
- Forgetting to convert minutes and seconds into fractional hours.
- Dividing by zero while calculating speed.
- Applying the wrong denominator when calculating percentage (400 in Q4, 500 in Q6).
- Using the wrong compound-interest formula; annual compounding uses a power.
- Assuming non-virtual diamond inheritance creates only one base subobject.
- Expecting constructor/destructor output in an order different from base declaration order and its reverse.

---

*Prepared for Lab X revision. Confirm the grade boundaries and any TA-specific input/output conventions before copying the final programs and outputs into your lab notebook.*
