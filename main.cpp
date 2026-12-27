#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct Student
{
    int id{};
    std::string name, email, department;
};

struct Faculty
{
    int id{};
    std::string name, email, department;
};

struct Course
{
    int id{};
    std::string title, department;
    int credits{};
};

struct Enrollment
{
    int studentId{}, courseId{};
    std::string grade{"N/A"};
};

class UniversitySystem
{
private:
    std::vector<Student> students;
    std::vector<Faculty> faculty;
    std::vector<Course> courses;
    std::vector<Enrollment> enrollments;

    const fs::path dataDir{"data"};

    static std::string clean(std::string value)
    {
        // The simple text storage format uses | as a field separator.
        value.erase(std::remove(value.begin(), value.end(), '|'), value.end());
        return value;
    }

    static int readInt(const std::string& prompt)
    {
        int value;
        while (true)
        {
            std::cout << prompt;
            if (std::cin >> value)
            {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
            std::cout << "Invalid number. Please try again.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    static std::string readText(const std::string& prompt)
    {
        std::string value;
        do
        {
            std::cout << prompt;
            std::getline(std::cin, value);
            value = clean(value);
            if (value.empty()) std::cout << "This field cannot be empty.\n";
        }
        while (value.empty());
        return value;
    }

    template <typename T>
    static bool containsId(const std::vector<T>& records, int id)
    {
        return std::any_of(records.begin(), records.end(),
                           [id](const T& item)
        {
            return item.id == id;
        });
    }

    const Student* findStudent(int id) const
    {
        auto it = std::find_if(students.begin(), students.end(),
                               [id](const Student& s)
        {
            return s.id == id;
        });
        return it == students.end() ? nullptr : &*it;
    }

    const Course* findCourse(int id) const
    {
        auto it = std::find_if(courses.begin(), courses.end(),
                               [id](const Course& c)
        {
            return c.id == id;
        });
        return it == courses.end() ? nullptr : &*it;
    }

    void loadData()
    {
        fs::create_directories(dataDir);
        std::string line;

        std::ifstream sf(dataDir / "students.txt");
        while (std::getline(sf, line))
        {
            std::istringstream in(line);
            Student s;
            std::string id;
            if (std::getline(in, id, '|') &&
                    std::getline(in, s.name, '|') &&
                    std::getline(in, s.email, '|') &&
                    std::getline(in, s.department, '|'))
            {
                try
                {
                    s.id = std::stoi(id);
                    students.push_back(s);
                }
                catch (...)
                {
                    std::cerr << "Skipped invalid student record.\n";
                }
            }
        }

        std::ifstream ff(dataDir / "faculty.txt");
        while (std::getline(ff, line))
        {
            std::istringstream in(line);
            Faculty f;
            std::string id;
            if (std::getline(in, id, '|') &&
                    std::getline(in, f.name, '|') &&
                    std::getline(in, f.email, '|') &&
                    std::getline(in, f.department, '|'))
            {
                try
                {
                    f.id = std::stoi(id);
                    faculty.push_back(f);
                }
                catch (...)
                {
                    std::cerr << "Skipped invalid faculty record.\n";
                }
            }
        }

        std::ifstream cf(dataDir / "courses.txt");
        while (std::getline(cf, line))
        {
            std::istringstream in(line);
            Course c;
            std::string id, credits;
            if (std::getline(in, id, '|') &&
                    std::getline(in, c.title, '|') &&
                    std::getline(in, c.department, '|') &&
                    std::getline(in, credits, '|'))
            {
                try
                {
                    c.id = std::stoi(id);
                    c.credits = std::stoi(credits);
                    courses.push_back(c);
                }
                catch (...)
                {
                    std::cerr << "Skipped invalid course record.\n";
                }
            }
        }

        std::ifstream ef(dataDir / "enrollments.txt");
        while (std::getline(ef, line))
        {
            std::istringstream in(line);
            Enrollment e;
            std::string studentId, courseId;
            if (std::getline(in, studentId, '|') &&
                    std::getline(in, courseId, '|') &&
                    std::getline(in, e.grade, '|'))
            {
                try
                {
                    e.studentId = std::stoi(studentId);
                    e.courseId = std::stoi(courseId);
                    enrollments.push_back(e);
                }
                catch (...)
                {
                    std::cerr << "Skipped invalid enrollment record.\n";
                }
            }
        }
    }

    void saveData() const
    {
        auto write = [](const fs::path& path, const auto& records, auto formatter)
        {
            std::ofstream out(path, std::ios::trunc);
            if (!out) throw std::runtime_error("Cannot write " + path.string());
            for (const auto& record : records) formatter(out, record);
        };

        write(dataDir / "students.txt", students, [](auto& out, const Student& s)
        {
            out << s.id << '|' << s.name << '|' << s.email << '|' << s.department << '\n';
        });
        write(dataDir / "faculty.txt", faculty, [](auto& out, const Faculty& f)
        {
            out << f.id << '|' << f.name << '|' << f.email << '|' << f.department << '\n';
        });
        write(dataDir / "courses.txt", courses, [](auto& out, const Course& c)
        {
            out << c.id << '|' << c.title << '|' << c.department << '|' << c.credits << '\n';
        });
        write(dataDir / "enrollments.txt", enrollments, [](auto& out, const Enrollment& e)
        {
            out << e.studentId << '|' << e.courseId << '|' << e.grade << '\n';
        });
    }

    void addStudent()
    {
        Student s;
        s.id = readInt("Student ID: ");
        if (s.id <= 0 || containsId(students, s.id))
        {
            std::cout << "ID must be positive and unique.\n";
            return;
        }
        s.name = readText("Full name: ");
        s.email = readText("Email: ");
        s.department = readText("Department: ");
        students.push_back(s);
        saveData();
        std::cout << "Student added successfully.\n";
    }

    void listStudents() const
    {
        std::cout << "\n--- STUDENTS ---\n";
        std::cout << std::left << std::setw(8) << "ID" << std::setw(26) << "NAME"
                  << std::setw(32) << "EMAIL" << "DEPARTMENT\n";
        for (const auto& s : students)
            std::cout << std::left << std::setw(8) << s.id << std::setw(26) << s.name
                      << std::setw(32) << s.email << s.department << '\n';
        if (students.empty()) std::cout << "No students found.\n";
    }

    void searchStudent() const
    {
        int id = readInt("Enter student ID: ");
        const Student* s = findStudent(id);
        if (!s)
        {
            std::cout << "Student not found.\n";
            return;
        }
        std::cout << "ID: " << s->id << "\nName: " << s->name
                  << "\nEmail: " << s->email << "\nDepartment: " << s->department << '\n';
    }

    void deleteStudent()
    {
        int id = readInt("Student ID to delete: ");
        auto it = std::remove_if(students.begin(), students.end(),
                                 [id](const Student& s)
        {
            return s.id == id;
        });
        if (it == students.end())
        {
            std::cout << "Student not found.\n";
            return;
        }
        students.erase(it, students.end());
        enrollments.erase(std::remove_if(enrollments.begin(), enrollments.end(),
                                         [id](const Enrollment& e)
        {
            return e.studentId == id;
        }), enrollments.end());
        saveData();
        std::cout << "Student and related enrollments deleted.\n";
    }

    void addFaculty()
    {
        Faculty f;
        f.id = readInt("Faculty ID: ");
        if (f.id <= 0 || containsId(faculty, f.id))
        {
            std::cout << "ID must be positive and unique.\n";
            return;
        }
        f.name = readText("Full name: ");
        f.email = readText("Email: ");
        f.department = readText("Department: ");
        faculty.push_back(f);
        saveData();
        std::cout << "Faculty member added.\n";
    }

    void listFaculty() const
    {
        std::cout << "\n--- FACULTY ---\n";
        for (const auto& f : faculty)
            std::cout << f.id << " | " << f.name << " | " << f.email
                      << " | " << f.department << '\n';
        if (faculty.empty()) std::cout << "No faculty records found.\n";
    }

    void addCourse()
    {
        Course c;
        c.id = readInt("Course ID: ");
        if (c.id <= 0 || containsId(courses, c.id))
        {
            std::cout << "ID must be positive and unique.\n";
            return;
        }
        c.title = readText("Course title: ");
        c.department = readText("Department: ");
        c.credits = readInt("Credits: ");
        if (c.credits <= 0 || c.credits > 10)
        {
            std::cout << "Credits must be between 1 and 10.\n";
            return;
        }
        courses.push_back(c);
        saveData();
        std::cout << "Course added successfully.\n";
    }

    void listCourses() const
    {
        std::cout << "\n--- COURSES ---\n";
        for (const auto& c : courses)
            std::cout << c.id << " | " << c.title << " | " << c.department
                      << " | " << c.credits << " credits\n";
        if (courses.empty()) std::cout << "No courses found.\n";
    }

    void enrollStudent()
    {
        int sid = readInt("Student ID: ");
        int cid = readInt("Course ID: ");
        if (!findStudent(sid))
        {
            std::cout << "Student does not exist.\n";
            return;
        }
        if (!findCourse(cid))
        {
            std::cout << "Course does not exist.\n";
            return;
        }
        const bool exists = std::any_of(enrollments.begin(), enrollments.end(),
                                        [sid, cid](const Enrollment& e)
        {
            return e.studentId == sid && e.courseId == cid;
        });
        if (exists)
        {
            std::cout << "Student is already enrolled in this course.\n";
            return;
        }
        enrollments.push_back({sid, cid, "N/A"});
        saveData();
        std::cout << "Enrollment completed.\n";
    }

    void listEnrollments() const
    {
        std::cout << "\n--- ENROLLMENTS ---\n";
        for (const auto& e : enrollments)
        {
            const Student* s = findStudent(e.studentId);
            const Course* c = findCourse(e.courseId);
            if (s && c)
                std::cout << s->name << " | " << c->title << " | Grade: " << e.grade << '\n';
        }
        if (enrollments.empty()) std::cout << "No enrollments found.\n";
    }

    void assignGrade()
    {
        int sid = readInt("Student ID: ");
        int cid = readInt("Course ID: ");
        auto it = std::find_if(enrollments.begin(), enrollments.end(),
                               [sid, cid](const Enrollment& e)
        {
            return e.studentId == sid && e.courseId == cid;
        });
        if (it == enrollments.end())
        {
            std::cout << "Matching enrollment not found.\n";
            return;
        }
        std::string grade = readText("Grade (A, A-, B+, B, B-, C+, C, D, F): ");
        std::transform(grade.begin(), grade.end(), grade.begin(),
                       [](unsigned char ch)
        {
            return static_cast<char>(std::toupper(ch));
        });
        const std::vector<std::string> allowed{"A","A-","B+","B","B-","C+","C","D","F"};
        if (std::find(allowed.begin(), allowed.end(), grade) == allowed.end())
        {
            std::cout << "Invalid grade.\n";
            return;
        }
        it->grade = grade;
        saveData();
        std::cout << "Grade saved.\n";
    }

    void showReport() const
    {
        std::cout << "\n========== UNIVERSITY SUMMARY ==========\n"
                  << "Total students:    " << students.size() << '\n'
                  << "Total faculty:     " << faculty.size() << '\n'
                  << "Total courses:     " << courses.size() << '\n'
                  << "Total enrollments: " << enrollments.size() << '\n'
                  << "========================================\n";
    }

    static void printMenu()
    {
        std::cout << "\n========== UNIVERSITY MANAGEMENT SYSTEM ==========\n"
                  << " 1. Add student          2. List students\n"
                  << " 3. Search student       4. Delete student\n"
                  << " 5. Add faculty          6. List faculty\n"
                  << " 7. Add course           8. List courses\n"
                  << " 9. Enroll student      10. List enrollments\n"
                  << "11. Assign grade        12. Academic summary\n"
                  << " 0. Exit\n"
                  << "===================================================\n";
    }

public:
    UniversitySystem()
    {
        loadData();
    }

    void run()
    {
        while (true)
        {
            printMenu();
            int choice = readInt("Select an option: ");
            try
            {
                switch (choice)
                {
                case 1:
                    addStudent();
                    break;
                case 2:
                    listStudents();
                    break;
                case 3:
                    searchStudent();
                    break;
                case 4:
                    deleteStudent();
                    break;
                case 5:
                    addFaculty();
                    break;
                case 6:
                    listFaculty();
                    break;
                case 7:
                    addCourse();
                    break;
                case 8:
                    listCourses();
                    break;
                case 9:
                    enrollStudent();
                    break;
                case 10:
                    listEnrollments();
                    break;
                case 11:
                    assignGrade();
                    break;
                case 12:
                    showReport();
                    break;
                case 0:
                    saveData();
                    std::cout << "Goodbye!\n";
                    return;
                default:
                    std::cout << "Invalid option. Try again.\n";
                }
            }
            catch (const std::exception& ex)
            {
                std::cerr << "Operation failed: " << ex.what() << '\n';
            }
        }
    }
};

int main()
{
    try
    {
        UniversitySystem system;
        system.run();
    }
    catch (const std::exception& ex)
    {
        std::cerr << "Fatal error: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
