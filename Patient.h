#ifndef PATIENT_H
#define PATIENT_H

#include "Visit.h"
#include <string>

const int MAX_VISITS = 50;

// Class representing a clinic patient and their array of medical visits
class Patient {
private:
    int id;
    std::string name;
    int age;
    Visit visits[MAX_VISITS]; // Array of Visit structures
    int visitCount;

public:
    Patient();
    Patient(int id, const std::string& name, int age);

    // Getters
    int getId() const;
    std::string getName() const;
    int getAge() const;
    int getVisitCount() const;
    Visit getVisit(int index) const;

    // Visit management and calculations
    void addVisit(const Visit& visit);
    double calculateTotalFee() const;

    // Display methods
    void displayProfile() const;
    void displayHistory() const;
};

#endif // PATIENT_H
