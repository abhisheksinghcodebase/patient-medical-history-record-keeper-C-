#include "HistoryManager.h"
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace {
std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

std::string toLowerCase(const std::string& str) {
    std::string result = str;
    for (size_t i = 0; i < result.length(); i++) {
        result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));
    }
    return result;
}

int parseStrictInt(const std::string& text, const std::string& fieldName) {
    std::string cleaned = trim(text);
    if (cleaned.empty()) {
        throw std::runtime_error("Missing integer value for " + fieldName + ".");
    }
    std::istringstream iss(cleaned);
    int value = 0;
    char extra = '\0';
    if (!(iss >> value) || (iss >> extra)) {
        throw std::runtime_error("Invalid integer value for " + fieldName + ": '" + cleaned + "'.");
    }
    return value;
}

double parseStrictDouble(const std::string& text, const std::string& fieldName) {
    std::string cleaned = trim(text);
    if (cleaned.empty()) {
        throw std::runtime_error("Missing numeric value for " + fieldName + ".");
    }
    std::istringstream iss(cleaned);
    double value = 0.0;
    char extra = '\0';
    if (!(iss >> value) || (iss >> extra)) {
        throw std::runtime_error("Invalid numeric value for " + fieldName + ": '" + cleaned + "'.");
    }
    return value;
}

std::string fitText(const std::string& text, size_t maxWidth) {
    if (text.length() <= maxWidth) {
        return text;
    }
    if (maxWidth <= 3) {
        return text.substr(0, maxWidth);
    }
    return text.substr(0, maxWidth - 3) + "...";
}

struct DiagnosisStat {
    std::string displayLabel;
    std::string normalizedKey;
    int count;
};
} // namespace

HistoryManager::HistoryManager(const std::string& filename)
    : patientCount(0), dataFile(filename) {}

int HistoryManager::findPatientIndex(int id) const {
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].getId() == id) {
            return i;
        }
    }
    return -1;
}

void HistoryManager::validateVisit(const Visit& visit) const {
    if (!isValidDate(visit.visitDate)) {
        throw std::invalid_argument("Invalid visit date. Please enter a valid calendar date.");
    }
    if (trim(visit.diagnosis).empty()) {
        throw std::invalid_argument("Diagnosis cannot be empty.");
    }
    if (trim(visit.medicines).empty()) {
        throw std::invalid_argument("Prescribed medicines cannot be empty.");
    }
    if (visit.feePaid < 0.0) {
        throw std::invalid_argument("Consultation fee cannot be negative.");
    }
}

void HistoryManager::appendRecordToFile(const Patient& patient, const Visit& visit) const {
    std::ofstream outFile(dataFile.c_str(), std::ios::app);
    if (!outFile.is_open()) {
        throw std::runtime_error("Unable to open data file '" + dataFile + "' for writing.");
    }

    outFile << patient.getId() << "|"
            << patient.getName() << "|"
            << patient.getAge() << "|"
            << visit.visitDate.day << "|"
            << visit.visitDate.month << "|"
            << visit.visitDate.year << "|"
            << visit.diagnosis << "|"
            << visit.medicines << "|"
            << std::fixed << std::setprecision(2) << visit.feePaid << "\n";

    if (outFile.fail()) {
        throw std::runtime_error("Error occurred while writing record to '" + dataFile + "'.");
    }

    outFile.close();
}

Visit HistoryManager::parseLineToRecord(const std::string& line, int& outId, std::string& outName, int& outAge) const {
    // Expected format: id|name|age|day|month|year|diagnosis|medicines|fee
    const int EXPECTED_FIELDS = 9;
    std::string fields[EXPECTED_FIELDS];

    size_t start = 0;
    int count = 0;
    while (count < EXPECTED_FIELDS - 1) {
        size_t pos = line.find('|', start);
        if (pos == std::string::npos) {
            throw std::runtime_error("Incomplete record (expected 9 pipe-separated fields).");
        }
        fields[count++] = trim(line.substr(start, pos - start));
        start = pos + 1;
    }

    // Check if there are extra '|' delimiters beyond the 9th field
    if (line.find('|', start) != std::string::npos) {
        throw std::runtime_error("Too many fields in record (expected 9 pipe-separated fields).");
    }
    fields[count] = trim(line.substr(start));

    outId = parseStrictInt(fields[0], "Patient ID");
    if (outId <= 0) {
        throw std::runtime_error("Patient ID must be positive.");
    }

    outName = fields[1];
    if (outName.empty()) {
        throw std::runtime_error("Patient name is empty.");
    }

    outAge = parseStrictInt(fields[2], "Age");
    if (outAge < 0 || outAge > 120) {
        throw std::runtime_error("Patient age out of valid range (0-120).");
    }

    Visit visit;
    visit.visitDate.day = parseStrictInt(fields[3], "Day");
    visit.visitDate.month = parseStrictInt(fields[4], "Month");
    visit.visitDate.year = parseStrictInt(fields[5], "Year");
    if (!isValidDate(visit.visitDate)) {
        throw std::runtime_error("Invalid calendar date in record.");
    }

    visit.diagnosis = fields[6];
    if (visit.diagnosis.empty()) {
        throw std::runtime_error("Diagnosis is empty.");
    }

    visit.medicines = fields[7];
    if (visit.medicines.empty()) {
        throw std::runtime_error("Prescribed medicines field is empty.");
    }

    visit.feePaid = parseStrictDouble(fields[8], "Fee Paid");
    if (visit.feePaid < 0.0) {
        throw std::runtime_error("Fee paid cannot be negative.");
    }

    return visit;
}

void HistoryManager::loadFromFile() {
    std::ifstream inFile(dataFile.c_str());
    if (!inFile.is_open()) {
        throw std::runtime_error("Data file '" + dataFile + "' not found. Starting with an empty clinic database.");
    }

    patientCount = 0;
    std::string line;
    int lineNumber = 0;
    int loadedVisits = 0;
    int corruptedLines = 0;

    while (std::getline(inFile, line)) {
        lineNumber++;
        if (trim(line).empty()) {
            continue;
        }

        try {
            int id = 0;
            std::string name;
            int age = 0;
            Visit visit = parseLineToRecord(line, id, name, age);

            int index = findPatientIndex(id);
            if (index == -1) {
                if (patientCount >= MAX_PATIENTS) {
                    throw std::runtime_error("Maximum patient storage capacity reached.");
                }
                Patient newPatient(id, name, age);
                newPatient.addVisit(visit);
                patients[patientCount] = newPatient;
                patientCount++;
            } else {
                patients[index].addVisit(visit);
            }
            loadedVisits++;
        } catch (const std::exception& e) {
            corruptedLines++;
            std::cerr << "[Warning] Skipped corrupted record at line "
                      << lineNumber << ": " << e.what() << "\n";
        }
    }

    inFile.close();
    std::cout << "[Info] Loaded " << patientCount << " patient(s) and "
              << loadedVisits << " visit record(s) from '" << dataFile << "'.\n";
    if (corruptedLines > 0) {
        std::cout << "[Warning] " << corruptedLines
                  << " corrupted line(s) were skipped during loading.\n";
    }
}

void HistoryManager::registerNewPatient(int id, const std::string& name, int age, const Visit& firstVisit) {
    if (patientExists(id)) {
        throw std::invalid_argument("Patient ID already exists. Please use 'Add Medical Visit' instead.");
    }
    if (patientCount >= MAX_PATIENTS) {
        throw std::runtime_error("Clinic database is full. Cannot register more patients.");
    }

    Patient newPatient(id, trim(name), age);
    validateVisit(firstVisit);
    newPatient.addVisit(firstVisit);

    // Persist to file first using append mode so disk and memory stay consistent
    appendRecordToFile(newPatient, firstVisit);

    patients[patientCount] = newPatient;
    patientCount++;
}

void HistoryManager::addVisitToPatient(int id, const Visit& visit) {
    int index = findPatientIndex(id);
    if (index == -1) {
        throw std::runtime_error("No patient found with ID " + std::to_string(id) + ".");
    }
    if (patients[index].getVisitCount() >= MAX_VISITS) {
        throw std::runtime_error("Maximum visit limit reached for this patient.");
    }

    validateVisit(visit);

    // Append only the new visit line so previous records remain intact
    appendRecordToFile(patients[index], visit);
    patients[index].addVisit(visit);
}

void HistoryManager::viewPatientHistory(int id) const {
    int index = findPatientIndex(id);
    if (index == -1) {
        throw std::runtime_error("No patient found with ID " + std::to_string(id) + ".");
    }
    patients[index].displayHistory();
}

void HistoryManager::searchPatient(int id) const {
    int index = findPatientIndex(id);
    if (index == -1) {
        throw std::runtime_error("No patient found with ID " + std::to_string(id) + ".");
    }
    patients[index].displayProfile();
}

void HistoryManager::findMostFrequentDiagnosis() const {
    if (patientCount == 0) {
        throw std::runtime_error("No patient records available to analyze.");
    }

    std::vector<DiagnosisStat> stats;
    int totalVisits = 0;

    for (int i = 0; i < patientCount; i++) {
        int visits = patients[i].getVisitCount();
        for (int j = 0; j < visits; j++) {
            Visit v = patients[i].getVisit(j);
            std::string key = toLowerCase(trim(v.diagnosis));
            totalVisits++;

            bool found = false;
            for (size_t k = 0; k < stats.size(); k++) {
                if (stats[k].normalizedKey == key) {
                    stats[k].count++;
                    found = true;
                    break;
                }
            }
            if (!found) {
                DiagnosisStat entry;
                entry.displayLabel = trim(v.diagnosis);
                entry.normalizedKey = key;
                entry.count = 1;
                stats.push_back(entry);
            }
        }
    }

    if (totalVisits == 0) {
        throw std::runtime_error("No medical visits recorded yet.");
    }

    // Sort diagnoses by frequency (descending) using simple selection sort
    for (size_t i = 0; i < stats.size(); i++) {
        size_t maxIdx = i;
        for (size_t j = i + 1; j < stats.size(); j++) {
            if (stats[j].count > stats[maxIdx].count) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            DiagnosisStat temp = stats[i];
            stats[i] = stats[maxIdx];
            stats[maxIdx] = temp;
        }
    }

    int maxFreq = stats[0].count;

    std::cout << "\n============================================================\n";
    std::cout << "               DIAGNOSIS FREQUENCY ANALYSIS                 \n";
    std::cout << "============================================================\n";
    std::cout << std::left
              << std::setw(6)  << "Rank"
              << std::setw(32) << "Diagnosis"
              << std::right << std::setw(10) << "Visits"
              << std::right << std::setw(12) << "Share (%)" << "\n";
    std::cout << "------------------------------------------------------------\n";

    for (size_t i = 0; i < stats.size(); i++) {
        double percentage = (static_cast<double>(stats[i].count) / totalVisits) * 100.0;
        std::cout << std::left
                  << std::setw(6)  << (i + 1)
                  << std::setw(32) << fitText(stats[i].displayLabel, 30)
                  << std::right << std::setw(10) << stats[i].count
                  << std::right << std::setw(11) << std::fixed << std::setprecision(1) << percentage << "%"
                  << "\n";
    }

    std::cout << "------------------------------------------------------------\n";
    std::cout << "Total Recorded Visits      : " << totalVisits << "\n";
    std::cout << "Most Frequent Diagnosis(es): ";

    bool first = true;
    for (size_t i = 0; i < stats.size(); i++) {
        if (stats[i].count == maxFreq) {
            if (!first) {
                std::cout << ", ";
            }
            std::cout << stats[i].displayLabel;
            first = false;
        }
    }
    std::cout << " (" << maxFreq << " occurrence(s))\n";
    std::cout << "============================================================\n";
}

void HistoryManager::calculateTotalFees() const {
    if (patientCount == 0) {
        throw std::runtime_error("No patient records available.");
    }

    double grandTotal = 0.0;

    std::cout << "\n=====================================================================\n";
    std::cout << "                    PATIENT CONSULTATION FEE REPORT                  \n";
    std::cout << "=====================================================================\n";
    std::cout << std::left
              << std::setw(12) << "Patient ID"
              << std::setw(28) << "Patient Name"
              << std::right << std::setw(12) << "Visits"
              << std::right << std::setw(17) << "Total Fee (Rs.)" << "\n";
    std::cout << "---------------------------------------------------------------------\n";

    for (int i = 0; i < patientCount; i++) {
        double patientTotal = patients[i].calculateTotalFee();
        grandTotal += patientTotal;

        std::cout << std::left
                  << std::setw(12) << patients[i].getId()
                  << std::setw(28) << fitText(patients[i].getName(), 26)
                  << std::right << std::setw(12) << patients[i].getVisitCount()
                  << std::right << std::setw(17) << std::fixed << std::setprecision(2) << patientTotal
                  << "\n";
    }

    std::cout << "---------------------------------------------------------------------\n";
    std::cout << std::left << std::setw(52) << "Grand Total Clinic Revenue:"
              << std::right << std::setw(17) << std::fixed << std::setprecision(2) << grandTotal
              << "\n";
    std::cout << "=====================================================================\n";
}

void HistoryManager::displayAllPatients() const {
    if (patientCount == 0) {
        throw std::runtime_error("No patient records available to display.");
    }

    std::cout << "\n==================================================================================\n";
    std::cout << "                            REGISTERED PATIENTS LIST                              \n";
    std::cout << "==================================================================================\n";
    std::cout << std::left
              << std::setw(10) << "ID"
              << std::setw(24) << "Patient Name"
              << std::right << std::setw(7)  << "Age"
              << std::right << std::setw(9)  << "Visits"
              << "   "
              << std::left  << std::setw(14) << "Last Visit"
              << std::right << std::setw(15) << "Total Fee (Rs.)" << "\n";
    std::cout << "----------------------------------------------------------------------------------\n";

    for (int i = 0; i < patientCount; i++) {
        int visits = patients[i].getVisitCount();
        std::string lastVisitStr = (visits > 0)
            ? formatDate(patients[i].getVisit(visits - 1).visitDate)
            : "N/A";

        std::cout << std::left
                  << std::setw(10) << patients[i].getId()
                  << std::setw(24) << fitText(patients[i].getName(), 22)
                  << std::right << std::setw(7)  << patients[i].getAge()
                  << std::right << std::setw(9)  << visits
                  << "   "
                  << std::left  << std::setw(14) << lastVisitStr
                  << std::right << std::setw(15) << std::fixed << std::setprecision(2)
                  << patients[i].calculateTotalFee()
                  << "\n";
    }

    std::cout << "----------------------------------------------------------------------------------\n";
    std::cout << "Total Registered Patients: " << patientCount << "\n";
    std::cout << "==================================================================================\n";
}

bool HistoryManager::patientExists(int id) const {
    return findPatientIndex(id) != -1;
}

int HistoryManager::getPatientCount() const {
    return patientCount;
}
