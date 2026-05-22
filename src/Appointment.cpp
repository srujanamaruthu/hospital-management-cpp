#include "Appointment.h"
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

Appointment::Appointment() : appointmentId(0), patientId(0), doctorId(0), status("Scheduled") {}

Appointment::Appointment(int appointmentId, int patientId, int doctorId, 
                         std::string date, std::string time, std::string status)
    : appointmentId(appointmentId), patientId(patientId), doctorId(doctorId), 
      date(date), time(time), status(status) {}

// Getters
int Appointment::getAppointmentId() const { return appointmentId; }
int Appointment::getPatientId() const { return patientId; }
int Appointment::getDoctorId() const { return doctorId; }
std::string Appointment::getDate() const { return date; }
std::string Appointment::getTime() const { return time; }
std::string Appointment::getStatus() const { return status; }

// Setters
void Appointment::setStatus(const std::string& status) { this->status = status; }
void Appointment::setDate(const std::string& date) { this->date = date; }
void Appointment::setTime(const std::string& time) { this->time = time; }

// Display Appointment as a row with joined patient and doctor names, coloring status
void Appointment::displayRow(const std::string& patientName, const std::string& doctorName) const {
    std::string statusColor = Console::RESET;
    if (status == "Scheduled") {
        statusColor = Console::CYAN;
    } else if (status == "Completed") {
        statusColor = Console::GREEN;
    } else if (status == "Cancelled") {
        statusColor = Console::RED;
    }

    std::cout << "| " << std::left << std::setw(6) << appointmentId 
              << "| " << std::left << std::setw(20) << (patientName.length() > 18 ? patientName.substr(0, 16) + ".." : patientName)
              << "| " << std::left << std::setw(20) << (doctorName.length() > 18 ? doctorName.substr(0, 16) + ".." : doctorName)
              << "| " << std::left << std::setw(12) << date 
              << "| " << std::left << std::setw(8) << time 
              << "| " << statusColor << std::left << std::setw(11) << status << Console::RESET << " |\n";
}

// Serialize
std::string Appointment::toCSV() const {
    return std::to_string(appointmentId) + "|" + std::to_string(patientId) + "|" + 
           std::to_string(doctorId) + "|" + date + "|" + time + "|" + status;
}

// Deserialize
Appointment Appointment::fromCSV(const std::string& csvLine) {
    std::vector<std::string> tokens = split(csvLine, '|');
    if (tokens.size() >= 6) {
        int appointmentId = std::stoi(tokens[0]);
        int patientId = std::stoi(tokens[1]);
        int doctorId = std::stoi(tokens[2]);
        std::string date = tokens[3];
        std::string time = tokens[4];
        std::string status = tokens[5];
        return Appointment(appointmentId, patientId, doctorId, date, time, status);
    }
    return Appointment();
}
