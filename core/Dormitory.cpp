#include "Dormitory.h"
#include "UniversityError.h"

Dormitory::Dormitory() : name(""), capacity(20), acceptedCount(0), waitlistCount(0) {}

Dormitory::Dormitory(const std::string& name, int capacity)
    : name(name), capacity(capacity), acceptedCount(0), waitlistCount(0) {}

void Dormitory::clear() {
    acceptedCount = 0;
    waitlistCount = 0;
}

void Dormitory::addCandidate(const Student& s) {
    if (acceptedCount < capacity && acceptedCount < 20) {
        accepted[acceptedCount++] = s;
    } else if (waitlistCount < 100) {
        waitlist[waitlistCount++] = s;
    } else {
        throw OperationError("Waitlist is full for dormitory " + name);
    }
}

std::string Dormitory::getName() const { return name; }
int Dormitory::getCapacity() const { return capacity; }
int Dormitory::getAcceptedCount() const { return acceptedCount; }
int Dormitory::getWaitlistCount() const { return waitlistCount; }

Student Dormitory::getAcceptedAt(int index) const {
    if (index < 0 || index >= acceptedCount) throw NotFoundError("Invalid accepted index.");
    return accepted[index];
}

Student Dormitory::getWaitlistAt(int index) const {
    if (index < 0 || index >= waitlistCount) throw NotFoundError("Invalid waitlist index.");
    return waitlist[index];
}