#ifndef DOCTOR_H
#define DOCTOR_H

#include <string>
#include <iostream>

class Doctor {
private:
    int id;
    std::string name;
    std::string specialization;
    std::string contact;
    double fees;
    bool isAvailable;

public:
    Doctor();
    Doctor(int id, std::string name, std::string specialization, 
           std::string contact, double fees, bool isAvailable);

    // Getters
    int getId() const;
    std::string getName() const;
    std::string getSpecialization() const;
    std::string getContact() const;
    double getFees() const;
    bool getAvailability() const;

    // Setters
    void setName(const std::string& name);
    void setSpecialization(const std::string& specialization);
    void setContact(const std::string& contact);
    void setFees(double fees);
    void setAvailability(bool isAvailable);

    // Display
    void displayCard() const;
    void displayRow() const;

    // Serialization
    std::string toCSV() const;
    static Doctor fromCSV(const std::string& csvLine);
};

#endif // DOCTOR_H
