#include "Student.h"
#include "UniversityError.h"

Student::Student()
    : Person(), gender(MALE), rank(0), majorCode(0), wantsDorm(false),
      status(REGISTERED), studentId("--------") {
    docs[0] = nullptr;
    docs[1] = nullptr;
}

Student::Student(const std::string& nationalId, const std::string& fullName,
                 Gender gender, const std::string& phone, int rank, int majorCode, bool wantsDorm)
    : Person(nationalId, fullName, phone), gender(gender), rank(rank),
      majorCode(majorCode), wantsDorm(wantsDorm), status(REGISTERED), studentId("--------") {
    docs[0] = nullptr;
    docs[1] = nullptr;
}

Student::Student(const Student& other)
    : Person(other.nationalId, other.fullName, other.phone),
      gender(other.gender), rank(other.rank), majorCode(other.majorCode),
      wantsDorm(other.wantsDorm), status(other.status), studentId(other.studentId) {
    for (int i = 0; i < 2; i++) {
        docs[i] = other.docs[i] ? other.docs[i]->clone() : nullptr;
    }
}

Student& Student::operator=(const Student& other) {
    if (this == &other) return *this;

    for (int i = 0; i < 2; i++) {
        delete docs[i];
        docs[i] = nullptr;
    }

    nationalId = other.nationalId;
    fullName = other.fullName;
    phone = other.phone;
    gender = other.gender;
    rank = other.rank;
    majorCode = other.majorCode;
    wantsDorm = other.wantsDorm;
    status = other.status;
    studentId = other.studentId;

    for (int i = 0; i < 2; i++) {
        docs[i] = other.docs[i] ? other.docs[i]->clone() : nullptr;
    }
    return *this;
}

Student::~Student() {
    for (int i = 0; i < 2; i++) {
        delete docs[i];
        docs[i] = nullptr;
    }
}

std::string Student::getRole() const { return "Student"; }
Gender Student::getGender() const { return gender; }
int Student::getRank() const { return rank; }
int Student::getMajorCode() const { return majorCode; }
bool Student::getWantsDorm() const { return wantsDorm; }
Status Student::getStatus() const { return status; }
std::string Student::getStudentId() const { return studentId; }

void Student::setDocument(int type, const std::string& cardNumber, double gpa, int year) {
    switch (type) {
        case 1:
            delete docs[0];
            docs[0] = new NationalCard(cardNumber);
            break;
        case 2:
            delete docs[1];
            docs[1] = new Diploma(gpa, year);
            break;
        default:
            throw InvalidInputError("Invalid document type. Choose 1 (National Card) or 2 (Diploma).");
    }
}

bool Student::hasAllDocuments() const {
    return (docs[0] != nullptr && docs[1] != nullptr);
}

bool Student::areAllDocumentsValid() const {
    if (!hasAllDocuments()) return false;
    for (int i = 0; i < 2; i++) {
        if (!docs[i]->isValid(*this)) return false;
    }
    return true;
}

std::string Student::getDocumentsSummary() const {
    std::string res;
    res += (docs[0] ? docs[0]->describe() + (docs[0]->isValid(*this) ? " [VALID]" : " [INVALID]") : "National Card [MISSING]");
    res += " | ";
    res += (docs[1] ? docs[1]->describe() + (docs[1]->isValid(*this) ? " [VALID]" : " [INVALID]") : "Diploma [MISSING]");
    return res;
}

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
    std::string dormStr = s.wantsDorm ? "Yes" : "No";
    std::string statusStr;
    if (s.status == REGISTERED) statusStr = "Registered";
    else if (s.status == CONFIRMED) statusStr = "Confirmed";
    else statusStr = "Rejected";

    os << "[" << s.studentId << "] " << s.fullName << " (" << genderStr << ") | "
       << "Major: " << s.majorCode << " | Rank: " << s.rank
       << " | Dorm: " << dormStr << " | " << statusStr;
    return os;
}