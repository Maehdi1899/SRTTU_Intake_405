#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "Person.h"
#include <string>

class Employee : public Person {
private:
    std::string employeeId;
    std::string password;

public:
    Employee();
    Employee(const std::string& employeeId, const std::string& password,
             const std::string& nationalId = "0000000000",
             const std::string& fullName = "Education Staff",
             const std::string& phone = "09120000000");

    std::string getEmployeeId() const;
    bool authenticate(const std::string& inputId, const std::string& inputPass) const;
    std::string getRole() const override;
};

#endif