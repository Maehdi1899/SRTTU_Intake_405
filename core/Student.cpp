#include "Student.h"

Student::Student()
    : nationalId(""), fullName(""), gender(MALE), phone(""),
      rank(0), majorCode(0), status(REGISTERED), studentId("--------") {}

Student::Student(const std::string& nationalId, const std::string& fullName,
                 Gender gender, const std::string& phone, int rank, int majorCode)
    : nationalId(nationalId), fullName(fullName), gender(gender), phone(phone),
      rank(rank), majorCode(majorCode), status(REGISTERED), studentId("--------") {}

std::string Student::getNationalId() const { return nationalId; }
std::string Student::getFullName() const { return fullName; }
Gender Student::getGender() const { return gender; }
std::string Student::getPhone() const { return phone; }
int Student::getRank() const { return rank; }
int Student::getMajorCode() const { return majorCode; }
Status Student::getStatus() const { return status; }
std::string Student::getStudentId() const { return studentId; }

void Student::setFullName(const std::string& name) { fullName = name; }
void Student::setPhone(const std::string& p) { phone = p; }

void Student::confirm(const std::string& newStudentId) {
    status = CONFIRMED;
    studentId = newStudentId;
}

void Student::reject() {
    status = REJECTED;
    studentId = "--------";
}

bool Student::operator==(const Student& other) const {
    return this->nationalId == other.nationalId;
}

bool Student::operator<(const Student& other) const {
    return this->rank < other.rank;
}

std::ostream& operator<<(std::ostream& os, const Student& s) {
    std::string genderStr = (s.gender == MALE) ? "M" : "F";
    std::string statusStr;
    if (s.status == REGISTERED) statusStr = "Registered";
    else if (s.status == CONFIRMED) statusStr = "Confirmed";
    else statusStr = "Rejected";

    os << "[" << s.studentId << "] " << s.fullName << " (" << genderStr << ") | "
       << "Major: " << s.majorCode << " | Rank: " << s.rank << " | " << statusStr;
    return os;
}