#ifndef UNIVERSITY_ERROR_H
#define UNIVERSITY_ERROR_H

#include <string>

class UniversityError {
private:
    std::string message;

public:
    UniversityError(const std::string& msg);
    virtual ~UniversityError() {}
    std::string what() const;
};

class InvalidInputError : public UniversityError {
public:
    InvalidInputError(const std::string& msg);
};

class NotFoundError : public UniversityError {
public:
    NotFoundError(const std::string& msg);
};

class OperationError : public UniversityError {
public:
    OperationError(const std::string& msg);
};

#endif