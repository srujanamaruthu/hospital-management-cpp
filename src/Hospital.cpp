#include "Hospital.h"
#include "ConsoleUtils.h"
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <algorithm>

namespace fs = std::filesystem;

Hospital::Hospital()
    : nextPatientId(101), nextDoctorId(201), nextAppointmentId(501), nextBillId(901)
{
    ensureDataDirectoryExists();
    loadAllData();
}

Hospital::~Hospital()
{
    saveAllData();
}

void Hospital::ensureDataDirectoryExists()
{
    try
    {
        if (!fs::exists("data"))
        {
            fs::create_directory("data");
        }
    }
    catch (...)
    {
        // Safe fallback if filesystem access is restricted
    }
}

// ==========================================
// ID Lookup Helpers
// ==========================================

Patient *Hospital::getPatientById(int id)
{
    for (auto &patient : patients)
    {
        if (patient.getId() == id)
            return &patient;
    }
    return nullptr;
}

Doctor *Hospital::getDoctorById(int id)
{
    for (auto &doctor : doctors)
    {
        if (doctor.getId() == id)
            return &doctor;
    }
    return nullptr;
}

Appointment *Hospital::getAppointmentById(int id)
{
    for (auto &appt : appointments)
    {
        if (appt.getAppointmentId() == id)
            return &appt;
    }
    return nullptr;
}

Billing *Hospital::getBillById(int id)
{
    for (auto &bill : billings)
    {
        if (bill.getBillId() == id)
            return &bill;
    }
    return nullptr;
}

// ==========================================
// Data Persistence (CSV Loading/Saving)
// ==========================================

void Hospital::loadAllData()
{
    std::string line;

    // Load Patients
    std::ifstream patFile(PATIENTS_FILE);
    if (patFile.is_open())
    {
        patients.clear();
        while (std::getline(patFile, line))
        {
            if (line.empty())
                continue;
            Patient p = Patient::fromCSV(line);
            if (p.getId() > 0)
            {
                patients.push_back(p);
                nextPatientId = std::max(nextPatientId, p.getId() + 1);
            }
        }
        patFile.close();
    }

    // Load Doctors
    std::ifstream docFile(DOCTORS_FILE);
    if (docFile.is_open())
    {
        doctors.clear();
        while (std::getline(docFile, line))
        {
            if (line.empty())
                continue;
            Doctor d = Doctor::fromCSV(line);
            if (d.getId() > 0)
            {
                doctors.push_back(d);
                nextDoctorId = std::max(nextDoctorId, d.getId() + 1);
            }
        }
        docFile.close();
    }

    // Load Appointments
    std::ifstream apptFile(APPOINTMENTS_FILE);
    if (apptFile.is_open())
    {
        appointments.clear();
        while (std::getline(apptFile, line))
        {
            if (line.empty())
                continue;
            Appointment a = Appointment::fromCSV(line);
            if (a.getAppointmentId() > 0)
            {
                appointments.push_back(a);
                nextAppointmentId = std::max(nextAppointmentId, a.getAppointmentId() + 1);
            }
        }
        apptFile.close();
    }

    // Load Billings
    std::ifstream billFile(BILLINGS_FILE);
    if (billFile.is_open())
    {
        billings.clear();
        while (std::getline(billFile, line))
        {
            if (line.empty())
                continue;
            Billing b = Billing::fromCSV(line);
            if (b.getBillId() > 0)
            {
                billings.push_back(b);
                nextBillId = std::max(nextBillId, b.getBillId() + 1);
            }
        }
        billFile.close();
    }
}

void Hospital::saveAllData()
{
    ensureDataDirectoryExists();

    // Save Patients
    std::ofstream patFile(PATIENTS_FILE);
    if (patFile.is_open())
    {
        for (const auto &p : patients)
        {
            patFile << p.toCSV() << "\n";
        }
        patFile.close();
    }

    // Save Doctors
    std::ofstream docFile(DOCTORS_FILE);
    if (docFile.is_open())
    {
        for (const auto &d : doctors)
        {
            docFile << d.toCSV() << "\n";
        }
        docFile.close();
    }

    // Save Appointments
    std::ofstream apptFile(APPOINTMENTS_FILE);
    if (apptFile.is_open())
    {
        for (const auto &a : appointments)
        {
            apptFile << a.toCSV() << "\n";
        }
        apptFile.close();
    }

    // Save Billings
    std::ofstream billFile(BILLINGS_FILE);
    if (billFile.is_open())
    {
        for (const auto &b : billings)
        {
            billFile << b.toCSV() << "\n";
        }
        billFile.close();
    }
}

// ==========================================
// Patient Operations
// ==========================================

void Hospital::registerPatient()
{
    Console::printHeader("Register New Patient");

    std::string name = Console::getValidString("Enter Patient Name: ");
    int age = Console::getValidInt("Enter Patient Age: ", 0, 150);
    std::string gender = Console::getValidString("Enter Gender (Male/Female/Other): ");
    std::string contact = Console::getValidString("Enter Contact Number: ");
    std::string bloodGroup = Console::getValidString("Enter Blood Group (e.g. O+, A-): ");
    std::string history = Console::getValidString("Enter Medical History / Chief Complaint: ");

    Patient p(nextPatientId++, name, age, gender, contact, bloodGroup, history);
    patients.push_back(p);
    saveAllData();

    std::cout << "\n"
              << Console::GREEN << Console::BOLD << "Patient registered successfully! Assigned Patient ID: " << p.getId() << Console::RESET << "\n";
}

void Hospital::viewPatients() const
{
    Console::printHeader("All Registered Patients");

    if (patients.empty())
    {
        std::cout << Console::YELLOW << "No patient records found in the database.\n"
                  << Console::RESET;
        return;
    }

    std::string sep(75, '-');
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;
    std::cout << "| " << std::left << std::setw(6) << "ID"
              << "| " << std::left << std::setw(22) << "Name"
              << "| " << std::left << std::setw(5) << "Age"
              << "| " << std::left << std::setw(8) << "Gender"
              << "| " << std::left << std::setw(13) << "Contact"
              << "| " << std::left << std::setw(8) << "Blood Gp" << " |\n";
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;

    for (const auto &patient : patients)
    {
        patient.displayRow();
    }
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;
}

void Hospital::searchPatient() const
{
    Console::printHeader("Search Patient");
    if (patients.empty())
    {
        std::cout << Console::YELLOW << "No patients in the database to search.\n"
                  << Console::RESET;
        return;
    }

    std::cout << "Search Options:\n";
    std::cout << "1. Search by Patient ID\n";
    std::cout << "2. Search by Patient Name\n";
    int opt = Console::getValidInt("Select an option (1-2): ", 1, 2);

    if (opt == 1)
    {
        int id = Console::getValidInt("Enter Patient ID to search: ");
        bool found = false;
        for (const auto &p : patients)
        {
            if (p.getId() == id)
            {
                std::cout << "\n"
                          << Console::GREEN << "Patient record found:" << Console::RESET << "\n";
                p.displayCard();
                found = true;
                break;
            }
        }
        if (!found)
        {
            std::cout << "\n"
                      << Console::RED << "Patient with ID " << id << " not found.\n"
                      << Console::RESET;
        }
    }
    else
    {
        std::string searchName = Console::getValidString("Enter Patient Name (or part of it): ");
        std::transform(searchName.begin(), searchName.end(), searchName.begin(), ::tolower);
        bool found = false;

        for (const auto &p : patients)
        {
            std::string nameLower = p.getName();
            std::transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);
            if (nameLower.find(searchName) != std::string::npos)
            {
                std::cout << "\n"
                          << Console::GREEN << "Match found:" << Console::RESET << "\n";
                p.displayCard();
                found = true;
            }
        }
        if (!found)
        {
            std::cout << "\n"
                      << Console::RED << "No patient records match the search term.\n"
                      << Console::RESET;
        }
    }
}

void Hospital::editPatient()
{
    Console::printHeader("Edit Patient Record");
    if (patients.empty())
    {
        std::cout << Console::YELLOW << "No patient records to edit.\n"
                  << Console::RESET;
        return;
    }

    int id = Console::getValidInt("Enter Patient ID to edit: ");
    Patient *p = getPatientById(id);

    if (p == nullptr)
    {
        std::cout << Console::RED << "Patient record not found.\n"
                  << Console::RESET;
        return;
    }

    std::cout << "\n"
              << Console::YELLOW << "Current Record:" << Console::RESET << "\n";
    p->displayCard();

    std::cout << "\n"
              << Console::YELLOW << "Leave field empty or enter standard input to modify.\n"
              << Console::RESET;

    if (Console::getYesNo("Do you want to edit Name?"))
    {
        p->setName(Console::getValidString("Enter New Name: "));
    }
    if (Console::getYesNo("Do you want to edit Age?"))
    {
        p->setAge(Console::getValidInt("Enter New Age: ", 0, 150));
    }
    if (Console::getYesNo("Do you want to edit Gender?"))
    {
        p->setGender(Console::getValidString("Enter New Gender: "));
    }
    if (Console::getYesNo("Do you want to edit Contact Number?"))
    {
        p->setContact(Console::getValidString("Enter New Contact: "));
    }
    if (Console::getYesNo("Do you want to edit Blood Group?"))
    {
        p->setBloodGroup(Console::getValidString("Enter New Blood Group: "));
    }
    if (Console::getYesNo("Do you want to edit Medical History?"))
    {
        p->setMedicalHistory(Console::getValidString("Enter New Medical History: "));
    }

    saveAllData();
    std::cout << "\n"
              << Console::GREEN << Console::BOLD << "Patient record updated successfully!" << Console::RESET << "\n";
}

// ==========================================
// Doctor Operations
// ==========================================

void Hospital::onboardDoctor()
{
    Console::printHeader("Onboard New Doctor");

    std::string name = Console::getValidString("Enter Doctor Name: Dr. ");
    name = "Dr. " + name;
    std::string specialty = Console::getValidString("Enter Specialization (e.g. Cardiologist): ");
    std::string contact = Console::getValidString("Enter Contact Number: ");
    double fees = Console::getValidDouble("Enter Consultation Fees ($): ", 0.0, 10000.0);

    Doctor d(nextDoctorId++, name, specialty, contact, fees, true);
    doctors.push_back(d);
    saveAllData();

    std::cout << "\n"
              << Console::GREEN << Console::BOLD << "Doctor onboarded successfully! Assigned Doctor ID: " << d.getId() << Console::RESET << "\n";
}

void Hospital::viewDoctors() const
{
    Console::printHeader("Our Medical Staff / Doctors");

    if (doctors.empty())
    {
        std::cout << Console::YELLOW << "No doctor records found in the database.\n"
                  << Console::RESET;
        return;
    }

    std::string sep(82, '-');
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;
    std::cout << "| " << std::left << std::setw(6) << "ID"
              << "| " << std::left << std::setw(22) << "Name"
              << "| " << std::left << std::setw(18) << "Specialty"
              << "| " << std::left << std::setw(13) << "Contact"
              << "| " << std::left << std::setw(9) << "Fees"
              << "| " << std::left << std::setw(9) << "Availability" << " |\n";
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;

    for (const auto &doctor : doctors)
    {
        doctor.displayRow();
    }
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;
}

void Hospital::searchDoctor() const
{
    Console::printHeader("Search Doctor");
    if (doctors.empty())
    {
        std::cout << Console::YELLOW << "No doctors in the database to search.\n"
                  << Console::RESET;
        return;
    }

    std::cout << "Search Options:\n";
    std::cout << "1. Search by Doctor ID\n";
    std::cout << "2. Search by Doctor Name / Specialization\n";
    int opt = Console::getValidInt("Select an option (1-2): ", 1, 2);

    if (opt == 1)
    {
        int id = Console::getValidInt("Enter Doctor ID: ");
        bool found = false;
        for (const auto &d : doctors)
        {
            if (d.getId() == id)
            {
                std::cout << "\n"
                          << Console::GREEN << "Doctor record found:" << Console::RESET << "\n";
                d.displayCard();
                found = true;
                break;
            }
        }
        if (!found)
        {
            std::cout << "\n"
                      << Console::RED << "Doctor with ID " << id << " not found.\n"
                      << Console::RESET;
        }
    }
    else
    {
        std::string term = Console::getValidString("Enter search term (name or specialty): ");
        std::transform(term.begin(), term.end(), term.begin(), ::tolower);
        bool found = false;

        for (const auto &d : doctors)
        {
            std::string nameLower = d.getName();
            std::string specLower = d.getSpecialization();
            std::transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);
            std::transform(specLower.begin(), specLower.end(), specLower.begin(), ::tolower);

            if (nameLower.find(term) != std::string::npos || specLower.find(term) != std::string::npos)
            {
                std::cout << "\n"
                          << Console::GREEN << "Match found:" << Console::RESET << "\n";
                d.displayCard();
                found = true;
            }
        }
        if (!found)
        {
            std::cout << "\n"
                      << Console::RED << "No doctor records matched the search term.\n"
                      << Console::RESET;
        }
    }
}

void Hospital::editDoctor()
{
    Console::printHeader("Edit Doctor Details");
    if (doctors.empty())
    {
        std::cout << Console::YELLOW << "No doctor records to edit.\n"
                  << Console::RESET;
        return;
    }

    int id = Console::getValidInt("Enter Doctor ID to edit: ");
    Doctor *d = getDoctorById(id);

    if (d == nullptr)
    {
        std::cout << Console::RED << "Doctor record not found.\n"
                  << Console::RESET;
        return;
    }

    std::cout << "\n"
              << Console::YELLOW << "Current Record:" << Console::RESET << "\n";
    d->displayCard();

    if (Console::getYesNo("Do you want to edit Name?"))
    {
        std::string name = Console::getValidString("Enter New Name: Dr. ");
        d->setName("Dr. " + name);
    }
    if (Console::getYesNo("Do you want to edit Specialization?"))
    {
        d->setSpecialization(Console::getValidString("Enter New Specialty: "));
    }
    if (Console::getYesNo("Do you want to edit Contact Number?"))
    {
        d->setContact(Console::getValidString("Enter New Contact: "));
    }
    if (Console::getYesNo("Do you want to edit Consultation Fees?"))
    {
        d->setFees(Console::getValidDouble("Enter New Fees ($): ", 0.0, 10000.0));
    }
    if (Console::getYesNo("Do you want to change Availability status?"))
    {
        bool avail = Console::getYesNo("Is the doctor available? ");
        d->setAvailability(avail);
    }

    saveAllData();
    std::cout << "\n"
              << Console::GREEN << Console::BOLD << "Doctor details updated successfully!" << Console::RESET << "\n";
}

// ==========================================
// Appointment Operations
// ==========================================

void Hospital::bookAppointment()
{
    Console::printHeader("Book Appointment");

    if (patients.empty())
    {
        std::cout << Console::RED << "Error: No patients registered yet. Register a patient first.\n"
                  << Console::RESET;
        return;
    }
    if (doctors.empty())
    {
        std::cout << Console::RED << "Error: No doctors onboarded yet. Onboard a doctor first.\n"
                  << Console::RESET;
        return;
    }

    int patId = Console::getValidInt("Enter Patient ID: ");
    Patient *patient = getPatientById(patId);
    if (patient == nullptr)
    {
        std::cout << Console::RED << "Error: Patient not found.\n"
                  << Console::RESET;
        return;
    }

    int docId = Console::getValidInt("Enter Doctor ID: ");
    Doctor *doctor = getDoctorById(docId);
    if (doctor == nullptr)
    {
        std::cout << Console::RED << "Error: Doctor not found.\n"
                  << Console::RESET;
        return;
    }

    if (!doctor->getAvailability())
    {
        std::cout << Console::YELLOW << "Warning: " << doctor->getName() << " is currently marked as unavailable.\n"
                  << Console::RESET;
        if (!Console::getYesNo("Do you want to proceed with booking anyway?"))
        {
            return;
        }
    }

    std::string date = Console::getValidString("Enter Appointment Date (DD/MM/YYYY): ");
    std::string time = Console::getValidString("Enter Appointment Time (e.g. 10:30 AM): ");

    Appointment appt(nextAppointmentId++, patId, docId, date, time, "Scheduled");
    appointments.push_back(appt);
    saveAllData();

    std::cout << "\n"
              << Console::GREEN << Console::BOLD << "Appointment booked successfully!\n"
              << Console::RESET;
    std::cout << "Appointment ID: " << Console::BOLD << appt.getAppointmentId() << Console::RESET << "\n";
    std::cout << "Patient:        " << patient->getName() << "\n";
    std::cout << "Doctor:         " << doctor->getName() << "\n";
}

void Hospital::viewAppointments() const
{
    Console::printHeader("Appointment Schedules");

    if (appointments.empty())
    {
        std::cout << Console::YELLOW << "No appointments scheduled.\n"
                  << Console::RESET;
        return;
    }

    std::string sep(86, '-');
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;
    std::cout << "| " << std::left << std::setw(6) << "ApptID"
              << "| " << std::left << std::setw(20) << "Patient Name"
              << "| " << std::left << std::setw(20) << "Doctor Name"
              << "| " << std::left << std::setw(12) << "Date"
              << "| " << std::left << std::setw(8) << "Time"
              << "| " << std::left << std::setw(11) << "Status" << " |\n";
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;

    for (const auto &appt : appointments)
    {
        // Resolve joined names dynamically
        std::string pName = "ID: " + std::to_string(appt.getPatientId());
        std::string dName = "ID: " + std::to_string(appt.getDoctorId());

        // We can do a cast-away-const or lookup directly using static-const searches
        for (const auto &p : patients)
        {
            if (p.getId() == appt.getPatientId())
            {
                pName = p.getName();
                break;
            }
        }
        for (const auto &d : doctors)
        {
            if (d.getId() == appt.getDoctorId())
            {
                dName = d.getName();
                break;
            }
        }

        appt.displayRow(pName, dName);
    }
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;
}

void Hospital::cancelAppointment()
{
    Console::printHeader("Cancel Appointment");
    if (appointments.empty())
    {
        std::cout << Console::YELLOW << "No scheduled appointments to cancel.\n"
                  << Console::RESET;
        return;
    }

    int apptId = Console::getValidInt("Enter Appointment ID to cancel: ");
    Appointment *appt = getAppointmentById(apptId);

    if (appt == nullptr)
    {
        std::cout << Console::RED << "Appointment not found.\n"
                  << Console::RESET;
        return;
    }

    if (appt->getStatus() == "Cancelled")
    {
        std::cout << Console::YELLOW << "This appointment is already marked as cancelled.\n"
                  << Console::RESET;
        return;
    }

    std::cout << "\n"
              << Console::YELLOW << "Are you sure you want to cancel this appointment?" << Console::RESET << "\n";
    if (Console::getYesNo("Confirm cancellation"))
    {
        appt->setStatus("Cancelled");
        saveAllData();
        std::cout << "\n"
                  << Console::GREEN << "Appointment successfully cancelled.\n"
                  << Console::RESET;
    }
}

// ==========================================
// Billing Operations
// ==========================================

void Hospital::generateBill()
{
    Console::printHeader("Generate Bill / Invoice");

    if (patients.empty())
    {
        std::cout << Console::RED << "Error: No patients registered.\n"
                  << Console::RESET;
        return;
    }

    int patId = Console::getValidInt("Enter Patient ID: ");
    Patient *patient = getPatientById(patId);
    if (patient == nullptr)
    {
        std::cout << Console::RED << "Error: Patient not found.\n"
                  << Console::RESET;
        return;
    }

    // Attempt to automatically lookup a doctor consultation fee
    double baseFee = 0.0;
    std::vector<int> associatedDocs;

    // Scan appointments for this patient to offer quick doctor fees
    for (const auto &appt : appointments)
    {
        if (appt.getPatientId() == patId && appt.getStatus() != "Cancelled")
        {
            associatedDocs.push_back(appt.getDoctorId());
        }
    }

    if (!associatedDocs.empty())
    {
        // Use the last active doctor appointment fee
        Doctor *doc = getDoctorById(associatedDocs.back());
        if (doc != nullptr)
        {
            baseFee = doc->getFees();
            std::cout << Console::YELLOW << "Auto-detected Consultation with " << doc->getName()
                      << ". Consultation Fee applied: $" << baseFee << "\n"
                      << Console::RESET;
        }
    }

    double consultFee = Console::getValidDouble("Confirm or Enter Consultation Fee ($): ", 0.0, 100000.0);
    double roomCharges = Console::getValidDouble("Enter Room / Ward Charges ($): ", 0.0, 100000.0);
    double medicineCharges = Console::getValidDouble("Enter Pharmacy / Medicine Charges ($): ", 0.0, 100000.0);

    bool isPaid = Console::getYesNo("Mark payment as PAID immediately?");

    Billing bill(nextBillId++, patId, consultFee, roomCharges, medicineCharges, isPaid);
    billings.push_back(bill);
    saveAllData();

    std::cout << "\n"
              << Console::GREEN << Console::BOLD << "Invoice generated successfully!" << Console::RESET << "\n\n";
    bill.printInvoice(patient->getName());
}

void Hospital::recordPayment()
{
    Console::printHeader("Record Bill Payment");
    if (billings.empty())
    {
        std::cout << Console::YELLOW << "No bills generated in the system yet.\n"
                  << Console::RESET;
        return;
    }

    int billId = Console::getValidInt("Enter Invoice/Bill ID: ");
    Billing *bill = getBillById(billId);

    if (bill == nullptr)
    {
        std::cout << Console::RED << "Invoice/Bill not found.\n"
                  << Console::RESET;
        return;
    }

    std::string pName = "Patient ID: " + std::to_string(bill->getPatientId());
    Patient *pat = getPatientById(bill->getPatientId());
    if (pat != nullptr)
    {
        pName = pat->getName();
    }

    bill->printInvoice(pName);

    if (bill->getPaymentStatus())
    {
        std::cout << "\n"
                  << Console::GREEN << "This bill is already fully PAID.\n"
                  << Console::RESET;
        return;
    }

    std::cout << "\n"
              << Console::YELLOW << "Do you want to record the payment of $" << bill->getTotal() << " now?" << Console::RESET << "\n";
    if (Console::getYesNo("Confirm payment"))
    {
        bill->setPaymentStatus(true);
        saveAllData();
        std::cout << "\n"
                  << Console::GREEN << Console::BOLD << "Payment recorded successfully! Invoice updated to PAID.\n"
                  << Console::RESET;
    }
}

void Hospital::viewBills() const
{
    Console::printHeader("All Billing Invoices");
    if (billings.empty())
    {
        std::cout << Console::YELLOW << "No invoices registered in the system.\n"
                  << Console::RESET;
        return;
    }

    std::string sep(98, '-');
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;
    std::cout << "| " << std::left << std::setw(7) << "BillID"
              << "| " << std::left << std::setw(20) << "Patient Name"
              << "| " << std::left << std::setw(14) << "Consult Fees"
              << "| " << std::left << std::setw(12) << "Room Fees"
              << "| " << std::left << std::setw(14) << "Medicine Fees"
              << "| " << std::left << std::setw(11) << "Total Bill"
              << "| " << std::left << std::setw(8) << "Status" << " |\n";
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;

    for (const auto &bill : billings)
    {
        std::string pName = "ID: " + std::to_string(bill.getPatientId());
        for (const auto &p : patients)
        {
            if (p.getId() == bill.getPatientId())
            {
                pName = p.getName();
                break;
            }
        }
        bill.displayRow(pName);
    }
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;
}

void Hospital::viewBillingSummary() const
{
    Console::printHeader("Hospital Billing Summary");
    if (billings.empty())
    {
        std::cout << Console::YELLOW << "No transactions on record.\n"
                  << Console::RESET;
        return;
    }

    double totalRevenue = 0.0;
    double collectedRevenue = 0.0;
    double pendingRevenue = 0.0;
    int paidCount = 0;
    int pendingCount = 0;

    for (const auto &bill : billings)
    {
        totalRevenue += bill.getTotal();
        if (bill.getPaymentStatus())
        {
            collectedRevenue += bill.getTotal();
            paidCount++;
        }
        else
        {
            pendingRevenue += bill.getTotal();
            pendingCount++;
        }
    }

    std::string sep(50, '=');
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;
    std::cout << Console::BOLD << " FINANCIAL REPORT SUMMARIES" << Console::RESET << "\n";
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;
    std::cout << " Total Invoices Generated:      " << Console::WHITE << billings.size() << "\n";
    std::cout << " Fully Paid Invoices:           " << Console::GREEN << paidCount << Console::RESET << "\n";
    std::cout << " Outstanding Invoices:          " << Console::RED << pendingCount << Console::RESET << "\n";
    std::cout << Console::CYAN << std::string(50, '-') << Console::RESET << "\n";
    std::cout << " Total Booked Billing:          " << Console::WHITE << "$" << totalRevenue << "\n";
    std::cout << " Revenue Collected (PAID):      " << Console::GREEN << "$" << collectedRevenue << Console::RESET << "\n";
    std::cout << " Revenue Outstanding (PENDING): " << Console::RED << "$" << pendingRevenue << Console::RESET << "\n";
    std::cout << Console::CYAN << sep << "\n"
              << Console::RESET;
}
