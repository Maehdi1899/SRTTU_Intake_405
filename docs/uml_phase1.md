# Phase 1 UML Class Diagram - SRTTU 405

+-----------------------------------+
|         UniversitySystem          |
+-----------------------------------+
| - majors: Major[3]                |
| - students: Student[100]          |
| - studentCount: int               |
+-----------------------------------+
| + registerStudent(...)            |
| + confirmStudent(...)             |
| + rejectStudent(...)              |
| + findStudent(...)                |
| + buildSectionsForMajor(...)      |
| + getMajorStats(...)              |
+-----------------------------------+
        | 1..3          | 0..100
        v               v
+---------------+   +---------------+       +---------------+
|     Major     |   |    Student    | <---- |    Section    |
+---------------+   +---------------+ 0..20 +---------------+
| - code        |   | - nationalId  |       | - sectionId   |
| - name        |   | - fullName    |       | - students[20]|
| - capacity    |   | - gender      |       | - studentCount|
| - nextSeq[3]  |   | - phone       |       +---------------+
+---------------+   | - rank        |       | + operator+() |
                    | - status      |       +---------------+
                    | - studentId   |
                    +---------------+
                    | + operator==()|
                    | + operator<() |
                    | + operator<<()|
                    +---------------+