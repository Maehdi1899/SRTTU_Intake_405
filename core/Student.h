#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"
#include "Document.h"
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

class Student : public Person {
private:
    Gender gender;
    int rank;
    int majorCode;
    bool wantsDorm;
    Status status;
    std::string studentId;
    Document* docs[2];

public:
    Student();
    Student(const std::string& nationalId, const std::string& fullName,
            Gender gender, const std::string& phone, int rank, int majorCode, bool wantsDorm);

    Student(const Student& other);
    Student& operator=(const Student& other);
    ~Student() override;

    std::string getRole() const override;

    Gender getGender() const;
    int getRank() const;
    int getMajorCode() const;
    bool getWantsDorm() const;
    Status getStatus() const;
    std::string getStudentId() const;

    void setDocument(int type, const std::string& cardNumber, double gpa, int year);
    bool hasAllDocuments() const;
    bool areAllDocumentsValid() const;
    std::string getDocumentsSummary() const;

    void confirm(const std::string& newStudentId);
    void reject();

    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Student& s);
};

#endif