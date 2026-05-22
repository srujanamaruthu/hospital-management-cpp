#include "Billing.h"
#include "ConsoleUtils.h"
#include <sstream>
#include <vector>
#include <iomanip>

static std::vector<std::string> split(const std::string &s, char delimiter)
{
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(s);
    while (std::getline(tokenStream, token, delimiter))
    {
        tokens.push_back(token);
    }
    return tokens;
}

Billing::Billing() : billId(0), patientId(0), consultationFee(0.0), roomCharges(0.0), medicineCharges(0.0), total(0.0), isPaid(false) {}

Billing::Billing(int billId, int patientId, double consultationFee,
                 double roomCharges, double medicineCharges, bool isPaid)
    : billId(billId), patientId(patientId), consultationFee(consultationFee),
      roomCharges(roomCharges), medicineCharges(medicineCharges), isPaid(isPaid)
{
    total = consultationFee + roomCharges + medicineCharges;
}

// Getters
int Billing::getBillId() const { return billId; }
int Billing::getPatientId() const { return patientId; }
double Billing::getConsultationFee() const { return consultationFee; }
double Billing::getRoomCharges() const { return roomCharges; }
double Billing::getMedicineCharges() const { return medicineCharges; }
double Billing::getTotal() const { return total; }
bool Billing::getPaymentStatus() const { return isPaid; }

// Setters
void Billing::setPaymentStatus(bool isPaid) { this->isPaid = isPaid; }
void Billing::setCharges(double consultationFee, double roomCharges, double medicineCharges)
{
    this->consultationFee = consultationFee;
    this->roomCharges = roomCharges;
    this->medicineCharges = medicineCharges;
    this->total = consultationFee + roomCharges + medicineCharges;
}

// Print a gorgeous receipt/invoice card
void Billing::printInvoice(const std::string &patientName) const
{
    std::string doubleSeparator(50, '=');
    std::string singleSeparator(50, '-');

    std::cout << Console::CYAN << doubleSeparator << Console::RESET << "\n";
    std::cout << Console::MAGENTA << Console::BOLD << "                 INVOICE / RECEIPT" << Console::RESET << "\n";
    std::cout << Console::CYAN << doubleSeparator << Console::RESET << "\n";
    std::cout << Console::BLUE << " Invoice ID:    " << Console::WHITE << billId << "\n";
    std::cout << Console::BLUE << " Patient Name:  " << Console::WHITE << patientName << "\n";
    std::cout << Console::BLUE << " Patient ID:    " << Console::WHITE << patientId << "\n";
    std::cout << Console::CYAN << singleSeparator << Console::RESET << "\n";
    std::cout << Console::BOLD << " Description                     Amount ($)" << Console::RESET << "\n";
    std::cout << Console::CYAN << singleSeparator << Console::RESET << "\n";
    std::cout << " Consultation Fees:              " << std::right << std::setw(10) << std::fixed << std::setprecision(2) << consultationFee << "\n";
    std::cout << " Room Charges:                   " << std::right << std::setw(10) << roomCharges << "\n";
    std::cout << " Medicine Charges:               " << std::right << std::setw(10) << medicineCharges << "\n";
    std::cout << Console::CYAN << singleSeparator << Console::RESET << "\n";
    std::cout << Console::BOLD << " TOTAL AMOUNT:                   " << Console::GREEN << "$" << std::right << std::setw(9) << total << Console::RESET << "\n";
    std::cout << Console::CYAN << singleSeparator << Console::RESET << "\n";
    std::cout << " Payment Status:                 "
              << (isPaid ? Console::GREEN + Console::BOLD + "PAID" : Console::RED + Console::BOLD + "PENDING") << Console::RESET << "\n";
}

// Print invoice row for tabular billing listing
void Billing::displayRow(const std::string &patientName) const
{
    std::cout << "| " << std::left << std::setw(7) << billId
              << "| " << std::left << std::setw(20) << (patientName.length() > 18 ? patientName.substr(0, 16) + ".." : patientName)
              << "| $" << std::left << std::setw(13) << std::fixed << std::setprecision(2) << consultationFee
              << "| $" << std::left << std::setw(11) << roomCharges
              << "| $" << std::left << std::setw(13) << medicineCharges
              << "| $" << Console::GREEN << Console::BOLD << std::left << std::setw(10) << total << Console::RESET
              << "| " << (isPaid ? Console::GREEN + "Paid   " : Console::RED + "Pending") << Console::RESET << " |\n";
}

// Serialize
std::string Billing::toCSV() const
{
    return std::to_string(billId) + "|" + std::to_string(patientId) + "|" +
           std::to_string(consultationFee) + "|" + std::to_string(roomCharges) + "|" +
           std::to_string(medicineCharges) + "|" + (isPaid ? "1" : "0");
}

// Deserialize
Billing Billing::fromCSV(const std::string &csvLine)
{
    std::vector<std::string> tokens = split(csvLine, '|');
    if (tokens.size() >= 6)
    {
        int billId = std::stoi(tokens[0]);
        int patientId = std::stoi(tokens[1]);
        double consultationFee = std::stod(tokens[2]);
        double roomCharges = std::stod(tokens[3]);
        double medicineCharges = std::stod(tokens[4]);
        bool isPaid = (tokens[5] == "1");
        return Billing(billId, patientId, consultationFee, roomCharges, medicineCharges, isPaid);
    }
    return Billing();
}
