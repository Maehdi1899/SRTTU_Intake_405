#include "Section.h"
#include "UniversityError.h"

Section::Section() : sectionId(""), studentCount(0) {}

Section::Section(const std::string& id) : sectionId(id), studentCount(0) {}

void Section::setSectionId(const std::string& id) { sectionId = id; }
std::string Section::getSectionId() const { return sectionId; }
int Section::getStudentCount() const { return studentCount; }

Student Section::getStudentAt(int index) const {
    if (index < 0 || index >= studentCount) {
        throw UniversityError("Student index out of bounds in section.");
    }
    return students[index];
}

Section& Section::operator+(const Student& s) {
    if (studentCount >= 20) {
        throw UniversityError("Section " + sectionId + " is full (max 20 students).");
    }
    students[studentCount++] = s;
    return *this;
}