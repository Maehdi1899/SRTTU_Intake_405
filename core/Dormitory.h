#ifndef DORMITORY_H
#define DORMITORY_H

#include <string>
#include "Student.h"

class Dormitory {
private:
    std::string name;
    int capacity;
    Student accepted[20];
    int acceptedCount;
    Student waitlist[100];
    int waitlistCount;

public:
    Dormitory();
    Dormitory(const std::string& name, int capacity = 20);

    void clear();
    void addCandidate(const Student& s);

    std::string getName() const;
    int getCapacity() const;
    int getAcceptedCount() const;
    int getWaitlistCount() const;
    Student getAcceptedAt(int index) const;
    Student getWaitlistAt(int index) const;
};

#endif