#include "Major.h"
#include "UniversityError.h"

int Major::nextSequence[3] = {1, 1, 1};

Major::Major() : code(0), name(""), capacity(0), enrolledCount(0) {}

Major::Major(int code, const std::string& name, int capacity)
    : code(code), name(name), capacity(capacity), enrolledCount(0) {}

int Major::getCode() const { return code; }
std::string Major::getName() const { return name; }
int Major::getCapacity() const { return capacity; }
int Major::getEnrolledCount() const { return enrolledCount; }

bool Major::hasCapacity() const {
    return enrolledCount < capacity;
}

void Major::incrementEnrolled() {
    if (!hasCapacity()) {
        throw UniversityError("Major capacity is full.");
    }
    enrolledCount++;
}

void Major::decrementEnrolled() {
    if (enrolledCount > 0) {
        enrolledCount--;
    }
}

std::string Major::generateNextStudentId() const {
    int index = -1;
    if (code == 11) index = 0;
    else if (code == 12) index = 1;
    else if (code == 13) index = 2;
    else throw UniversityError("Invalid major code.");

    int seq = nextSequence[index]++;
    std::string seqStr = std::to_string(seq);
    while (seqStr.length() < 3) {
        seqStr = "0" + seqStr;
    }
    return "405" + std::to_string(code) + seqStr;
}