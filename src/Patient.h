#ifndef PATIENT_H
#define PATIENT_H

#include <string>
#include <iostream>

class Patient {
private:
    int id;
    std::string name;
    int age;
    std::string gender;
    std::string contact;
    std::string bloodGroup;
    std::string medicalHistory;

public:
    Patient();
    Patient(int id, std::string name, int age, std::string gender, 
            std::string contact, std::string bloodGroup, std::string medicalHistory);

    // Getters
    int getId() const;
    std::string getName() const;
    int getAge() const;
    std::string getGender() const;
    std::string getContact() const;
    std::string getBloodGroup() const;
    std::string getMedicalHistory() const;

    // Setters
    void setName(const std::string& name);
    void setAge(int age);
    void setGender(const std::string& gender);
    void setContact(const std::string& contact);
    void setBloodGroup(const std::string& bloodGroup);
    void setMedicalHistory(const std::string& medicalHistory);

    // Display
    void displayCard() const;
    void displayRow() const;

    // Serialization (using '|' as delimiter for robust parsing)
    std::string toCSV() const;
    static Patient fromCSV(const std::string& csvLine);
};

#endif // PATIENT_H
