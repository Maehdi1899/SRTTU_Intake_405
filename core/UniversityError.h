#ifndef UNIVERSITY_ERROR_H
#define UNIVERSITY_ERROR_H

#include <string>

class UniversityError {
private:
    std::string message;

public:
    UniversityError(const std::string& msg);
    std::string what() const;
};

#endif