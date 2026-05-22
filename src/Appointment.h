#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <string>
#include <iostream>

class Appointment {
private:
    int appointmentId;
    int patientId;
    int doctorId;
    std::string date;
    std::string time;
    std::string status; // "Scheduled", "Completed", "Cancelled"

public:
    Appointment();
    Appointment(int appointmentId, int patientId, int doctorId, 
                std::string date, std::string time, std::string status);

    // Getters
    int getAppointmentId() const;
    int getPatientId() const;
    int getDoctorId() const;
    std::string getDate() const;
    std::string getTime() const;
    std::string getStatus() const;

    // Setters
    void setStatus(const std::string& status);
    void setDate(const std::string& date);
    void setTime(const std::string& time);

    // Display
    void displayRow(const std::string& patientName, const std::string& doctorName) const;

    // Serialization
    std::string toCSV() const;
    static Appointment fromCSV(const std::string& csvLine);
};

#endif // APPOINTMENT_H
