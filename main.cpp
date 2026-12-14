#include "HistoryManager.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
std::string trimInput(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

std::string readLineSafe(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Input stream closed.");
    }
    return trimInput(line);
}

int readInt(const std::string& prompt) {
    std::string line = readLineSafe(prompt);
    if (line.empty()) {
        throw std::invalid_argument("Input cannot be empty. Please enter a number.");
    }
    std::istringstream iss(line);
    int value = 0;
    char extra = '\0';
    if (!(iss >> value) || (iss >> extra)) {
        throw std::invalid_argument("Invalid number '" + line + "'. Please enter a valid integer.");
    }
    return value;
}

double readDouble(const std::string& prompt) {
    std::string line = readLineSafe(prompt);
    if (line.empty()) {
        throw std::invalid_argument("Input cannot be empty. Please enter an amount.");
    }
    std::istringstream iss(line);
    double value = 0.0;
    char extra = '\0';
    if (!(iss >> value) || (iss >> extra)) {
        throw std::invalid_argument("Invalid amount '" + line + "'. Please enter a valid number.");
    }
    return value;
}

std::string readNonEmptyText(const std::string& prompt) {
    std::string text = readLineSafe(prompt);
    if (text.empty()) {
        throw std::invalid_argument("This field cannot be empty.");
    }
    if (text.find('|') != std::string::npos) {
        throw std::invalid_argument("The '|' character is reserved and cannot be used.");
    }
    return text;
}

Date readDate(const std::string& prompt) {
    std::string line = readLineSafe(prompt);
    if (line.empty()) {
        throw std::invalid_argument("Date cannot be empty.");
    }

    // Allow DD/MM/YYYY, DD-MM-YYYY, or DD MM YYYY
    for (size_t i = 0; i < line.length(); i++) {
        if (line[i] == '/' || line[i] == '-') {
            line[i] = ' ';
        }
    }

    std::istringstream iss(line);
    Date date = { 0, 0, 0 };
    char extra = '\0';
    if (!(iss >> date.day >> date.month >> date.year) || (iss >> extra)) {
        throw std::invalid_argument("Invalid date format. Use DD/MM/YYYY (e.g., 14/08/2026).");
    }

    if (!isValidDate(date)) {
        throw std::invalid_argument("Invalid calendar date. Please enter a real date (1900-2100).");
    }

    return date;
}

Visit readVisitDetails() {
    Visit visit;
    visit.visitDate = readDate("Enter Visit Date (DD/MM/YYYY) : ");
    visit.diagnosis = readNonEmptyText("Enter Diagnosis                 : ");
    visit.medicines = readNonEmptyText("Enter Prescribed Medicines      : ");
    visit.feePaid = readDouble("Enter Fee Paid (Rs.)            : ");
    if (visit.feePaid < 0.0) {
        throw std::invalid_argument("Fee paid cannot be negative.");
    }
    return visit;
}

void displayMenu() {
    std::cout << "\n============================================\n";
    std::cout << "   PATIENT MEDICAL HISTORY RECORD KEEPER    \n";
    std::cout << "============================================\n";
    std::cout << "  1. Register New Patient\n";
    std::cout << "  2. Add Medical Visit\n";
    std::cout << "  3. View Patient Medical History\n";
    std::cout << "  4. Search Patient\n";
    std::cout << "  5. Find Most Frequent Diagnosis\n";
    std::cout << "  6. Calculate Total Fees\n";
    std::cout << "  7. Display All Patients\n";
    std::cout << "  8. Exit\n";
    std::cout << "--------------------------------------------\n";
}

void handleRegisterPatient(HistoryManager& manager) {
    std::cout << "\n--- Register New Patient ---\n";
    int id = readInt("Enter Patient ID (positive int) : ");
    if (id <= 0) {
        throw std::invalid_argument("Patient ID must be greater than 0.");
    }
    if (manager.patientExists(id)) {
        throw std::invalid_argument("Patient ID " + std::to_string(id) + " is already registered.");
    }

    std::string name = readNonEmptyText("Enter Patient Name              : ");
    int age = readInt("Enter Patient Age (0-120)       : ");
    if (age < 0 || age > 120) {
        throw std::invalid_argument("Age must be between 0 and 120.");
    }

    std::cout << "\n--- First Medical Visit Details ---\n";
    Visit firstVisit = readVisitDetails();

    manager.registerNewPatient(id, name, age, firstVisit);
    std::cout << "\n[Success] Patient '" << name << "' (ID: " << id
              << ") registered and saved to file.\n";
}

void handleAddVisit(HistoryManager& manager) {
    std::cout << "\n--- Add Medical Visit ---\n";
    int id = readInt("Enter Existing Patient ID       : ");
    if (!manager.patientExists(id)) {
        throw std::runtime_error("Patient ID " + std::to_string(id) + " not found. Please register the patient first.");
    }

    Visit visit = readVisitDetails();
    manager.addVisitToPatient(id, visit);
    std::cout << "\n[Success] New medical visit appended to Patient ID " << id << ".\n";
}

void handleViewHistory(const HistoryManager& manager) {
    std::cout << "\n--- View Patient Medical History ---\n";
    int id = readInt("Enter Patient ID: ");
    manager.viewPatientHistory(id);
}

void handleSearchPatient(const HistoryManager& manager) {
    std::cout << "\n--- Search Patient ---\n";
    int id = readInt("Enter Patient ID: ");
    manager.searchPatient(id);
}
} // namespace

int main() {
    HistoryManager manager("patients.txt");

    std::cout << "Initializing Clinic Record System...\n";
    try {
        manager.loadFromFile();
    } catch (const std::exception& e) {
        std::cout << "[Notice] " << e.what() << "\n";
    }

    while (true) {
        displayMenu();

        int choice = 0;
        try {
            choice = readInt("Enter your choice (1-8): ");
        } catch (const std::runtime_error&) {
            std::cout << "\n[Info] Input ended. Exiting application.\n";
            break;
        } catch (const std::exception& e) {
            std::cout << "\n[Error] " << e.what() << "\n";
            continue;
        }

        try {
            switch (choice) {
                case 1:
                    handleRegisterPatient(manager);
                    break;
                case 2:
                    handleAddVisit(manager);
                    break;
                case 3:
                    handleViewHistory(manager);
                    break;
                case 4:
                    handleSearchPatient(manager);
                    break;
                case 5:
                    manager.findMostFrequentDiagnosis();
                    break;
                case 6:
                    manager.calculateTotalFees();
                    break;
                case 7:
                    manager.displayAllPatients();
                    break;
                case 8:
                    std::cout << "\nThank you for using Patient Medical History Record Keeper. Goodbye!\n";
                    return 0;
                default:
                    throw std::out_of_range("Invalid choice. Please select an option between 1 and 8.");
            }
        } catch (const std::exception& e) {
            std::cout << "\n[Error] " << e.what() << "\n";
        }
    }

    return 0;
}
