#include "Doctor.h"
#include "ConsoleUtils.h"
#include <sstream>
#include <vector>
#include <iomanip>

static std::vector<std::string> split(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(s);
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

Doctor::Doctor() : id(0), fees(0.0), isAvailable(true) {}

Doctor::Doctor(int id, std::string name, std::string specialization, 
               std::string contact, double fees, bool isAvailable)
    : id(id), name(name), specialization(specialization), 
      contact(contact), fees(fees), isAvailable(isAvailable) {}

// Getters
int Doctor::getId() const { return id; }
std::string Doctor::getName() const { return name; }
std::string Doctor::getSpecialization() const { return specialization; }
std::string Doctor::getContact() const { return contact; }
double Doctor::getFees() const { return fees; }
bool Doctor::getAvailability() const { return isAvailable; }

// Setters
void Doctor::setName(const std::string& name) { this->name = name; }
void Doctor::setSpecialization(const std::string& specialization) { this->specialization = specialization; }
void Doctor::setContact(const std::string& contact) { this->contact = contact; }
void Doctor::setFees(double fees) { this->fees = fees; }
void Doctor::setAvailability(bool isAvailable) { this->isAvailable = isAvailable; }

// Display Doctor details in card format
void Doctor::displayCard() const {
    std::cout << Console::CYAN << "+--------------------------------------------------+\n" << Console::RESET;
    std::cout << Console::CYAN << "| " << Console::YELLOW << Console::BOLD << "DOCTOR RECORD ID: " << std::left << std::setw(29) << id << Console::CYAN << "|\n" << Console::RESET;
    std::cout << Console::CYAN << "+--------------------------------------------------+\n" << Console::RESET;
    std::cout << Console::CYAN << "| Name:      " << Console::WHITE << std::left << std::setw(38) << name << Console::CYAN << "|\n";
    std::cout << Console::CYAN << "| Specialty: " << Console::WHITE << std::left << std::setw(38) << specialization << Console::CYAN << "|\n";
    std::cout << Console::CYAN << "| Contact:   " << Console::WHITE << std::left << std::setw(38) << contact << Console::CYAN << "|\n";
    std::cout << Console::CYAN << "| Fees:      " << Console::WHITE << "$" << std::left << std::setw(37) << std::fixed << std::setprecision(2) << fees << Console::CYAN << "|\n";
    std::cout << Console::CYAN << "| Available: " << (isAvailable ? Console::GREEN + "YES" : Console::RED + "NO ") 
              << Console::CYAN << "                                    |\n";
    std::cout << Console::CYAN << "+--------------------------------------------------+\n" << Console::RESET;
}

// Display Doctor details as a row in a tabular format
void Doctor::displayRow() const {
    std::cout << "| " << std::left << std::setw(6) << id 
              << "| " << std::left << std::setw(22) << (name.length() > 20 ? name.substr(0, 18) + ".." : name)
              << "| " << std::left << std::setw(18) << (specialization.length() > 16 ? specialization.substr(0, 14) + ".." : specialization) 
              << "| " << std::left << std::setw(13) << contact 
              << "| $" << std::left << std::setw(8) << std::fixed << std::setprecision(2) << fees 
              << "| " << (isAvailable ? Console::GREEN + "Available" : Console::RED + "Busy     ") << Console::RESET << " |\n";
}

// Serialize to CSV
std::string Doctor::toCSV() const {
    return std::to_string(id) + "|" + name + "|" + specialization + "|" + 
           contact + "|" + std::to_string(fees) + "|" + (isAvailable ? "1" : "0");
}

// Deserialize from CSV
Doctor Doctor::fromCSV(const std::string& csvLine) {
    std::vector<std::string> tokens = split(csvLine, '|');
    if (tokens.size() >= 6) {
        int id = std::stoi(tokens[0]);
        std::string name = tokens[1];
        std::string specialization = tokens[2];
        std::string contact = tokens[3];
        double fees = std::stod(tokens[4]);
        bool isAvailable = (tokens[5] == "1");
        return Doctor(id, name, specialization, contact, fees, isAvailable);
    }
    return Doctor();
}
