#  🎓 Enrollment Management System

A console-based Course Enrollment Management System written in C++ that simulates university-level student registration. It supports two user roles — Student and Admin — and handles course enrollment, waitlists, fee generation, and administrative course management using core OOP principles.

---

## Features

### Student
- **Enroll in Course** — Browse available courses and enroll; automatically added to waitlist if course is full
- **Search by Level** — Find courses by their level suffix in the course code (e.g., `100`, `200`)
- **Search by Department** — Find courses by department prefix (e.g., `CS`, `EE`, `MATH`)
- **Search by Instructor** — Find courses taught by a specific instructor
- **Drop Course** — Remove yourself from an enrolled course
- **Generate Fee Challan** — View total fees based on enrolled credit hours (PKR 5,000 per credit hour)

### Admin
- **Add Course** — Create and add a new course to the system
- **Remove Course** — Delete an existing course from the system
- **Increase Course Capacity** — Raise the enrollment cap for a course (automatically enrolls students from the waitlist)
- **Expel Student** — Remove a student from the system entirely

---

## OOP Concepts Used

| Concept | Usage |
|---|---|
| **Inheritance** | `Student` and `Admin` both derive from abstract base class `Person` |
| **Polymorphism** | `display()` is a pure virtual function overridden in both derived classes |
| **Templates** | `searchCourseByInstructor`, `searchCourseByLevel`, `searchCourseByDept` use function templates |
| **Operator Overloading** | `<<` operator overloaded for `Courses` to enable clean output |
| **Copy Constructors** | Implemented for `Courses`, `Student`, and `Admin` |
| **Queue (Waitlist)** | `std::queue` used inside `Courses` to manage waitlisted students |
| **Vectors** | `std::vector` used for dynamic storage of courses, students, and admins |
| **Exception Handling** | `try/catch` used in `enrollStudentInCourse()` when course is at capacity |

---

## Getting Started

### Prerequisites
- A C++ compiler (e.g. `g++`, MinGW on Windows, or Clang)
- Windows OS recommended (uses `system("cls")` and `system("pause")`)

### Compilation

```bash
g++ -o EnrollmentSystem main.cpp
```

### Running

```bash
./EnrollmentSystem
```

---

## Usage

### Main Menu
```
ENROLLMENT MANAGEMENT SYSTEM
1. Student
2. Admin
3. Exit
```

### Logging In
There is no password system — simply enter your **name** and **ID** when prompted. Admin access is open to anyone who selects the Admin menu option.

### Course Code Format
Course codes follow the pattern `[DEPT][LEVEL]`, for example:
- `CS200` → Department: `CS`, Level: `200`
- `MATH100` → Department: `MATH`, Level: `100`

The search functions use this format to filter results.

### Fee Calculation
```
Total Fee = Sum of (Credit Hours per Course × 5,000)
```

---

## Project Structure

```
EnrollmentSystem/
│
├── main.cpp      # All source code (classes + main logic)
└── README.md
```

---

## Known Limitations

- **No authentication** — Anyone can access the Admin menu without credentials
- **No file handling** — All data is lost when the program exits; pre-set test data is hardcoded in `main()`
- **`dropCourse()` bug** — The `count` variable is uninitialized, causing undefined behavior
- **`addFromWaitlist()` bug** — Uses a local `indent` variable instead of properly updating the course's enrolled student count
- **No duplicate enrollment check** — A student can enroll in the same course multiple times
- **Windows-specific** — Uses `system("cls")` and `system("pause")`

---

## Future Improvements

- Add login authentication with hashed passwords for Admin
- Implement file handling or a database to persist data between sessions
- Fix `dropCourse()` and `addFromWaitlist()` bugs
- Add duplicate enrollment detection
- Add cross-platform terminal support
- Implement a transcript / grade record system
- Add a course schedule with time slots and conflict detection

---

## License

This project is open source and available under the [MIT License](LICENSE).
