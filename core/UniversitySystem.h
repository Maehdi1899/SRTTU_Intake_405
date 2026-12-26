#ifndef UNIVERSITY_SYSTEM_H
#define UNIVERSITY_SYSTEM_H

#include <string>
#include "Major.h"
#include "Student.h"
#include "Section.h"
#include "Dormitory.h"

class UniversitySystem {
private:
    Major majors[3];
    Student** students;
    int studentCount;
    int capacity;

    void resize();
    bool isDigitsOnly(const std::string& str) const;
    int findMajorIndex(int majorCode) const;
    int findStudentIndexByNationalId(const std::string& nationalId) const;

public:
    UniversitySystem();
    UniversitySystem(const UniversitySystem& other);
    UniversitySystem& operator=(const UniversitySystem& other);
    ~UniversitySystem();

    void registerStudent(const std::string& nationalId, const std::string& fullName,
                         char genderChar, const std::string& phone, int rank, int majorCode, bool wantsDorm);

    void addStudentDocument(const std::string& nationalId, int docType,
                            const std::string& cardNumber, double gpa, int year);

    std::string confirmStudent(const std::string& nationalId);
    void rejectStudent(const std::string& nationalId);

    Student findStudent(const std::string& nationalId) const;
    int getStudentCount() const;
    Student getStudentAt(int index) const;

    int buildSectionsForMajor(int majorCode, Section sections[], int maxSections) const;
    void allocateDormitories(Dormitory& boysDorm, Dormitory& girlsDorm) const;
    void getMajorStats(int majorCode, int& confirmedCount, double& averageRank, int& bestRank) const;
    std::string getMajorName(int majorCode) const;
};

#endif