#ifndef SECTION_H
#define SECTION_H

#include <string>
#include "Student.h"

class Section {
private:
    std::string sectionId;
    Student students[20];
    int studentCount;

public:
    Section();
    Section(const std::string& id);

    void setSectionId(const std::string& id);
    std::string getSectionId() const;
    int getStudentCount() const;
    Student getStudentAt(int index) const;

    Section& operator+(const Student& s);
};

#endif