# Address Book (CLI)

![Language](https://img.shields.io/badge/Language-C-blue.svg)
![License](https://img.shields.io/badge/License-MIT-green.svg)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20macOS%20%7C%20POSIX-lightgrey.svg)

A lightweight menu-driven Command Line Interface (CLI) Address Book application written in C by **Barath NR**. It supports creating, searching, editing, deleting, sorting, and listing contacts with built-in input validation, duplicate detection, confirmation prompts, and persistent CSV storage in `contacts.csv`.

## Features

- **CRUD & Menu Flow:** Create, search, edit, delete, and list contacts through a 7-option interactive CLI loop.
- **Validation & Duplicate Prevention:** Enforces name spacing rules, 10-digit phone numbers, email formatting, and uniqueness checks across contacts.
- **Guarded Edits & Deletes:** Requires search-first selection, double-entry index confirmation, and `[y/n]` prompts before modifying or removing entries.
- **Input & EOF Hardening:** Rejects non-numeric choices, handles `EOF`, and drains oversized input buffers.
- **Search & Sorting:** Performs case-insensitive substring searches and sorts tables by name, phone, or email.
- **CSV Persistence:** Loads `contacts.csv` on startup (reporting skipped malformed rows) and writes sorted records back on **Save and Exit**.

## Implementation Details

| Area | Key Functions / Files | Behavior |
| :--- | :--- | :--- |
| Create | `createContact` (`contact.c`) | Checks `MAX_CONTACTS` (`100`), validates into a temporary `Contact`, appends to `contacts`, and increments `contactCount`. |
| Name validation | `inputName`, `isValidName` (`contact.c`) | Requires at least one letter; allows single internal spaces only (no empty, leading, trailing, or consecutive spaces). |
| Phone validation | `inputPhone`, `isValidPhone` (`contact.c`) | Requires 10 ASCII digits and checks uniqueness against other entries (excluding the active edit index). |
| Email validation | `inputEmail`, `isValidEmail` (`contact.c`) | Rejects whitespace, empty strings, missing/extra `@`, bad `.` placement, and invalid local/domain characters; checks uniqueness. |
| Buffer & EOF guards | `main.c`, `getMenuChoice`, `inputIndex` | Validates `scanf` + `getchar() == '\n'`, handles `EOF`, and drains remaining bytes up to `\n` or `EOF`. |
| Search | `searchContact`, `searchBy*` (`contact.c`) | Case-insensitive `strstr` + `toLowerCase` by name, phone (1–10 digits), or email, showing 1-based indices. |
| Edit | `editContact`, `getConfirmedIndex` (`contact.c`) | Searches first, confirms index twice (1-based to 0-based) and `[y/n]`, validates into a temp struct, then overwrites. |
| Delete | `deleteContact` (`contact.c`) | Searches, confirms index twice and `[y/n]`, shifts trailing items left by one slot, and decrements `contactCount`. |
| List & sort | `listContacts`, `sort`, `printContact*` | Early-exit bubble sort with `strcasecmp` by name, phone, or email, rendered in fixed-width columns. |
| File I/O | `initialize`, `saveAndExit`, `file.c` | Zeroes `contactCount` and loads up to `MAX_CONTACTS` via `fscanf` (skipping header/bad lines); option `6` sorts by name, saves, and exits (`EXIT_SUCCESS`); option `7` exits without saving. |

## Project Structure

```text
.
├── .gitignore      # Ignores compiled binaries (/a.out, /address_book)
├── LICENSE         # MIT License (Copyright (c) 2026 Barath NR)
├── README.md       # Project documentation
├── main.c          # Entry point, header metadata, and main menu loop
├── contact.h       # MAX_CONTACTS, Contact/AddressBook structs, and declarations
├── contact.c       # CRUD flows, validation, duplicate checks, search, and sort
├── file.h          # FILE_NAME ("contacts.csv") and file I/O declarations
├── file.c          # CSV load and save implementations
└── contacts.csv    # Default CSV contact store (10 sample entries)
```

## Getting Started

### Prerequisites

- A C compiler such as `gcc`.
- A POSIX-compatible environment (or equivalent `strcasecmp` support), as `contact.c` includes `<strings.h>`.

### Clone & Compile

```bash
git clone [https://github.com/](https://github.com/)<your-username>/<your-repo-name>.git
cd <your-repo-name>
gcc -Wall main.c contact.c file.c -o address_book
```

### Usage

Run the executable from the repository root so it can read/write `contacts.csv`:

```bash
./address_book
```

#### Main Menu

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

#### Sample Output (`List all contacts`)

```text
Index  Name                 Phone           Email
1      Alice Smith          0987654321      alice@example.com
2      Bob Johnson          1112223333      bob@company.com
3      Carol White          4445556666      carol@company.com
```

## Data Format (`contacts.csv`)

`saveContactsToFile` writes a header line followed by comma-separated records (`Name,Phone,Email`):

```csv
Name, Phone, Email
Alice Smith,0987654321,alice@example.com
Bob Johnson,1112223333,bob@company.com
```

## Constraints & Implementation Notes

- **Fixed capacity:** `MAX_CONTACTS` is `100` (`contact.h`).
- **Field buffers:** `name` (`char[50]`), `phone` (`char[20]`, validated to 10 digits), and `email` (`char[50]`). `fscanf` in `loadContactsFromFile` reads up to `49`, `19`, and `49` characters respectively.
- **Save-on-exit sorting:** Choosing **6. Save and Exit** always sorts the in-memory list by name before writing `contacts.csv`.
- **No `Makefile` yet:** Builds are currently invoked directly with `gcc`.
- **CSV parsing assumptions:** `loadContactsFromFile` expects 3 comma-separated fields per line without embedded commas or quoted fields.

## License

This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.
````[cite: 3]
