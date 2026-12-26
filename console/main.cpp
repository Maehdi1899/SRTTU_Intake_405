#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include "../core/UniversitySystem.h"
#include "../core/Employee.h"
#include "../core/UniversityError.h"

using namespace std;

int readIntSafe(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        } else {
            cout << "[Input Error] Please enter a valid number!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

double readDoubleSafe(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        } else {
            cout << "[Input Error] Please enter a valid decimal number!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

void printMenu() {
    cout << "\n======================================================\n";
    cout << "=== SRTTU Lavizan University Intake System (405) ===\n";
    cout << "======================================================\n";
    cout << "1. Register Student\n";
    cout << "2. Confirm / Reject Student\n";
    cout << "3. Search & List Students\n";
    cout << "4. Build & Show Sections\n";
    cout << "5. Major Report\n";
    cout << "6. Add Document\n";
    cout << "7. Allocate Lavizan Dorms\n";
    cout << "0. Exit\n";
    cout << "------------------------------------------------------\n";
}

int main() {
    Employee staff("EMP01", "admin");
    string empId, pass;
    cout << "=== Employee Login (Default ID: EMP01, Password: admin) ===\n";
    while (true) {
        cout << "Employee ID: ";
        getline(cin, empId);
        cout << "Password: ";
        getline(cin, pass);
        if (staff.authenticate(empId, pass)) {
            cout << "[Success] Welcome, " << staff.getRole() << " (" << staff.getEmployeeId() << ")!\n";
            break;
        }
        cout << "[Auth Error] Invalid Employee ID or Password. Try again.\n";
    }

    UniversitySystem sys;
    int choice;

    while (true) {
        printMenu();
        choice = readIntSafe("Enter your choice: ");

        if (choice == 0) {
            cout << "Exiting system safely. Goodbye!\n";
            break;
        }

        try {
            if (choice == 1) {
                string natId, name, phone;
                char gender, dormChar;
                int rank, majorCode;

                cout << "--- Register New Student ---\n";
                cout << "National ID (10 digits): ";
                getline(cin, natId);
                cout << "Full Name: ";
                getline(cin, name);
                cout << "Gender (M/F): ";
                cin >> gender;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Phone (11 digits, starts with 09): ";
                getline(cin, phone);
                rank = readIntSafe("Exam Rank: ");
                majorCode = readIntSafe("Major Code (11: Comp, 12: Elec, 13: Mech): ");
                cout << "Wants Lavizan Dormitory? (Y/N): ";
                cin >> dormChar;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                bool wantsDorm = (dormChar == 'Y' || dormChar == 'y');

                sys.registerStudent(natId, name, gender, phone, rank, majorCode, wantsDorm);
                cout << "[Success] Student registered with status 'Registered'.\n";

            } else if (choice == 2) {
                cout << "--- Confirm / Reject Student ---\n";
                cout << "1. Confirm Student (Requires Valid National Card & Diploma)\n";
                cout << "2. Reject Student\n";
                int subChoice = readIntSafe("Select action: ");
                string natId;
                cout << "Enter Student National ID: ";
                getline(cin, natId);
            if (subChoice == 1) {
                    string generatedId = sys.confirmStudent(natId);
                    cout << "[Success] Student Confirmed! Issued Student ID: " << generatedId << "\n";
                } else if (subChoice == 2) {
                    sys.rejectStudent(natId);
                    cout << "[Success] Student Rejected and major capacity freed.\n";
                } else {
                    cout << "[Error] Invalid action selected.\n";
                }

            } else if (choice == 3) {
                cout << "--- Search & List Students ---\n";
                cout << "1. Search by National ID\n";
                cout << "2. List All Students\n";
                int subChoice = readIntSafe("Select option: ");

                if (subChoice == 1) {
                    string natId;
                    cout << "Enter National ID: ";
                    getline(cin, natId);
                    Student s = sys.findStudent(natId);
                    cout << "\nFound:\n" << s << "\nDocs: " << s.getDocumentsSummary() << "\n";
                } else if (subChoice == 2) {
                    int total = sys.getStudentCount();
                    if (total == 0) cout << "No students registered yet.\n";
                    else {
                        cout << "\nTotal Students: " << total << "\n";
                        for (int i = 0; i < total; i++) {
                            Student s = sys.getStudentAt(i);
                            cout << (i + 1) << ". " << s << "\n   Docs: " << s.getDocumentsSummary() << "\n";
                        }
                    }
                } else {
                    cout << "[Error] Invalid option.\n";
                }

            } else if (choice == 4) {
                int majorCode = readIntSafe("Enter Major Code (11, 12, 13): ");
                Section sections[10];
                int numSections = sys.buildSectionsForMajor(majorCode, sections, 10);

                if (numSections == 0) cout << "No confirmed students found for this major.\n";
                else {
                    cout << "\n=== Sections for " << sys.getMajorName(majorCode) << " ===\n";
                    for (int i = 0; i < numSections; i++) {
                        cout << "\n--- Section " << sections[i].getSectionId()
                             << " (Count: " << sections[i].getStudentCount() << ") ---\n";
                        for (int j = 0; j < sections[i].getStudentCount(); j++) {
                            cout << "  " << (j + 1) << ". " << sections[i].getStudentAt(j) << "\n";
                        }
                    }
                }

            } else if (choice == 5) {
                cout << "\n=== Major Statistical Report ===\n";
                int codes[3] = {11, 12, 13};
                for (int i = 0; i < 3; i++) {
                    int count, best;
                    double avg;
                    sys.getMajorStats(codes[i], count, avg, best);
                    cout << "Major " << codes[i] << " (" << sys.getMajorName(codes[i]) << "):\n";
                    cout << "  Confirmed Students : " << count << "\n";
                    if (count > 0) {
                        cout << "  Average Rank       : " << fixed << setprecision(2) << avg << "\n";
                        cout << "  Best (Lowest) Rank : " << best << "\n";
                    } else {
                        cout << "  Average Rank       : N/A\n";
                        cout << "  Best (Lowest) Rank : N/A\n";
                    }
                }

            } else if (choice == 6) {
                cout << "--- Add Document ---\n";
                string natId;
                cout << "Enter Student National ID: ";
                getline(cin, natId);
                cout << "1. National Card\n2. Diploma\n";
                int docType = readIntSafe("Select document type: ");
                if (docType == 1) {
                    string cardNo;
                    cout << "Enter Card Number (10 digits): ";
                    getline(cin, cardNo);
                    sys.addStudentDocument(natId, 1, cardNo, 0.0, 0);
                    cout << "[Success] National Card saved for student.\n";
                } else if (docType == 2) {
                    double gpa = readDoubleSafe("Enter Diploma GPA (12-20): ");
                    int year = readIntSafe("Enter Graduation Year (1404/1405): ");
                    sys.addStudentDocument(natId, 2, "", gpa, year);
                    cout << "[Success] Diploma saved for student.\n";
                } else {
                    cout << "[Error] Invalid document type.\n";
                }

            } else if (choice == 7) {
                Dormitory boysDorm, girlsDorm;
                sys.allocateDormitories(boysDorm, girlsDorm);

                Dormitory* dorms[2] = { &boysDorm, &girlsDorm };
                for (int d = 0; d < 2; d++) {
                    cout << "\n=== " << dorms[d]->getName() << " (Capacity: " << dorms[d]->getCapacity() << ") ===\n";
                    cout << "-- Accepted (" << dorms[d]->getAcceptedCount() << ") --\n";
                    for (int i = 0; i < dorms[d]->getAcceptedCount(); i++) {
                        cout << "  " << (i + 1) << ". " << dorms[d]->getAcceptedAt(i) << "\n";
                    }
                    cout << "-- Waitlist (" << dorms[d]->getWaitlistCount() << ") --\n";
                    for (int i = 0; i < dorms[d]->getWaitlistCount(); i++) {
                        cout << "  " << (i + 1) << ". " << dorms[d]->getWaitlistAt(i) << "\n";
                    }
                }
            } else {
                cout << "[Error] Invalid menu choice.\n";
            }
        } catch (const UniversityError& err) {
            cout << "\n[System Error] " << err.what() << "\n";
        }
    }

    return 0;
}