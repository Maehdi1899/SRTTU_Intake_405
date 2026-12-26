#include "Employee.h"

Employee::Employee() : Person(), employeeId("EMP01"), password("admin") {}

Employee::Employee(const std::string& employeeId, const std::string& password,
                   const std::string& nationalId, const std::string& fullName, const std::string& phone)
    : Person(nationalId, fullName, phone), employeeId(employeeId), password(password) {}

std::string Employee::getEmployeeId() const { return employeeId; }

bool Employee::authenticate(const std::string& inputId, const std::string& inputPass) const {
    return (employeeId == inputId && password == inputPass);
}

std::string Employee::getRole() const {
    return "Employee";
}