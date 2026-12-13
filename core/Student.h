#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>

enum Gender {
    MALE,
    FEMALE
};

enum Status {
    REGISTERED,
    CONFIRMED,
    REJECTED
};

class Student {
private:
    std::string nationalId;
    std::string fullName;
    Gender gender;
    std::string phone;
    int rank;
    int majorCode;
    Status status;
    std::string studentId;

public:
    Student();
    Student(const std::string& nationalId, const std::string& fullName,
            Gender gender, const std::string& phone, int rank, int majorCode);

    std::string getNationalId() const;
    std::string getFullName() const;
    Gender getGender() const;
    std::string getPhone() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    std::string getStudentId() const;

    void setFullName(const std::string& name);
    void setPhone(const std::string& phone);
    void confirm(const std::string& newStudentId);
    void reject();

    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Student& s);
};

#endif