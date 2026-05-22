#include "Patient.h"
#include "ConsoleUtils.h"
#include <sstream>
#include <vector>
#include <iomanip>

// Helper to split a string by delimiter
static std::vector<std::string> split(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(s);
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

Patient::Patient() : id(0), age(0) {}

Patient::Patient(int id, std::string name, int age, std::string gender, 
                 std::string contact, std::string bloodGroup, std::string medicalHistory)
    : id(id), name(name), age(age), gender(gender), 
      contact(contact), bloodGroup(bloodGroup), medicalHistory(medicalHistory) {}

// Getters
int Patient::getId() const { return id; }
std::string Patient::getName() const { return name; }
int Patient::getAge() const { return age; }
std::string Patient::getGender() const { return gender; }
std::string Patient::getContact() const { return contact; }
std::string Patient::getBloodGroup() const { return bloodGroup; }
std::string Patient::getMedicalHistory() const { return medicalHistory; }

// Setters
void Patient::setName(const std::string& name) { this->name = name; }
void Patient::setAge(int age) { this->age = age; }
void Patient::setGender(const std::string& gender) { this->gender = gender; }
void Patient::setContact(const std::string& contact) { this->contact = contact; }
void Patient::setBloodGroup(const std::string& bloodGroup) { this->bloodGroup = bloodGroup; }
void Patient::setMedicalHistory(const std::string& medicalHistory) { this->medicalHistory = medicalHistory; }

// Display Patient details in a beautiful card format
void Patient::displayCard() const {
    std::cout << Console::CYAN << "+--------------------------------------------------+\n" << Console::RESET;
    std::cout << Console::CYAN << "| " << Console::YELLOW << Console::BOLD << "PATIENT RECORD ID: " << std::left << std::setw(28) << id << Console::CYAN << "|\n" << Console::RESET;
    std::cout << Console::CYAN << "+--------------------------------------------------+\n" << Console::RESET;
    std::cout << Console::CYAN << "| Name:      " << Console::WHITE << std::left << std::setw(38) << name << Console::CYAN << "|\n";
    std::cout << Console::CYAN << "| Age/Sex:   " << Console::WHITE << std::left << std::setw(38) << (std::to_string(age) + " / " + gender) << Console::CYAN << "|\n";
    std::cout << Console::CYAN << "| Contact:   " << Console::WHITE << std::left << std::setw(38) << contact << Console::CYAN << "|\n";
    std::cout << Console::CYAN << "| Blood Gp:  " << Console::WHITE << std::left << std::setw(38) << bloodGroup << Console::CYAN << "|\n";
    std::cout << Console::CYAN << "| History:   " << Console::WHITE << std::left << std::setw(38) << (medicalHistory.length() > 35 ? medicalHistory.substr(0, 32) + "..." : medicalHistory) << Console::CYAN << "|\n";
    std::cout << Console::CYAN << "+--------------------------------------------------+\n" << Console::RESET;
}

// Display Patient details as a row in a tabular format
void Patient::displayRow() const {
    std::cout << "| " << std::left << std::setw(6) << id 
              << "| " << std::left << std::setw(22) << (name.length() > 20 ? name.substr(0, 18) + ".." : name)
              << "| " << std::left << std::setw(5) << age 
              << "| " << std::left << std::setw(8) << gender 
              << "| " << std::left << std::setw(13) << contact 
              << "| " << std::left << std::setw(8) << bloodGroup << " |\n";
}

// Serialize to CSV format using '|' delimiter
std::string Patient::toCSV() const {
    return std::to_string(id) + "|" + name + "|" + std::to_string(age) + "|" + 
           gender + "|" + contact + "|" + bloodGroup + "|" + medicalHistory;
}

// Deserialize from CSV format
Patient Patient::fromCSV(const std::string& csvLine) {
    std::vector<std::string> tokens = split(csvLine, '|');
    if (tokens.size() >= 7) {
        int id = std::stoi(tokens[0]);
        std::string name = tokens[1];
        int age = std::stoi(tokens[2]);
        std::string gender = tokens[3];
        std::string contact = tokens[4];
        std::string bloodGroup = tokens[5];
        std::string medicalHistory = tokens[6];
        return Patient(id, name, age, gender, contact, bloodGroup, medicalHistory);
    }
    return Patient();
}
