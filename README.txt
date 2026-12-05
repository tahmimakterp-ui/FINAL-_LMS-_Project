LIBRARY MANAGEMENT SYSTEM - MODULAR CODEBLOCKS PROJECT

This ZIP was created from the uploaded final source file (Pasted text(7).txt).
All original functions have been separated into modules. The project was compiled
successfully with GCC using C99 before packaging.

FILES
-----
LibraryManagementSystem.cbp  Code::Blocks project file (open this directly)
main.c                       Program entry point and startup file creation
common.c                     Shared helper functions and shared global settings
library.h                    Shared structures, constants, globals, and prototypes
users.c                      User CSV file operations
books.c                      Book CSV operations and book features
transactions.c               Issue/return transaction file operations
rules.c                       Library rule configuration and storage
admin.c                       Admin dashboard and staff/member management
librarian.c                   Librarian dashboard and fine/return information
member.c                      Member dashboard, borrowing, returns, and fines
auth.c                        Registration and login

HOW TO OPEN IN CODE::BLOCKS
---------------------------
1. Extract the ZIP to a normal folder (do not run the project from inside the ZIP).
2. Open Code::Blocks.
3. Choose File > Open.
4. Select LibraryManagementSystem.cbp from the extracted folder.
5. Wait for the project to load. The left panel should show all .c and .h files.
6. Press F9 (Build and Run).

IMPORTANT
---------
- Keep all .c files and library.h in the same folder.
- The program creates/uses user.csv, books.csv, issues.csv, rule.csv, and temp.csv
  in the program's working directory.
- If you already have data CSV files, copy them into the working directory used
  by the Code::Blocks project before running. Do not overwrite your old data.
- This is a modular split of the uploaded code; menu options and program logic were
  kept as supplied. No database or external library is required.
