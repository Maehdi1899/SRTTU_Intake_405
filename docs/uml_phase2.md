city: int                   |
+-----------------------------------+
| + Rule of Three                   |
| + resize()                        |
| + registerStudent(...)            |
| + addStudentDocument(...)         |
| + confirmStudent(...)             |
| + rejectStudent(...)              |
| + buildSectionsForMajor(...)      |
| + allocateDormitories(...)        |
| + getMajorStats(...)              |
+-----------------------------------+
   | 3            | *              | 2                 | 0..*
   v              v                v                   v
+-------+    +---------+    +-------------+      +-----------+
| Major |    | Student |    |  Dormitory  |      |  Section  |
+-------+    +---------+    +-------------+      +-----------+
                            | - name      |      | - id      |
                            | - capacity  |      | - students|
                            | - accepted  |      +-----------+
                            | - waitlist  |
                            +-------------+

+-----------------------------------------------+
|               UniversityError                 |
+-----------------------------------------------+
| - message: string                             |
| + what(): string                              |
| + ~UniversityError()                          |
+-----------------------------------------------+
         ^              ^              ^
         |              |              |
+------------------+ +--------------+ +----------------+
|InvalidInputError | |NotFoundError | | OperationError |
+------------------+ +--------------+ +----------------+