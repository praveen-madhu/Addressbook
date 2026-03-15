# Address Book

A simple, clean address book application built with **Qt 5 / C++17** and backed by **SQLite**.  
It runs on **Debian GNU/Linux** (and any other platform that has Qt 5 installed).

---

## Table of Contents

1. [Features](#features)
2. [Screenshots](#screenshots)
3. [Project Structure](#project-structure)
4. [Prerequisites](#prerequisites)
5. [Building from the Command Line](#building-from-the-command-line)
6. [Running the Application](#running-the-application)
7. [Running the Unit Tests](#running-the-unit-tests)
8. [Architecture](#architecture)
9. [Database Schema](#database-schema)
10. [Validation Rules](#validation-rules)
11. [Contributing](#contributing)
12. [License](#license)

---

## Features

| Feature | Details |
|---|---|
| **Contact fields** | Name, Mobile, Email address, Birthday |
| **CRUD** | Add, Edit, Delete contacts via intuitive dialogs |
| **Live search** | Filter contacts by name, mobile, or email as you type |
| **Validation** | Field-type validation with inline error messages |
| **Persistence** | SQLite database stored in the OS user-data directory |
| **Sorted listing** | Contacts always sorted alphabetically by name |
| **Unit tests** | Qt Test suite covering Validator and DatabaseManager |
| **CI / CD** | GitHub Actions workflow (build + test on every push/PR) |

---

## Screenshots

> Run the application to see the UI. The main window shows the contact table with
> Add / Edit / Delete buttons and a live search bar at the top.

---

## Project Structure

```
addressbook/
├── addressbook.pro          # Top-level qmake subdirs project
├── build.sh                 # Convenience build script
├── README.md
│
├── include/                 # Public headers (shared by app and tests)
│   ├── contact.h            # Plain Contact data struct
│   ├── validator.h          # Field-level validation helpers
│   ├── databasemanager.h    # SQLite CRUD interface
│   ├── contactdialog.h      # Add / Edit dialog
│   └── mainwindow.h         # Main application window
│
├── src/                     # Implementation files
│   ├── main.cpp
│   ├── validator.cpp
│   ├── databasemanager.cpp
│   ├── contactdialog.cpp
│   └── mainwindow.cpp
│
├── app/
│   └── app.pro              # qmake project for the application binary
│
├── tests/
│   ├── tests.pro            # qmake project for the test binary
│   ├── main_test.cpp        # Combines all test suites
│   ├── tst_validator.cpp    # Unit tests for Validator
│   └── tst_databasemanager.cpp  # Unit tests for DatabaseManager
│
└── .github/
    └── workflows/
        └── ci.yml           # GitHub Actions CI pipeline
```

---

## Prerequisites

### Debian / Ubuntu

```bash
sudo apt-get update
sudo apt-get install -y \
    qt5-qmake         \
    qtbase5-dev       \
    qtbase5-dev-tools \
    libqt5sql5-sqlite \
    build-essential
```

### Fedora / RHEL

```bash
sudo dnf install qt5-qtbase-devel gcc-c++ make
```

### Verify Qt installation

```bash
qmake --version
# Should print: QMake version 3.x, Using Qt version 5.x.x
```

---

## Building from the Command Line

### Option A — convenience script (recommended)

```bash
git clone https://github.com/<your-username>/addressbook.git
cd addressbook
chmod +x build.sh
./build.sh            # release build (default)
./build.sh debug      # debug build
```

### Option B — manual steps

```bash
mkdir build && cd build
qmake ../addressbook.pro CONFIG+=release
make -j$(nproc)
```

The build produces:

| Binary | Path |
|---|---|
| Application | `build/app/addressbook` |
| Test suite  | `build/tests/addressbook_tests` |

---

## Running the Application

```bash
./build/app/addressbook
```

The SQLite database file is created automatically at:

| OS | Path |
|---|---|
| Linux | `~/.local/share/AddressBookProject/AddressBook/addressbook.db` |
| macOS | `~/Library/Application Support/AddressBook/addressbook.db` |

---

## Running the Unit Tests

```bash
./build/tests/addressbook_tests          # summary output
./build/tests/addressbook_tests -v2      # verbose output
./build/tests/addressbook_tests -xml     # JUnit-style XML output
```

### What is tested

| Test class | Coverage |
|---|---|
| `TestValidator` | Name (empty, too long), Mobile (format patterns), Email (RFC-like), Birthday (future dates), composite validation |
| `TestDatabaseManager` | Open, Add, AllContacts, ordering, field preservation, Update, Delete, persistence across instances, email case normalisation |

---

## Architecture

The application follows a layered design with clear separation of concerns:

```
┌──────────────────────────────────┐
│         MainWindow               │  Presentation layer
│  (QTableWidget + toolbar)        │
└────────────┬─────────────────────┘
             │ uses
┌────────────▼─────────────────────┐
│       ContactDialog              │  Input / validation UI
│  (QFormLayout + Validator)       │
└────────────┬─────────────────────┘
             │ uses
┌────────────▼─────────────────────┐
│         Validator                │  Pure business logic (static)
│  (regex + date checks)           │
└──────────────────────────────────┘
             │
┌────────────▼─────────────────────┐
│      DatabaseManager             │  Persistence layer
│  (QSqlDatabase + QSQLITE)        │
└──────────────────────────────────┘
             │
┌────────────▼─────────────────────┐
│          Contact                 │  Plain data struct (no Qt deps)
└──────────────────────────────────┘
```

### Key design decisions

- **`Contact` is a plain struct** — no Qt base class, easily unit-testable without a QApplication.
- **`Validator` uses only static methods** — stateless, trivially testable, no mocking needed.
- **`DatabaseManager` uses a named connection** — allows multiple independent instances in the test suite without connection conflicts.
- **`ContactDialog` validates on Save** — errors are shown inline without closing the dialog, giving the user a chance to correct them.
- **`MainWindow` owns no contact data** — it always re-reads from the database after mutations, keeping the UI in sync without a separate model class.

---

## Database Schema

```sql
CREATE TABLE contacts (
    id       INTEGER PRIMARY KEY AUTOINCREMENT,
    name     TEXT    NOT NULL,
    mobile   TEXT    NOT NULL,
    email    TEXT    NOT NULL,
    birthday TEXT    NOT NULL   -- ISO-8601: YYYY-MM-DD
);

CREATE TABLE schema_version (
    version INTEGER NOT NULL    -- currently 1
);
```

- Birthdays are stored as ISO-8601 strings (`YYYY-MM-DD`) for portability.
- Emails are normalised to lower-case on insert/update.
- WAL journal mode and foreign-key enforcement are enabled at connection time.
- The `schema_version` table is a foundation for future migration support.

---

## Validation Rules

| Field | Rule |
|---|---|
| **Name** | Non-empty, ≤ 100 characters |
| **Mobile** | 7–20 characters; digits, spaces, hyphens, parentheses, optional leading `+` |
| **Email** | Must match `local@domain.tld` pattern |
| **Birthday** | Must be a valid date; must not be in the future |

Validation errors are displayed as inline red text inside the dialog — the dialog stays open so the user can correct mistakes without re-entering data.

---

## Contributing

1. Fork the repository.
2. Create a feature branch: `git checkout -b feature/my-feature`.
3. Write code and tests.
4. Ensure `./build/tests/addressbook_tests` passes.
5. Open a Pull Request — GitHub Actions will run the CI pipeline automatically.

---

## License

MIT License — see [LICENSE](LICENSE) for details.
