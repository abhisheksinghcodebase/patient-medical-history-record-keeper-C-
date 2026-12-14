#ifndef HISTORY_MANAGER_H
#define HISTORY_MANAGER_H

#include "Patient.h"
#include <string>

const int MAX_PATIENTS = 100;

// Class responsible for managing all patients, analytics, and file persistence
class HistoryManager {
private:
    Patient patients[MAX_PATIENTS]; // Array of Patient objects
    int patientCount;
    std::string dataFile;

    int findPatientIndex(int id) const;
    void validateVisit(const Visit& visit) const;
    void appendRecordToFile(const Patient& patient, const Visit& visit) const;
    Visit parseLineToRecord(const std::string& line, int& outId, std::string& outName, int& outAge) const;

public:
    explicit HistoryManager(const std::string& filename = "patients.txt");

    // File operations
    void loadFromFile();

    // Core features
    void registerNewPatient(int id, const std::string& name, int age, const Visit& firstVisit);
    void addVisitToPatient(int id, const Visit& visit);
    void viewPatientHistory(int id) const;
    void searchPatient(int id) const;
    void findMostFrequentDiagnosis() const;
    void calculateTotalFees() const;
    void displayAllPatients() const;

    // Helper queries
    bool patientExists(int id) const;
    int getPatientCount() const;
};

#endif // HISTORY_MANAGER_H
