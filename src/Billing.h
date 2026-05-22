#ifndef BILLING_H
#define BILLING_H

#include <string>
#include <iostream>

class Billing {
private:
    int billId;
    int patientId;
    double consultationFee;
    double roomCharges;
    double medicineCharges;
    double total;
    bool isPaid;

public:
    Billing();
    Billing(int billId, int patientId, double consultationFee, 
            double roomCharges, double medicineCharges, bool isPaid);

    // Getters
    int getBillId() const;
    int getPatientId() const;
    double getConsultationFee() const;
    double getRoomCharges() const;
    double getMedicineCharges() const;
    double getTotal() const;
    bool getPaymentStatus() const;

    // Setters
    void setPaymentStatus(bool isPaid);
    void setCharges(double consultationFee, double roomCharges, double medicineCharges);

    // Display
    void printInvoice(const std::string& patientName) const;
    void displayRow(const std::string& patientName) const;

    // Serialization
    std::string toCSV() const;
    static Billing fromCSV(const std::string& csvLine);
};

#endif // BILLING_H
