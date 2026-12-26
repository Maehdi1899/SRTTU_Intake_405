#include "Document.h"
#include "Student.h"
#include <sstream>
#include <iomanip>

NationalCard::NationalCard(const std::string& cardNumber) : cardNumber(cardNumber) {}

bool NationalCard::isValid(const Student& s) const {
    return cardNumber == s.getNationalId();
}

std::string NationalCard::getType() const {
    return "National Card";
}

std::string NationalCard::describe() const {
    return "National Card [No: " + cardNumber + "]";
}

Document* NationalCard::clone() const {
    return new NationalCard(*this);
}

Diploma::Diploma(double gpa, int year) : gpa(gpa), year(year) {}

bool Diploma::isValid(const Student& s) const {
    (void)s;
    return (gpa >= 12.0 && gpa <= 20.0) && (year == 1404 || year == 1405);
}

std::string Diploma::getType() const {
    return "Diploma";
}

std::string Diploma::describe() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << gpa;
    return "Diploma [GPA: " + oss.str() + ", Year: " + std::to_string(year) + "]";
}

Document* Diploma::clone() const {
    return new Diploma(*this);
}