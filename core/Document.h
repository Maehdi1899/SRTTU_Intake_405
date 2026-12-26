#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <string>

class Student;

class Document {
public:
    virtual ~Document() {}
    virtual bool isValid(const Student& s) const = 0;
    virtual std::string getType() const = 0;
    virtual std::string describe() const = 0;
    virtual Document* clone() const = 0;
};

class NationalCard : public Document {
private:
    std::string cardNumber;

public:
    NationalCard(const std::string& cardNumber);
    bool isValid(const Student& s) const override;
    std::string getType() const override;
    std::string describe() const override;
    Document* clone() const override;
};

class Diploma : public Document {
private:
    double gpa;
    int year;

public:
    Diploma(double gpa, int year);
    bool isValid(const Student& s) const override;
    std::string getType() const override;
    std::string describe() const override;
    Document* clone() const override;
};

#endif