# SRTTU Lavizan University Intake System (405) - Phase 2

Repository: https://github.com/Maehdi1899/SRTTU_Intake_405

## Team Members & Task Division (Phase 2)

| Name | Student ID | Phase 2 Responsibilities |
| :--- | :--- | :--- |
| مهدی حیدری | 4041231044 | `UniversityError` hierarchy, `Person`, `Employee`, `Document`, `NationalCard`, `Diploma`, `Student` (Rule of Three), Phase 2 UML |
| محمود دربندی نژاد | 4041231055 | `Dormitory`, dynamic `Student**` memory & Rule of Three in `UniversitySystem`, updated `console/main.cpp` & testing |

## Default Employee Login
- **Employee ID:** `EMP01`
- **Password:** `admin`

## Compile & Run

```bash
g++ -Wall -Wextra -std=c++11 core/*.cpp console/main.cpp -o srttu_phase2
./srttu_phase2
```