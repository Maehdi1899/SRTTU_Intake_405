#ifndef MAJOR_H
#define MAJOR_H

#include <string>

class Major {
private:
    int code;
    std::string name;
    int capacity;
    int enrolledCount;
    static int nextSequence[3];

public:
    Major();
    Major(int code, const std::string& name, int capacity);

    int getCode() const;
    std::string getName() const;
    int getCapacity() const;
    int getEnrolledCount() const;
    bool hasCapacity() const;

    void incrementEnrolled();
    void decrementEnrolled();
    std::string generateNextStudentId() const;
};

#endif