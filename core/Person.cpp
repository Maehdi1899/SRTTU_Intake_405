#include "Person.h"

Person::Person() : nationalId(""), fullName(""), phone("") {}

Person::Person(const std::string& nationalId, const std::string& fullName, const std::string& phone)
    : nationalId(nationalId), fullName(fullName), phone(phone) {}

std::string Person::getNationalId() const { return nationalId; }
std::string Person::getFullName() const { return fullName; }
std::string Person::getPhone() const { return phone; }

void Person::setFullName(const std::string& name) { fullName = name; }
void Person::setPhone(const std::string& p) { phone = p; }