# Patient Medical History Record Keeper (C++)

A simple, beginner-friendly, menu-driven console application built in standard C++ for a small clinic to store, update, and retrieve patient medical histories using text file handling.

---

## 1. Features

1. **Register New Patient:** Register a unique patient (ID, Name, Age) along with their first medical visit.
2. **Add Medical Visit:** Append a new consultation to an existing patient's medical history without overwriting or deleting prior records.
3. **View Patient Medical History:** Look up a patient by ID and display all recorded visits in a formatted table along with total fees paid.
4. **Search Patient:** Display a patient's summary profile (latest visit date, latest diagnosis, visit count, and total fees).
5. **Find Most Frequent Diagnosis:** Analyze all visits across the clinic and display a ranked diagnosis frequency table highlighting the most common diagnosis (handles ties cleanly).
6. **Calculate Total Fees:** Generate a fee report showing total consultation fees paid by each patient and the clinic's grand total revenue.
7. **Display All Patients:** View a tabular summary of all registered patients.
8. **Persistent File Storage:** Uses `std::ifstream` and `std::ofstream` with `std::ios::app` (append mode) to persist records in `patients.txt`.
9. **Exception Handling:** Gracefully handles invalid user inputs, duplicate/unknown patient IDs, invalid dates, missing data files, and corrupted records using `try`, `catch`, and `throw`.

---

## 2. C++ Concepts Demonstrated

- **Structures (`struct`):** `Date` and `Visit` in `Visit.h`.
- **Classes & Objects:** `Patient` and `HistoryManager`.
- **Arrays of Structures & Objects:** `Visit visits[MAX_VISITS]` inside `Patient` and `Patient patients[MAX_PATIENTS]` inside `HistoryManager`.
- **File Handling:** Reading records on startup with `std::ifstream` and appending new records with `std::ofstream(..., std::ios::app)`.
- **Exception Handling:** Standard exceptions (`std::invalid_argument`, `std::out_of_range`, `std::runtime_error`) with `try`, `catch`, and `throw`.
- **Output Formatting:** Aligned tables and currency formatting using `<iomanip>` (`std::setw`, `std::left`, `std::right`, `std::fixed`, `std::setprecision`, `std::setfill`).
- **Modular Multi-File Architecture:** Header (`.h`) and implementation (`.cpp`) separation.

---

## 3. Project Structure

```text
Oops project/
├── Visit.h             # Date and Visit structures + date validation/formatting helpers
├── Patient.h           # Patient class declaration (manages Visit array)
├── Patient.cpp         # Patient class implementation and history table formatting
├── HistoryManager.h    # HistoryManager class declaration
├── HistoryManager.cpp  # File I/O, analytics, search, and exception-safe record parsing
├── main.cpp            # Console menu, input validation helpers, and main loop
├── patients.txt        # Pipe-delimited persistent clinic records (sample data included)
└── README.md           # Project documentation and usage guide
```

---

## 4. Data File Format & Sample Records (`patients.txt`)

Each line in `patients.txt` stores one visit record in pipe-delimited (`|`) format:

```text
PatientID|PatientName|Age|Day|Month|Year|Diagnosis|PrescribedMedicines|FeePaid
```

### Sample Records Included in `patients.txt`

```text
101|Aarav Mehta|28|12|1|2026|Viral Fever|Paracetamol 500mg, Cetirizine|500.00
101|Aarav Mehta|28|24|3|2026|Migraine|Sumatriptan 50mg, Rest|700.00
102|Priya Nair|34|5|2|2026|Allergic Rhinitis|Loratadine 10mg, Nasal Spray|600.00
103|Rohan Verma|45|15|3|2026|Hypertension|Amlodipine 5mg|800.00
104|Sneha Kulkarni|22|2|4|2026|Viral Fever|Paracetamol 500mg, Azithromycin|550.00
102|Priya Nair|34|18|5|2026|Viral Fever|Dolo 650mg, Vitamin C|500.00
101|Aarav Mehta|28|10|6|2026|Viral Fever|Paracetamol 650mg, ORS|450.00
103|Rohan Verma|45|20|6|2026|Hypertension|Amlodipine 5mg, Low Salt Diet|800.00
```

> **Note:** Because each new registration or visit appends a single line using `std::ios::app`, existing records are never overwritten. When the program restarts, `HistoryManager::loadFromFile()` groups visits back into each `Patient` object by `PatientID`.

---

## 5. Compilation and Execution

### Option A: Using GCC (`g++`) from Terminal

**Windows (PowerShell / Command Prompt):**
```powershell
g++ -std=c++11 -Wall -Wextra main.cpp Patient.cpp HistoryManager.cpp -o clinic.exe
.\clinic.exe
```

**Linux / macOS:**
```bash
g++ -std=c++11 -Wall -Wextra main.cpp Patient.cpp HistoryManager.cpp -o clinic
./clinic
```

### Option B: Using Visual Studio Code (VS Code)

1. Open the project folder in VS Code (`File` -> `Open Folder...`).
2. Make sure the **C/C++** extension (by Microsoft) and a C++ compiler (`g++` via MinGW on Windows, or GCC/Clang on Linux/macOS) are installed.
3. Open the integrated terminal in VS Code (`Ctrl + `` ` ``).
4. Run the compilation command:
   ```powershell
   g++ -std=c++11 -Wall -Wextra main.cpp Patient.cpp HistoryManager.cpp -o clinic.exe
   ```
5. Run the executable:
   ```powershell
   .\clinic.exe
   ```
   *(Optional)* To use the **Run Build Task** shortcut (`Ctrl + Shift + B`), you can configure `.vscode/tasks.json` to run the `g++` command above with `main.cpp`, `Patient.cpp`, and `HistoryManager.cpp`.

---

## 6. Sample Console Output

```text
Initializing Clinic Record System...
[Info] Loaded 4 patient(s) and 8 visit record(s) from 'patients.txt'.

============================================
   PATIENT MEDICAL HISTORY RECORD KEEPER
============================================
  1. Register New Patient
  2. Add Medical Visit
  3. View Patient Medical History
  4. Search Patient
  5. Find Most Frequent Diagnosis
  6. Calculate Total Fees
  7. Display All Patients
  8. Exit
--------------------------------------------
Enter your choice (1-8): 7

==================================================================================
                            REGISTERED PATIENTS LIST
==================================================================================
ID        Patient Name                Age   Visits   Last Visit    Total Fee (Rs.)
----------------------------------------------------------------------------------
101       Aarav Mehta                  28        3   10/06/2026            1650.00
102       Priya Nair                   34        2   18/05/2026            1100.00
103       Rohan Verma                  45        2   20/06/2026            1600.00
104       Sneha Kulkarni               22        1   02/04/2026             550.00
----------------------------------------------------------------------------------
Total Registered Patients: 4
==================================================================================

Enter your choice (1-8): 3

--- View Patient Medical History ---
Enter Patient ID: 101

=======================================================================================
                         PATIENT MEDICAL HISTORY REPORT
=======================================================================================
Patient ID   : 101
Patient Name : Aarav Mehta
Age          : 28 years
Total Visits : 3
---------------------------------------------------------------------------------------
No.  Visit Date    Diagnosis               Prescribed Medicines               Fee (Rs.)
---------------------------------------------------------------------------------------
1    12/01/2026    Viral Fever             Paracetamol 500mg, Cetirizine         500.00
2    24/03/2026    Migraine                Sumatriptan 50mg, Rest                700.00
3    10/06/2026    Viral Fever             Paracetamol 650mg, ORS                450.00
---------------------------------------------------------------------------------------
Total Consultation Fees Paid:                                                   1650.00
=======================================================================================

Enter your choice (1-8): 5

============================================================
               DIAGNOSIS FREQUENCY ANALYSIS
============================================================
Rank  Diagnosis                           Visits   Share (%)
------------------------------------------------------------
1     Viral Fever                              4       50.0%
2     Hypertension                             2       25.0%
3     Allergic Rhinitis                        1       12.5%
4     Migraine                                 1       12.5%
------------------------------------------------------------
Total Recorded Visits      : 8
Most Frequent Diagnosis(es): Viral Fever (4 occurrence(s))
============================================================

Enter your choice (1-8): 6

=====================================================================
                    PATIENT CONSULTATION FEE REPORT
=====================================================================
Patient ID  Patient Name                      Visits  Total Fee (Rs.)
---------------------------------------------------------------------
101         Aarav Mehta                            3          1650.00
102         Priya Nair                             2          1100.00
103         Rohan Verma                            2          1600.00
104         Sneha Kulkarni                         1           550.00
---------------------------------------------------------------------
Grand Total Clinic Revenue:                                   4900.00
=====================================================================
```

---

## 7. Error & Exception Handling Cases

| Scenario | Behavior |
| :--- | :--- |
| Non-numeric menu choice or ID | Catches `std::invalid_argument`, prints a clear message, and prompts again without crashing. |
| Duplicate Patient ID during registration | Rejects registration and suggests using Option 2 (`Add Medical Visit`). |
| Invalid calendar date (e.g., `31/02/2026`) | Validates month lengths and leap years in `isValidDate()`, throwing `std::invalid_argument`. |
| Missing `patients.txt` on startup | Catches `std::runtime_error`, notifies the user, and starts with an empty list (created on first save). |
| Corrupted line in `patients.txt` | Logs a line-level warning, skips the malformed line, and continues loading all valid records. |
