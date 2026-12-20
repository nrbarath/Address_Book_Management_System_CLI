# Address Book (CLI)

A lightweight, menu-driven Command Line Interface (CLI) Address Book application written in C. It allows users to create, search, edit, delete, and list contacts with built-in input validation, duplicate checking, sorting, and persistent CSV file storage.

## Features

- **Create Contacts:** Add new contacts with a name, 10-digit phone number, and email address (up to 100 contacts).
- **Input Validation & Duplicate Prevention:**
  - **Name:** Alphabets and single spaces only (no leading, trailing, or consecutive spaces).
  - **Phone:** Exactly 10 numeric digits; must be unique across all contacts.
  - **Email:** Standard format validation (single `@`, valid characters, at least one `.` after `@`, no consecutive dots or spaces); must be unique across all contacts.
- **Search Contacts:** Case-insensitive partial substring search by **Name**, **Phone**, or **Email**.
- **Edit Contacts:** Search for a contact, confirm the selection using a double-entry index check, and update details with full validation.
- **Delete Contacts:** Search for a contact, verify the index twice, confirm deletion (`y/n`), and automatically compact the contact list.
- **List & Sort Contacts:** Display all contacts in a formatted table sorted by **Name**, **Phone**, or **Email** (implemented via bubble sort).
- **Persistent Storage:** Automatically loads contacts from `contacts.csv` on startup (skipping corrupted lines with a warning) and sorts/saves them back to `contacts.csv` upon selecting **Save and Exit**.

## Project Structure

```text
.
├── .gitignore      # Ignores the compiled binary (/address_book, /a.out)
├── LICENSE         # MIT License
├── main.c          # Entry point and main interactive menu loop
├── contact.h       # Data structures (Contact, AddressBook) and function prototypes
├── contact.c       # Core CRUD operations, search, sorting, and validation logic
├── file.h          # File I/O constants (FILE_NAME) and function prototypes
├── file.c          # CSV load and save implementations
└── contacts.csv    # Default CSV database for storing contacts
```

## Getting Started

### Prerequisites

- A C compiler such as `gcc` (POSIX-compliant environment recommended, as `contact.c` uses `strcasecmp` from `<strings.h>`).

### Compilation

Compile the source files together using `gcc`:

```bash
gcc main.c contact.c file.c -o address_book
```

### Usage

Run the compiled executable from the directory containing `contacts.csv`:

```bash
./address_book
```

#### Main Menu Options

```text
---------------ADDRESS BOOK---------------

Address Book Menu:
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save and Exit
7. Exit
```

- Choosing **6. Save and Exit** sorts the contacts alphabetically by name and writes them to `contacts.csv`.
- Choosing **7. Exit** closes the program without saving any changes made during the session.

## Data Format (`contacts.csv`)

Contacts are stored in a standard CSV format with a header row:

```csv
Name, Phone, Email
Alice Smith,0987654321,alice@example.com
Bob Johnson,1112223333,bob@company.com
```

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
