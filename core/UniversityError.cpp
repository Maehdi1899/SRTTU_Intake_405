#include "UniversityError.h"

UniversityError::UniversityError(const std::string& msg) : message(msg) {}

std::string UniversityError::what() const {
    return message;
}

InvalidInputError::InvalidInputError(const std::string& msg) : UniversityError(msg) {}
NotFoundError::NotFoundError(const std::string& msg) : UniversityError(msg) {}
OperationError::OperationError(const std::string& msg) : UniversityError(msg) {}