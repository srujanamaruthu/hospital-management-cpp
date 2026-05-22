#include <iostream>
#include "Hospital.h"
#include "ConsoleUtils.h"

void handlePatientMenu(Hospital& hospital) {
    while (true) {
        Console::clearScreen();
        Console::printHeader("Patient Management System");
        std::cout << "1. Register New Patient\n";
        std::cout << "2. View All Registered Patients\n";
        std::cout << "3. Search Patient Records\n";
        std::cout << "4. Edit Patient Details\n";
        std::cout << "5. Return to Main Menu\n\n";

        int choice = Console::getValidInt("Select an option (1-5): ", 1, 5);
        Console::clearScreen();

        if (choice == 5) break;

        switch (choice) {
            case 1:
                hospital.registerPatient();
                break;
            case 2:
                hospital.viewPatients();
                break;
            case 3:
                hospital.searchPatient();
                break;
            case 4:
                hospital.editPatient();
                break;
            default:
                break;
        }
        Console::pause();
    }
}

void handleDoctorMenu(Hospital& hospital) {
    while (true) {
        Console::clearScreen();
        Console::printHeader("Doctor Registry & Roster");
        std::cout << "1. Onboard New Doctor\n";
        std::cout << "2. View All Medical Staff\n";
        std::cout << "3. Search Doctor Registry\n";
        std::cout << "4. Edit Doctor Details / Availability\n";
        std::cout << "5. Return to Main Menu\n\n";

        int choice = Console::getValidInt("Select an option (1-5): ", 1, 5);
        Console::clearScreen();

        if (choice == 5) break;

        switch (choice) {
            case 1:
                hospital.onboardDoctor();
                break;
            case 2:
                hospital.viewDoctors();
                break;
            case 3:
                hospital.searchDoctor();
                break;
            case 4:
                hospital.editDoctor();
                break;
            default:
                break;
        }
        Console::pause();
    }
}

void handleAppointmentMenu(Hospital& hospital) {
    while (true) {
        Console::clearScreen();
        Console::printHeader("Appointment Scheduling Desk");
        std::cout << "1. Book Appointment\n";
        std::cout << "2. View Appointment Schedule\n";
        std::cout << "3. Cancel Appointment\n";
        std::cout << "4. Return to Main Menu\n\n";

        int choice = Console::getValidInt("Select an option (1-4): ", 1, 4);
        Console::clearScreen();

        if (choice == 4) break;

        switch (choice) {
            case 1:
                hospital.bookAppointment();
                break;
            case 2:
                hospital.viewAppointments();
                break;
            case 3:
                hospital.cancelAppointment();
                break;
            default:
                break;
        }
        Console::pause();
    }
}

void handleBillingMenu(Hospital& hospital) {
    while (true) {
        Console::clearScreen();
        Console::printHeader("Billing & Finance Office");
        std::cout << "1. Generate Patient Bill\n";
        std::cout << "2. Record Bill Payment\n";
        std::cout << "3. View All Billing Records\n";
        std::cout << "4. View Financial Reports & Summary\n";
        std::cout << "5. Return to Main Menu\n\n";

        int choice = Console::getValidInt("Select an option (1-5): ", 1, 5);
        Console::clearScreen();

        if (choice == 5) break;

        switch (choice) {
            case 1:
                hospital.generateBill();
                break;
            case 2:
                hospital.recordPayment();
                break;
            case 3:
                hospital.viewBills();
                break;
            case 4:
                hospital.viewBillingSummary();
                break;
            default:
                break;
        }
        Console::pause();
    }
}

int main() {
    Hospital hospital;
    
    while (true) {
        Console::clearScreen();
        Console::printHeader("HOSPITAL MANAGEMENT CORE SYSTEM");
        
        std::cout << "Welcome to the Hospital Administration Portal. Please select a hub:\n\n";
        std::cout << Console::CYAN << "[1] " << Console::WHITE << "Patient Management Dashboard\n";
        std::cout << Console::CYAN << "[2] " << Console::WHITE << "Doctor Registry & Medical Staff\n";
        std::cout << Console::CYAN << "[3] " << Console::WHITE << "Appointment Scheduling Desk\n";
        std::cout << Console::CYAN << "[4] " << Console::WHITE << "Billing, Finance & Revenue\n";
        std::cout << Console::RED  << "[5] " << Console::BOLD << "Exit and Save Database\n\n" << Console::RESET;

        int choice = Console::getValidInt("Select Hub (1-5): ", 1, 5);
        
        if (choice == 5) {
            Console::clearScreen();
            Console::printHeader("Shutting Down");
            std::cout << Console::YELLOW << "Saving all record files to database (data/)..." << Console::RESET << "\n";
            hospital.saveAllData();
            std::cout << Console::GREEN << Console::BOLD << "All records successfully written. Goodbye!\n" << Console::RESET;
            break;
        }

        switch (choice) {
            case 1:
                handlePatientMenu(hospital);
                break;
            case 2:
                handleDoctorMenu(hospital);
                break;
            case 3:
                handleAppointmentMenu(hospital);
                break;
            case 4:
                handleBillingMenu(hospital);
                break;
            default:
                break;
        }
    }
    
    return 0;
}
