# Personal Expense Tracker

A personal expense management application built using C++ and web technologies to help users record, manage, and monitor their daily expenses.

## Overview

Personal Expense Tracker is designed to make expense management easier by providing features to record expenses, track spending, manage monthly budgets, and review financial records.

The project includes a C++ application and a web-based frontend.

## Features

- Add new expenses
- View recorded expenses
- Search expenses by category
- Delete expenses
- Calculate total spending
- Generate monthly expense reports
- Set monthly budgets
- Monitor budget status
- Persistent data storage using file handling

## Technologies Used

**Backend**
- C++
- Object-Oriented Programming
- STL Vectors and Maps
- File Handling

**Frontend**
- HTML
- CSS
- JavaScript

## Project Structure

```text
Personal-Expense-Tracker/
│
├── backend/
│   ├── main.cpp
│   ├── expense.cpp
│   └── expense.h
│
├── frontend/
│   ├── index.html
│   ├── style.css
│   └── script.js
│
├── README.md
└── .gitignore
```

## How to Run the C++ Application

1. Install a C++ compiler such as GCC.
2. Open the project folder in VS Code.
3. Open the terminal.
4. Navigate to the backend folder:

```bash
cd backend
```

5. Compile the application:

```bash
g++ main.cpp expense.cpp -o expense_tracker
```

6. Run the application:

**Windows:**
```bash
.\expense_tracker.exe
```

**Linux/macOS:**
```bash
./expense_tracker
```

## Data Storage

The application uses file handling to store expense records and monthly budget information.

- `expenses.txt`
- `budgets.txt`

These files are generated locally when the application runs.

## Future Improvements

- Connect the web frontend with the C++ backend
- Interactive expense charts and analytics
- Export expense reports to CSV
- Database integration
- User authentication

## Author

**Kotla Vania Sharon**
