# Contact Management System

## Description

The Contact Management System is a console-based application built in C++ that enables users to efficiently store, manage, and organize their personal and professional contacts. Designed with usability and data integrity in mind, the system solves the real-world problem of managing growing lists of contacts while maintaining flexibility and enforcing data consistency.

This application allows users to:

- Create individual accounts through a secure sign-up process.
- Log in securely with credentials.
- Add, edit, delete, and search contacts using multiple criteria.
- Categorize contacts into meaningful groups such as "Family", "Friends", and "Work".
- Filter contacts by category and count the number of contacts in each.

---

## Technical Overview

The project is implemented using **procedural programming** in C++. It employs a combination of **functions**, **arrays**, and **structs** to modularize the logic and separate responsibilities across the application.

Key data structures include:
- `struct Contact` to represent each contact entry.
- `struct User` to store login credentials and user-related information.
- `Contact contacts[]` array to hold all contacts in memory during execution.

The system is also designed with **modular functions** like `addContact`, `deleteContact`, `editContact`, `searchByNameFun`, and `categorizeFun` for maintainability and clarity.

---

## Core Features

### 1. User Authentication

- **Sign-Up**: New users are prompted to enter a valid username and password. The system prevents duplicate usernames.
- **Login**: Only users with correct credentials can access or manage contact information.

### 2. Input Validation

Robust input validation is implemented throughout the system:
- Empty input (e.g., just pressing Enter) triggers an error message and re-prompts.
- Only numeric input is accepted for phone numbers.
- Phone numbers must be exactly **11 digits** and cannot contain characters.
- Duplicate phone numbers or emails are disallowed to ensure data accuracy.

The system immediately notifies users of input errors and offers a retry prompt, ensuring a clean and consistent data set.

### 3. Contact Management

Users can:
- **Add contacts** with name, phone number, email, and category.
- **Edit contact information**, including any field.
- **Delete contacts**, even if there are multiple with the same name.
- **Search for contacts** by name, phone, or email.
- Handle multiple contacts with the same name via `searchByNameFun`, which displays all matches and lets the user choose.

### 4. Categorization and Filtering

Through `categorizeFun`, users can:
- Edit a contact’s category.
- View all contacts under a selected category.
- Display the number of contacts in each category for summary insights.

---

## Additional Design Features

### ✅ Flexibility

- Allows multiple contacts with the same name (a common real-life scenario).
- Intelligent handling ensures accurate updates and deletions even in such cases.

### ✅ User Experience

- Menus are clear and easy to follow.
- Users receive confirmations for critical actions (e.g., deletions).
- User-friendly prompts and clear messages reduce confusion.

### ✅ Security & Data Integrity

- Prevents data duplication for critical fields (email and phone).
- Authentication ensures only authorized access to contact data.
- All user inputs are validated and sanitized.

---

## Technologies Used

- **Language**: C++
- **Paradigm**: Procedural Programming
- **Concepts**:
  - Structs
  - Arrays
  - Loops and Conditionals
  - Modular Functions
  - File Handling (optional future extension)

