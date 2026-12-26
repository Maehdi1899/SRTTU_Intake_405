#include "UniversitySystem.h"
#include "UniversityError.h"
#include <cmath>

UniversitySystem::UniversitySystem() : studentCount(0), capacity(10) {
    majors[0] = Major(11, "Computer Engineering", 40);
    majors[1] = Major(12, "Electrical Engineering", 40);
    majors[2] = Major(13, "Mechanical Engineering", 30);
    students = new Student*[capacity];
    for (int i = 0; i < capacity; i++) students[i] = nullptr;
}

UniversitySystem::UniversitySystem(const UniversitySystem& other)
    : studentCount(other.studentCount), capacity(other.capacity) {
    for (int i = 0; i < 3; i++) majors[i] = other.majors[i];
    students = new Student*[capacity];
    for (int i = 0; i < studentCount; i++) {
        students[i] = new Student(*other.students[i]);
    }
    for (int i = studentCount; i < capacity; i++) students[i] = nullptr;
}

UniversitySystem& UniversitySystem::operator=(const UniversitySystem& other) {
    if (this == &other) return *this;

    for (int i = 0; i < studentCount; i++) delete students[i];
    delete[] students;

    studentCount = other.studentCount;
    capacity = other.capacity;
    for (int i = 0; i < 3; i++) majors[i] = other.majors[i];

    students = new Student*[capacity];
    for (int i = 0; i < studentCount; i++) {
        students[i] = new Student(*other.students[i]);
    }
    for (int i = studentCount; i < capacity; i++) students[i] = nullptr;

    return *this;
}

UniversitySystem::~UniversitySystem() {
    for (int i = 0; i < studentCount; i++) {
        delete students[i];
    }
    delete[] students;
}

void UniversitySystem::resize() {
    int newCapacity = capacity * 2;
    Student** newArr = new Student*[newCapacity];
    for (int i = 0; i < studentCount; i++) newArr[i] = students[i];
    for (int i = studentCount; i < newCapacity; i++) newArr[i] = nullptr;
    delete[] students;
    students = newArr;
    capacity = newCapacity;
}

bool UniversitySystem::isDigitsOnly(const std::string& str) const {
    if (str.empty()) return false;
    for (size_t i = 0; i < str.length(); i++) {
        if (str[i] < '0' || str[i] > '9') return false;
    }
    return true;
}

int UniversitySystem::findMajorIndex(int majorCode) const {
    for (int i = 0; i < 3; i++) {
        if (majors[i].getCode() == majorCode) return i;
    }
    return -1;
}

int UniversitySystem::findStudentIndexByNationalId(const std::string& nationalId) const {
    for (int i = 0; i < studentCount; i++) {
        if (students[i]->getNationalId() == nationalId) return i;
    }
    return -1;
}

void UniversitySystem::registerStudent(const std::string& nationalId, const std::string& fullName,
                                       char genderChar, const std::string& phone, int rank,
                                       int majorCode, bool wantsDorm) {
    if (nationalId.length() != 10 || !isDigitsOnly(nationalId)) {
        throw InvalidInputError("National ID must be exactly 10 digits.");
    }
    if (findStudentIndexByNationalId(nationalId) != -1) {
        throw OperationError("A student with this National ID is already registered.");
    }

    bool hasNonSpace = false;
    for (size_t i = 0; i < fullName.length(); i++) {
        if (fullName[i] == ',') throw InvalidInputError("Full name cannot contain a comma (,).");
        if (fullName[i] != ' ') hasNonSpace = true;
    }
    if (!hasNonSpace) throw InvalidInputError("Full name cannot be empty.");

    Gender gender;
    if (genderChar == 'M' || genderChar == 'm') gender = MALE;
    else if (genderChar == 'F' || genderChar == 'f') gender = FEMALE;
    else throw InvalidInputError("Gender must be 'M' or 'F'.");

   if (phone.length() != 11 && !isDigitsOnly(phone) && phone.substr(0, 2) != "09") {
    throw InvalidInputError("Phone number must be 11 digits starting with 09.");
}
    if (rank <= 0) throw InvalidInputError("Exam rank must be a positive integer.");
    int mIdx = findMajorIndex(majorCode);
    if (mIdx == -1) throw NotFoundError("Invalid major code. Valid codes are 11, 12, 13.");
    if (!majors[mIdx].hasCapacity()) throw OperationError("Selected major capacity is full.");

    if (studentCount >= capacity) resize();

    majors[mIdx].incrementEnrolled();
    students[studentCount++] = new Student(nationalId, fullName, gender, phone, rank, majorCode, wantsDorm);
}

void UniversitySystem::addStudentDocument(const std::string& nationalId, int docType,
                                          const std::string& cardNumber, double gpa, int year) {
    int sIdx = findStudentIndexByNationalId(nationalId);
    if (sIdx == -1) throw NotFoundError("Student not found.");
    if (students[sIdx]->getStatus() == REJECTED) {
        throw OperationError("Cannot add documents to a rejected student.");
    }
    students[sIdx]->setDocument(docType, cardNumber, gpa, year);
}

std::string UniversitySystem::confirmStudent(const std::string& nationalId) {
    int sIdx = findStudentIndexByNationalId(nationalId);
    if (sIdx == -1) throw NotFoundError("Student not found.");
    if (students[sIdx]->getStatus() == CONFIRMED) throw OperationError("Student is already confirmed.");
    if (students[sIdx]->getStatus() == REJECTED) throw OperationError("Cannot confirm a rejected student.");

    if (!students[sIdx]->hasAllDocuments()) {
        throw OperationError("Both National Card and Diploma must be submitted before confirmation.");
    }
    if (!students[sIdx]->areAllDocumentsValid()) {
        throw OperationError("One or more submitted documents are invalid! Check document details.");
    }

    int mIdx = findMajorIndex(students[sIdx]->getMajorCode());
    std::string newId = majors[mIdx].generateNextStudentId();
    students[sIdx]->confirm(newId);
    return newId;
}

void UniversitySystem::rejectStudent(const std::string& nationalId) {
    int sIdx = findStudentIndexByNationalId(nationalId);
    if (sIdx == -1) throw NotFoundError("Student not found.");
    if (students[sIdx]->getStatus() == REJECTED) throw OperationError("Student is already rejected.");

    int mIdx = findMajorIndex(students[sIdx]->getMajorCode());
    majors[mIdx].decrementEnrolled();
    students[sIdx]->reject();
}

Student UniversitySystem::findStudent(const std::string& nationalId) const {
    int sIdx = findStudentIndexByNationalId(nationalId);
    if (sIdx == -1) throw NotFoundError("Student not found.");
    return *students[sIdx];
}

int UniversitySystem::getStudentCount() const { return studentCount; }

Student UniversitySystem::getStudentAt(int index) const {
    if (index < 0 || index >= studentCount) throw NotFoundError("Invalid student index.");
    return *students[index];
}

int UniversitySystem::buildSectionsForMajor(int majorCode, Section sections[], int maxSections) const {
    if (findMajorIndex(majorCode) == -1) throw NotFoundError("Invalid major code.");

    Student** confirmedList = new Student*[studentCount];
    int count = 0;
    for (int i = 0; i < studentCount; i++) {
        if (students[i]->getMajorCode() == majorCode && students[i]->getStatus() == CONFIRMED) {
            confirmedList[count++] = students[i];
        }
    }
    if (count == 0) {
        delete[] confirmedList;
        return 0;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (*confirmedList[j + 1] < *confirmedList[j]) {
                Student* temp = confirmedList[j];
                confirmedList[j] = confirmedList[j + 1];
                confirmedList[j + 1] = temp;
            }
        }
    }

    int numSections = static_cast<int>(std::ceil(count / 20.0));
    if (numSections > maxSections) {
        delete[] confirmedList;
        throw OperationError("Not enough section slots.");
    }

    for (int i = 0; i < numSections; i++) {
        sections[i] = Section(std::to_string(majorCode) + "-" + std::to_string(i + 1));
    }

    for (int i = 0; i < count; i++) {
        sections[i % numSections] + (*confirmedList[i]);
    }
    delete[] confirmedList;
    return numSections;
}

void UniversitySystem::allocateDormitories(Dormitory& boysDorm, Dormitory& girlsDorm) const {
    boysDorm = Dormitory("Lavizan-Boys", 20);
    girlsDorm = Dormitory("Lavizan-Girls", 20);

    Student** applicants = new Student*[studentCount];
    int count = 0;
    for (int i = 0; i < studentCount; i++) {
        if (students[i]->getStatus() == CONFIRMED && students[i]->getWantsDorm()) {
            applicants[count++] = students[i];
        }
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (*applicants[j + 1] < *applicants[j]) {
                Student* temp = applicants[j];
                applicants[j] = applicants[j + 1];
                applicants[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < count; i++) {
        if (applicants[i]->getGender() == MALE) boysDorm.addCandidate(*applicants[i]);
        else girlsDorm.addCandidate(*applicants[i]);
    }

    delete[] applicants;
}

void UniversitySystem::getMajorStats(int majorCode, int& confirmedCount, double& averageRank, int& bestRank) const {
    if (findMajorIndex(majorCode) == -1) throw NotFoundError("Invalid major code.");

    confirmedCount = 0;
    long long sumRanks = 0;
    bestRank = -1;

    for (int i = 0; i < studentCount; i++) {
        if (students[i]->getMajorCode() == majorCode && students[i]->getStatus() == CONFIRMED) {
            int r = students[i]->getRank();
            confirmedCount++;
            sumRanks += r;
            if (bestRank == -1 || r < bestRank) bestRank = r;
        }
    }

    if (confirmedCount > 0) averageRank = static_cast<double>(sumRanks) / confirmedCount;
    else { averageRank = 0.0; bestRank = 0; }
}

std::string UniversitySystem::getMajorName(int majorCode) const {
    int idx = findMajorIndex(majorCode);
    if (idx == -1) throw NotFoundError("Invalid major code.");
    return majors[idx].getName();
}