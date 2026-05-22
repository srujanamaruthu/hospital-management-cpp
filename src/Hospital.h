#ifndef HOSPITAL_H
#define HOSPITAL_H

#include <vector>
#include <string>
#include "Patient.h"
#include "Doctor.h"
#include "Appointment.h"
#include "Billing.h"

class Hospital {
private:
    std::vector<Patient> patients;
    std::vector<Doctor> doctors;
    std::vector<Appointment> appointments;
    std::vector<Billing> billings;

    // Next ID counters (automatically generated)
    int nextPatientId;
    int nextDoctorId;
    int nextAppointmentId;
    int nextBillId;

    // File paths
    const std::string PATIENTS_FILE = "data/patients.csv";
    const std::string DOCTORS_FILE = "data/doctors.csv";
    const std::string APPOINTMENTS_FILE = "data/appointments.csv";
    const std::string BILLINGS_FILE = "data/billings.csv";

    // Helper folder creator
    void ensureDataDirectoryExists();

    // ID lookup helpers
    Patient* getPatientById(int id);
    Doctor* getDoctorById(int id);
    Appointment* getAppointmentById(int id);
    Billing* getBillById(int id);

public:
    Hospital();
    ~Hospital();

    // Data persistence
    void loadAllData();
    void saveAllData();

    // Patient Operations
    void registerPatient();
    void viewPatients() const;
    void searchPatient() const;
    void editPatient();

    // Doctor Operations
    void onboardDoctor();
    void viewDoctors() const;
    void searchDoctor() const;
    void editDoctor();

    // Appointment Operations
    void bookAppointment();
    void viewAppointments() const;
    void cancelAppointment();

    // Billing Operations
    void generateBill();
    void recordPayment();
    void viewBills() const;
    void viewBillingSummary() const;
};

#endif // HOSPITAL_H
