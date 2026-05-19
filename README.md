# 🚀 Barisal Pharmacy Management System
## A dynamic command-line pharmacy experience in C

Welcome to the **Barisal Pharmacy Management System** — a polished, interactive C application built to manage pharmacy inventory, customer carts, and pharmacist operations with ease.

---

## 🌟 Why this project shines
- **Two user roles**: Pharmacist and Customer
- **Secure pharmacist access** with login authentication
- **Live inventory management** with add, delete, edit, and search
- **Smart cart experience** for customers with auto-fill and checkout support
- **File-based persistence** using text files for inventory and sales data

---

## ✨ Main Features
### Pharmacist Mode (login required)
- Add new drugs with validation for dates, price, and stock
- Remove outdated or unwanted items by Drug ID
- Update drug records quickly and safely
- View full inventory with a clean display
- Search inventory by Drug ID

### Customer Mode (no login)
- Browse the full available inventory
- Add medicines to a cart using only Drug ID
- See cart details with quantity, price, and total cost
- Remove cart items and refresh totals instantly
- Checkout to finalize the purchase and reset the cart

---

## 📂 Project Structure
```
Pharmacy Management/
├── compile.bat
├── run.bat
├── README.md
├── data/
│   ├── cart.txt
│   ├── medicine.txt
│   └── pharmacylogininfo.txt
├── headers/
│   ├── common.h
│   ├── customer.h
│   ├── drug.h
│   ├── file_handling.h
│   └── pharmacist.h
└── src/
    ├── cart_operations.c
    ├── common.c
    ├── customer.c
    ├── drug.c
    ├── file_handling.c
    ├── main.c
    └── pharmacist.c
```

---

## 🛠️ Requirements
- Windows OS
- GCC compiler (MinGW-w64 recommended)
- Terminal / Command Prompt access
- Basic familiarity with running console programs

---

## ⚡ Quick Start
### Option 1: Run the batch script
1. Open the `Pharmacy Management` folder
2. Double-click `compile.bat`
3. Double-click `run.bat`

### Option 2: Manual compile
Open PowerShell or Command Prompt and run:
```powershell
cd "C:\Users\YourName\Desktop\C_Projects_1\Pharmacy Management"
gcc -Iheaders src/*.c -o PharmacySystem.exe
.\PharmacySystem.exe
```

---

## 🎮 How to Use
### Launch the app
- Run `PharmacySystem.exe`
- Choose `P` for Pharmacist or `C` for Customer

### Pharmacist login
- Default username: `admin`
- Default password: `password`

### Pharmacist actions
1. Add drugs to inventory
2. View inventory details
3. Delete items by Drug ID
4. Update drug information
5. Search for specific drugs

### Customer actions
1. View the pharmacy inventory
2. Add prescriptions to your cart
3. View cart contents and total cost
4. Remove unwanted items
5. Checkout and complete purchase

---

## 🧩 File Summary
### `data/`
- `medicine.txt`: pharmacy inventory storage
- `cart.txt`: current customer cart data
- `pharmacylogininfo.txt`: pharmacist credentials

### `src/`
- `main.c`: application entry and role selection
- `pharmacist.c`: pharmacist menu and actions
- `customer.c`: customer menu and cart workflow
- `cart_operations.c`: cart handling methods
- `drug.c`: drug validation and listing helpers
- `common.c`: shared utilities and formatting
- `file_handling.c`: file read/write operations

### `headers/`
- contains function prototypes and shared structs

---

## 🎯 Final Notes
This project is ideal for demonstrating practical C programming with files, menus, and role-based workflows. It’s ready to use, easy to compile, and designed to feel responsive even in a terminal environment.

Happy coding and best of luck managing your pharmacy inventory! 💊
   - pharmacist.h: Pharmacist function declarations
   - customer.h: Customer function declarations
   - drug.h: Drug-related function declarations
   - file_handling.h: File operation declarations

============================================================
============================================================
TROUBLESHOOTING:
----------------

ISSUE: "cannot open output file PharmacySystem.exe: Permission denied"
SOLUTION: 
   - The program is still running
   - Close PharmacySystem.exe before compiling
   - Use: taskkill /IM PharmacySystem.exe /F
   - Then compile again

ISSUE: "No such file or directory" when compiling
SOLUTION:
   - Make sure you're in the correct directory
   - Use: cd "C:\Users\YourName\Desktop\C_Projects_1\Pharmacy Management"
   - Verify all source files are present in src/ folder

ISSUE: Data files are missing
SOLUTION:
   - Make sure data/ folder exists
   - If missing, create it manually
   - Files will be created automatically on first use

ISSUE: Cannot login as pharmacist
SOLUTION:
   - Username: admin
   - Password: password
   - Make sure pharmacylogininfo.txt exists in data/ folder
   - Check for typos

============================================================
============================================================
QUICK COMPILATION COMMAND:
--------------------------

If you want to compile and run in one go:

taskkill /IM PharmacySystem.exe /F ; cd "C:\Users\YourName\Desktop\C_Projects_1\Pharmacy Management" ; gcc -Iheaders src/*.c -o PharmacySystem.exe ; .\PharmacySystem.exe

Note: Replace "YourName" with your actual Windows username

============================================================
============================================================
FEATURES SUMMARY:
-----------------

✓ Role-based access (Pharmacist vs Customer)
✓ Secure pharmacist login
✓ Complete drug inventory management
✓ Shopping cart system
✓ Automatic price lookup (no manual entry needed)
✓ Date validation for drug manufacturing and expiry
✓ Color-coded console output for easy reading
✓ File-based persistent storage
✓ Input validation and error handling

============================================================
NOTES:
------

1. All data is stored in text files (medicine.txt, cart.txt)
2. Changes are permanent after operations
3. The program creates data directory automatically if it doesn't exist
4. Inventory is shared between all users
5. Each customer session has a separate cart.txt (overwritten each session)
6. Login credentials should be changed by modifying pharmacylogininfo.txt

============================================================
FUTURE ENHANCEMENTS:
--------------------

Possible improvements for future versions:
- Database integration instead of text files
- User authentication with hashed passwords
- Multiple customer accounts with order history
- Barcode scanning support
- Sales reports and analytics
- Stock level alerts
- Automatic expiry date warnings

============================================================
SUPPORT & CONTACT:
------------------

For issues or questions, review the Troubleshooting section above.
Ensure all source files are intact and the directory structure is correct.

============================================================
Version: 2.0
Last Updated: May 19, 2026
============================================================

