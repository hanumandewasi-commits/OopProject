# 🏨 Hostel Room Allotment & Mess Billing System

A **C++ Console-Based Hostel Management System** designed to manage student room allotments, room occupancy, student transfers, and monthly mess billing efficiently.

This project demonstrates the practical implementation of **Object-Oriented Programming (OOP)** concepts in C++, including classes, objects, constructors, destructors, dynamic memory allocation, deep copying, operator overloading, and file handling.

---

## 📌 Project Overview

The Hostel Room Allotment & Mess Billing System provides a simple way to manage hostel operations through a menu-driven console interface.

It allows hostel administrators to:
- View all hostel rooms and their occupancy status.
- Allot rooms to students.
- Vacate rooms when students leave.
- Transfer students between rooms.
- Demonstrate deep copy using dynamic memory allocation.
- Generate monthly mess bills.
- Save room allotment reports to text files.

## ✨ Features

### 1. Room Management
- Display all available hostel rooms.
- View room types and occupancy.
- Support Single, Double, and Triple rooms.
- Automatically check room capacity.

### 2. Student Management
- Allot rooms to new students.
- Store student details such as:
  - Roll Number
  - Student Name
  - Room Number
  - Days Present
  - Extra Mess Charges
- Prevent duplicate student roll numbers.
- Vacate student rooms.
- Transfer students between rooms.

### 3. Mess Billing System
- Calculate mess charges based on attendance.
- Apply a default daily mess rate of ₹150.
- Include additional charges.
- Generate individual student bills.
- Calculate total mess collection.
- Export billing reports to a text file.

**Billing Formula:**

```text
Base Mess Charge = Days Present × Daily Rate

Total Bill = Base Mess Charge + Extra Charges
```

### 4. Deep Copy Demonstration
- Implement a custom copy constructor.
- Demonstrate independent memory allocation.
- Implement a copy assignment operator.
- Prevent shallow copying and memory-related issues.
- Demonstrate safe memory management using a destructor.

### 5. File Handling
The application generates reports using C++ file handling.

| File Name | Purpose |
|---|---|
| `allotment.txt` | Stores the current room allotment report |
| `sample_mess_bills.txt` | Stores generated monthly mess bills |

---

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Core Programming Language |
| OOP | Application Structure |
| STL / Standard Library | Standard C++ functionality |
| `<iostream>` | Console Input/Output |
| `<fstream>` | File Handling |
| `<iomanip>` | Formatted Output |
| `<string>` | String Management |
| Dynamic Memory | Runtime Memory Allocation |

---

## 🧠 OOP Concepts Implemented

This project demonstrates the following C++ concepts:

- Classes and Objects
- Encapsulation
- Private and Public Access Specifiers
- Default Constructor
- Parameterized Constructor
- Copy Constructor
- Destructor
- Getter and Setter Functions
- Array of Objects
- Dynamic Memory Allocation (`new` and `delete[]`)
- Deep Copy
- Copy Assignment Operator Overloading
- Constant Member Functions
- Static Data Members
- File Handling (`ifstream` / `ofstream`)

---

## 🏠 Room Configuration

The system contains 6 predefined hostel rooms.

| Room Number | Room Type | Capacity |
|---|---|---:|
| 101 | Single | 1 |
| 102 | Single | 1 |
| 201 | Double | 2 |
| 202 | Double | 2 |
| 301 | Triple | 3 |
| 302 | Triple | 3 |

**System Limits:**
- Maximum Rooms: 6
- Maximum Students: 20
- Daily Mess Rate: ₹150

---

## 📂 Project Structure

```text
Hostel-Management-System/
│
├── main.cpp
│
├── allotment.txt
│
├── sample_mess_bills.txt
│
└── README.md
```

*Note: The two text report files are generated automatically when the corresponding operations are performed.*

---

## ⚙️ Installation & Execution

### Prerequisites

- C++ Compiler (GCC / MinGW)
- Visual Studio Code or any C++ IDE
- Basic knowledge of C++ programming

### Step 1: Clone the Repository

```bash
git clone YOUR_REPOSITORY_URL
```

### Step 2: Navigate to the Project Folder

```bash
cd Hostel-Management-System
```

### Step 3: Compile the Program

```bash
g++ main.cpp -o hostel
```

### Step 4: Run the Application

**Windows:**

```bash
hostel.exe
```

**Linux / macOS:**

```bash
./hostel
```

---

## 🖥️ Application Menu

```text
===== HOSTEL ROOM ALLOTMENT & MESS BILLING =====

1. Display All Rooms
2. Allot Room to Student
3. Vacate Room
4. Transfer Student Between Rooms
5. Demonstrate Deep Copy (Transfer Plan)
6. Generate Monthly Mess Bills
7. Save Current Allotment to allotment.txt
0. Exit

Enter your choice:
```

---

## 📊 Sample Billing Output

```text
----------------------------------------
Student Name : Rahul (Roll No: 101)
Room Number  : 201
Days Present : 25 days @ Rs. 150.00/day
Base Mess Fee: Rs. 3750.00
Extra Items  : Rs. 200.00
TOTAL BILL   : Rs. 3950.00
----------------------------------------
```

---

## 🔒 Memory Management

One of the important aspects of this project is the implementation of **Deep Copy**.

The `Room` class uses a dynamically allocated array to store student names.

To manage memory safely, the project implements:

1. Copy Constructor – Creates an independent copy of the dynamically allocated array.
2. Copy Assignment Operator – Releases existing memory and performs deep copying.
3. Destructor – Frees dynamically allocated memory using `delete[]`.

This ensures that modifying a copied room does not affect the original room.

---

## 🚀 Future Improvements

The following features can be added in future versions:

- Student data persistence using file handling.
- Admin login and authentication.
- Search student by roll number.
- Update student details.
- Room availability reports.
- Payment status tracking.
- Improved input validation.
- Graphical User Interface (GUI).

---

## 🎯 Learning Outcomes

Through this project, we learned how to:

- Design real-world applications using C++.
- Apply OOP principles in practical programming.
- Manage dynamic memory allocation.
- Understand deep copy and shallow copy.
- Implement constructors, destructors, and operator overloading.
- Work with file handling in C++.
- Build menu-driven applications.

---

## 👨‍💻 Author

**Hanuman Dewasi**

B.Tech – Computer Science & Engineering

**Skills:** C++, Object-Oriented Programming, Data Structures & Algorithms

---

## 📜 License

This project is created for educational and learning purposes.

---

⭐ If you find this project useful, consider giving it a star on GitHub!