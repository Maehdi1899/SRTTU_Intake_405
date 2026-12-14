#include "UniversitySystem.h"
#include "UniversityError.h"
#include <cmath>

UniversitySystem::UniversitySystem() : studentCount(0) {
    majors[0] = Major(11, "Computer Engineering", 40);
    majors[1] = Major(12, "Electrical Engineering", 40);
    majors[2] = Major(13, "Mechanical Engineering", 30);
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
        if (students[i].getNationalId() == nationalId) return i;
    }
    return -1;
}

void UniversitySystem::registerStudent(const std::string& nationalId, const std::string& fullName,
                                       char genderChar, const std::string& phone, int rank, int majorCode) {
    if (studentCount >= 100) {
        throw UniversityError("System storage is full (max 100 students).");
    }
    if (nationalId.length() != 10 || !isDigitsOnly(nationalId)) {
        throw UniversityError("National ID must be exactly 10 digits.");
    }
    if (findStudentIndexByNationalId(nationalId) != -1) {
        throw UniversityError("A student with this National ID is already registered.");
    }

    bool hasNonSpace = false;
    for (size_t i = 0; i < fullName.length(); i++) {
        if (fullName[i] == ',') {
            throw UniversityError("Full name cannot contain a comma (,).");
        }
        if (fullName[i] != ' ') hasNonSpace = true;
    }
    if (!hasNonSpace) {
        throw UniversityError("Full name cannot be empty.");
    }

    Gender gender;
    if (genderChar == 'M' || genderChar == 'm') gender = MALE;
    else if (genderChar == 'F' || genderChar == 'f') gender = FEMALE;
    else throw UniversityError("Gender must be 'M' or 'F'.");

    if (phone.length() != 11 || !isDigitsOnly(phone) || phone.substr(0, 2) != "09") {
        throw UniversityError("Phone number must be 11 digits starting with 09.");
    }
    if (rank <= 0) {
        throw UniversityError("Exam rank must be a positive integer.");
    }

    int mIdx = findMajorIndex(majorCode);
    if (mIdx == -1) {
        throw UniversityError("Invalid major code. Valid codes are 11, 12, 13.");
    }
    if (!majors[mIdx].hasCapacity()) {
        throw UniversityError("Selected major has reached its maximum capacity.");
    }

    majors[mIdx].incrementEnrolled();
    students[studentCount++] = Student(nationalId, fullName, gender, phone, rank, majorCode);
}

std::string UniversitySystem::confirmStudent(const std::string& nationalId) {
    int sIdx = findStudentIndexByNationalId(nationalId);
    if (sIdx == -1) throw UniversityError("Student not found.");
    if (students[sIdx].getStatus() == CONFIRMED) throw UniversityError("Student is already confirmed.");
    if (students[sIdx].getStatus() == REJECTED) throw UniversityError("Cannot confirm a rejected student.");

    int mIdx = findMajorIndex(students[sIdx].getMajorCode());
    std::string newId = majors[mIdx].generateNextStudentId();
    students[sIdx].confirm(newId);
    return newId;
}

void UniversitySystem::rejectStudent(const std::string& nationalId) {
    int sIdx = findStudentIndexByNationalId(nationalId);
    if (sIdx == -1) throw UniversityError("Student not found.");
    if (students[sIdx].getStatus() == REJECTED) throw UniversityError("Student is already rejected.");

    int mIdx = findMajorIndex(students[sIdx].getMajorCode());
    majors[mIdx].decrementEnrolled();
    students[sIdx].reject();
}

Student UniversitySystem::findStudent(const std::string& nationalId) const {
    int sIdx = findStudentIndexByNationalId(nationalId);
    if (sIdx == -1) throw UniversityError("Student not found.");
    return students[sIdx];
}

int UniversitySystem::getStudentCount() const { return studentCount; }

Student UniversitySystem::getStudentAt(int index) const {
    if (index < 0 || index >= studentCount) throw UniversityError("Invalid student index.");
    return students[index];
}

int UniversitySystem::buildSectionsForMajor(int majorCode, Section sections[], int maxSections) const {
    if (findMajorIndex(majorCode) == -1) throw UniversityError("Invalid major code.");

    Student confirmedList[100];
    int count = 0;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].getMajorCode() == majorCode && students[i].getStatus() == CONFIRMED) {
            confirmedList[count++] = students[i];
        }
    }
    if (count == 0) return 0;

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (confirmedList[j + 1] < confirmedList[j]) {
                Student temp = confirmedList[j];
                confirmedList[j] = confirmedList[j + 1];
                confirmedList[j + 1] = temp;
            }
        }
    }

    int numSections = static_cast<int>(std::ceil(count / 20.0));
    if (numSections > maxSections) throw UniversityError("Not enough section slots.");

    for (int i = 0; i < numSections; i++) {
        sections[i] = Section(std::to_string(majorCode) + "-" + std::to_string(i + 1));
    }

    for (int i = 0; i < count; i++) {
        sections[i % numSections] + confirmedList[i];
    }

    return numSections;
}

void UniversitySystem::getMajorStats(int majorCode, int& confirmedCount, double& averageRank, int& bestRank) const {
    if (findMajorIndex(majorCode) == -1) throw UniversityError("Invalid major code.");

    confirmedCount = 0;
    long long sumRanks = 0;
    bestRank = -1;

    for (int i = 0; i < studentCount; i++) {
        if (students[i].getMajorCode() == majorCode && students[i].getStatus() == CONFIRMED) {
            int r = students[i].getRank();
            confirmedCount++;
            sumRanks += r;
            if (bestRank == -1 || r < bestRank) bestRank = r;
        }
    }

    if (confirmedCount > 0) {
        averageRank = static_cast<double>(sumRanks) / confirmedCount;
    } else {
        averageRank = 0.0;
        bestRank = 0;
    }
}

std::string UniversitySystem::getMajorName(int majorCode) const {
    int idx = findMajorIndex(majorCode);
    if (idx == -1) throw UniversityError("Invalid major code.");
    return majors[idx].getName();
}