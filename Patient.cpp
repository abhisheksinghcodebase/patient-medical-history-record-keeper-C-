#include "Patient.h"
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace {
// Fits text into a fixed table column width without breaking alignment
std::string fitColumn(const std::string& text, size_t maxWidth) {
    if (text.length() <= maxWidth) {
        return text;
    }
    if (maxWidth <= 3) {
        return text.substr(0, maxWidth);
    }
    return text.substr(0, maxWidth - 3) + "...";
}
} // namespace

Patient::Patient() : id(0), name(""), age(0), visitCount(0) {}

Patient::Patient(int id, const std::string& name, int age)
    : id(id), name(name), age(age), visitCount(0) {
    if (id <= 0) {
        throw std::invalid_argument("Patient ID must be a positive integer.");
    }
    if (name.empty()) {
        throw std::invalid_argument("Patient name cannot be empty.");
    }
    if (age < 0 || age > 120) {
        throw std::invalid_argument("Patient age must be between 0 and 120.");
    }
}

int Patient::getId() const {
    return id;
}

std::string Patient::getName() const {
    return name;
}

int Patient::getAge() const {
    return age;
}

int Patient::getVisitCount() const {
    return visitCount;
}

Visit Patient::getVisit(int index) const {
    if (index < 0 || index >= visitCount) {
        throw std::out_of_range("Visit index out of range.");
    }
    return visits[index];
}

void Patient::addVisit(const Visit& visit) {
    if (visitCount >= MAX_VISITS) {
        throw std::runtime_error("Maximum visit limit reached for this patient.");
    }
    if (!isValidDate(visit.visitDate)) {
        throw std::invalid_argument("Invalid visit date.");
    }
    if (visit.diagnosis.empty()) {
        throw std::invalid_argument("Diagnosis cannot be empty.");
    }
    if (visit.medicines.empty()) {
        throw std::invalid_argument("Prescribed medicines cannot be empty.");
    }
    if (visit.feePaid < 0.0) {
        throw std::invalid_argument("Consultation fee cannot be negative.");
    }

    visits[visitCount] = visit;
    visitCount++;
}

double Patient::calculateTotalFee() const {
    double total = 0.0;
    for (int i = 0; i < visitCount; i++) {
        total += visits[i].feePaid;
    }
    return total;
}

void Patient::displayProfile() const {
    std::cout << "\n------------------------------------------------------------\n";
    std::cout << "                      PATIENT DETAILS                       \n";
    std::cout << "------------------------------------------------------------\n";
    std::cout << std::left
              << std::setw(20) << "Patient ID" << ": " << id << "\n"
              << std::setw(20) << "Patient Name" << ": " << name << "\n"
              << std::setw(20) << "Age" << ": " << age << " years\n"
              << std::setw(20) << "Total Visits" << ": " << visitCount << "\n";

    if (visitCount > 0) {
        const Visit& latest = visits[visitCount - 1];
        std::cout << std::setw(20) << "Latest Visit Date" << ": " << formatDate(latest.visitDate) << "\n"
                  << std::setw(20) << "Latest Diagnosis" << ": " << latest.diagnosis << "\n";
    }

    std::cout << std::setw(20) << "Total Fee Paid" << ": Rs. "
              << std::fixed << std::setprecision(2) << calculateTotalFee() << "\n";
    std::cout << "------------------------------------------------------------\n";
}

void Patient::displayHistory() const {
    std::cout << "\n=======================================================================================\n";
    std::cout << "                         PATIENT MEDICAL HISTORY REPORT\n";
    std::cout << "=======================================================================================\n";
    std::cout << "Patient ID   : " << id << "\n"
              << "Patient Name : " << name << "\n"
              << "Age          : " << age << " years\n"
              << "Total Visits : " << visitCount << "\n";
    std::cout << "---------------------------------------------------------------------------------------\n";

    if (visitCount == 0) {
        std::cout << "No medical visits recorded for this patient.\n";
        std::cout << "=======================================================================================\n";
        return;
    }

    std::cout << std::left
              << std::setw(5)  << "No."
              << std::setw(14) << "Visit Date"
              << std::setw(24) << "Diagnosis"
              << std::setw(32) << "Prescribed Medicines"
              << std::right << std::setw(12) << "Fee (Rs.)" << "\n";
    std::cout << "---------------------------------------------------------------------------------------\n";

    for (int i = 0; i < visitCount; i++) {
        std::cout << std::left
                  << std::setw(5)  << (i + 1)
                  << std::setw(14) << formatDate(visits[i].visitDate)
                  << std::setw(24) << fitColumn(visits[i].diagnosis, 22)
                  << std::setw(32) << fitColumn(visits[i].medicines, 30)
                  << std::right << std::setw(12) << std::fixed << std::setprecision(2) << visits[i].feePaid
                  << "\n";
    }

    std::cout << "---------------------------------------------------------------------------------------\n";
    std::cout << std::left << std::setw(75) << "Total Consultation Fees Paid:"
              << std::right << std::setw(12) << std::fixed << std::setprecision(2) << calculateTotalFee()
              << "\n";
    std::cout << "=======================================================================================\n";
}
