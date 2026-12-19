# Cafe Billing System (C++)

OOPM mini project: a simple console-based billing system for a cafe, built to show the main Object-Oriented concepts in C++.

## Features
- Show menu (beverages, cold beverages, food, desserts)
- Add items with quantity and view the order
- Member customers get a 10% discount
- Prints a neat bill

## OOP Concepts Used
| Concept | Where |
|---|---|
| Encapsulation | Private data members with getters/setters (`MenuItem`, `Customer`, `Order`) |
| Abstraction | `MenuItem` is an abstract class (pure virtual functions) |
| Inheritance | Hierarchical: `Beverage`, `Food`, `Dessert` -> `MenuItem`. Multilevel: `ColdBeverage` -> `Beverage` -> `MenuItem`. Single: `MemberCustomer` -> `Customer` |
| Compile-time polymorphism | Function overloading: `addItem(item)` and `addItem(item, qty)` |
| Run-time polymorphism | Virtual functions: `getFinalPrice()`, `getType()`, `getDiscount()` |

## How to Run
```bash
g++ cafe_billing.cpp -o cafe
./cafe          # on Windows: cafe.exe
```

## Files
- `cafe_billing.cpp` - simple version (main project)
- `cafe_billing_advanced.cpp` - extra version with file saving, friend function, static member, admin option

## Authors
- Avishi Vijayvargiya (Roll No.-46)