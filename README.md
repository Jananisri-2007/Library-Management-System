# Library-Management-System
The **Digital Library Management System** is a console-based application developed in **C++** to manage library resources efficiently. The system allows users and librarians to perform various library operations such as adding books, searching books, borrowing and returning books, maintaining records, and generating reports.

This project demonstrates the use of:

* Object-Oriented Programming (OOP)
* File Handling
* Data Persistence
* Date Management
* Menu-Driven Programming

---

## Features

### User Functions

* User Login
* View Available Books
* Search Book by ID
* Search Book by ISBN
* Borrow Book
* Return Book


### Librarian Functions

* Librarian Login
* Add New Books
* Delete Existing Books
* View All Books
* Display Total Number of Books
* Generate Library Report

### Additional Features

* ISBN-based Book Management
* Automatic Data Saving
* Data Loading from File
* Borrow and Return Date Tracking
* Fine Calculation after 14 Days
* Report Generation in Text Format

---

## Technologies Used

* Programming Language: C++
* Compiler: GCC / G++ / CodeBlocks / Visual Studio
* File Handling: fstream
* Standard Libraries:

  * iostream
  * fstream
  * vector
  * string
  * ctime

---

## Project Structure

```text
Project Folder
│
├── Library_Management_System_With_Report.cpp
├── resources.txt
├── report.txt
├── log.txt
└── README.md
```

---

## Default Login Credentials

### User Login

```text
Password: 1234
```

### Librarian Login

```text
Password: admin
```

---

## Menu Structure

### Main Menu

```text
1. User Login
2. Librarian Login
3. Exit
```

### User Menu

```text
1. View Books
2. Search By ID
3. Search By ISBN
4. Borrow Book
5. Return Book
6. Back
```

### Librarian Menu

```text
1. View Books
2. Add Book
3. Delete Book
4. Total Books
5. Generate Report
6. Back
```

---

## File Storage

### resources.txt

Stores all book records in the following format:

```text
ID|Title|Author|ISBN|Availability|BorrowDate|ReturnDate
```

Example:

```text
101|C++ Programming|Bjarne Stroustrup|9780321563842|1||
```

---

## Report Generation

The librarian can generate a report containing:

* Total Books
* Book ID
* Title
* Author
* ISBN
* Availability Status
* Borrow Date
* Return Date

The report is stored in:

```text
report.txt
```

---

## Fine Calculation

Books can be borrowed for up to:

```text
14 Days
```

Fine Rule:

```text
Fine = (Number of Extra Days) × Rs.5
```

Example:

```text
20 Days Borrowed

Extra Days = 20 - 14 = 6
Fine = 6 × 5 = Rs.30
```

---

## How to Compile

Using G++:

```bash
g++ Library_Management_System_With_Report.cpp -o library
```

Run:

```bash
./library
```

For Windows:

```bash
g++ Library_Management_System_With_Report.cpp -o library.exe
library.exe
```

---

## Sample Report Output

```text
=========================================
     DIGITAL LIBRARY REPORT
=========================================
Generated On: 13-06-2026

Total Books: 2

ID           : 101
Title        : C++ Programming
Author       : Bjarne Stroustrup
ISBN         : 9780321563842
Status       : Available
Borrow Date  :
Return Date  :
----------------------------------------
