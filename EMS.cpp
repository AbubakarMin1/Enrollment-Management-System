#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <cstdlib>
using namespace std;

// courses with specific ids, credit hours, instructors, and an enrollment capacity.
// account making for students with a specific ID, enroll into courses, check enrolled courses,
// and check available courses
// admin should be able to make an account, add a course, edit the course capacity, and general information
// seperate class for courses, also ques in waitlist.
// enrollment system class, derived from course and student, courses vector, 

// Base class
class Person 
{
    public:
    string name;
    int ID;
    virtual void display() = 0; // Pure virtual function
};

class Courses {
public:
    string courseCode;
    string courseName;
    string instructorName;
    int courseCredits;
    int courseCapacity;
    int enrolledStudents;
    queue<int> waitlist;

    // Constructor
    Courses()
    {
        courseCode = "";
        courseName = "";
        courseCredits = 0;
        courseCapacity = 0;
        enrolledStudents = 0;
        instructorName = "";
    }
    Courses(string code, string name, string insname, int credits, int capacity, int es) : courseCode(code), courseName(name), courseCredits(credits), courseCapacity(capacity), enrolledStudents(es), instructorName(insname) {}

    // Copy constructor
    Courses(const Courses& other) : courseCode(other.courseCode), courseName(other.courseName), courseCredits(other.courseCredits), courseCapacity(other.courseCapacity), waitlist(other.waitlist), enrolledStudents(other.enrolledStudents), instructorName(other.instructorName) {}
    
    // waitlist Functions //adding to it, getting the students from it and displaying it 
    void displayWaitlist() { cout << waitlist.front(); }
    
    // Getters
    string getCourseCode() { return courseCode; }
    string getCourseName() { return courseName; }
    string getCourseInstructor() { return instructorName; }
    int getCourseCredits() { return courseCredits; }
    int getCourseCapacity() { return courseCapacity; }
    int getES() {return enrolledStudents; };

    // Setters
    void setCourseCode(const string& code) { courseCode = code; }
    void setCourseName(const string& name) { courseName = name; }
    void setCourseInstructor(const string& ins) { instructorName = ins; }
    void setCourseCredits(int credits) { courseCredits = credits; }
    void setCourseCapacity(int capacity) { courseCapacity = capacity; }
    void setES(int ES) {enrolledStudents = ES; }

    friend ostream& operator<<(ostream& os, const Courses& c) {
        os << "Course Code: " << c.courseCode << "\n"
           << "Course Name: " << c.courseName << "\n"
           << "Course Credits: " << c.courseCredits << "\n"
           << "Course Capacity: " << c.courseCapacity;
        return os;
    }
    
};

// Derived class
class Student : public Person 
{
    public:
    // int StudenID;
    // string Studentname;
    vector<Courses> enrolledCourses; 

    Student()
    {
        ID = 0;
        name = "";
        vector<Courses> enrolledCourses;
    }
    // Student(int ID)
    // {
    //     ID = ID;
    // }
    Student(int sID, string sName)
    {
        ID = sID;
        name = sName;
    }
    Student(const Student& student) // copy constructor
    {
        name = student.name;
        ID = student.ID;
        
        for (auto student : student.enrolledCourses)
        {
            enrolledCourses.push_back(student);   //check this
        }

    }
    // Student(int ID, string Name, vector<Courses> courses)
    // {
    //     ID = ID;
    //     name = Name;
    //     enrolledCourses = courses;
    // }

    void SetStudentID(int SID) { ID = SID; }
    void SetStudentName(string sname) { name = sname; }
    int GetStudentID() { return ID; }
    string GetStudentName() { return name; }

    // void SetStudentCourses(vector<Courses> ECourses)
    // {
    //     enrolledCourses = ECourses;
    // }

    // vector<Courses> GetStudentCourses()
    // {
    //     return enrolledCourses;
    // }
    void enrollCourse(Courses& c)  
    {
        // Check if the course is not full
        // if (c->getCourseCapacity() > c->enrolledStudents.size()) {
        if (c.getCourseCapacity() > c.getES()) 
        {
            enrolledCourses.push_back(c);
            //c.enrolledStudents.push_back(GetStudentID()); //check this
            c.enrolledStudents++; // check this
            // cout<<"bruh";
        } 
        else 
        {
            cout << "Course is full. You are added to the waitlist." << endl;
            c.waitlist.push(GetStudentID()); // pushing student Id in waitlist
        }
    }

    void dropCourse(Courses& c)
    {
        int count;
        for (auto &course : enrolledCourses)
        {
            if (c.getCourseCode() == course.getCourseCode())
            {
                enrolledCourses.erase(count + enrolledCourses.begin());
            }
            count++;
        }
    }
    // // find alternate to access classes through classes
    // // none found just make functions accessing classes through other functions, alternate functions
    void altcodefordrop(int num) 
    {
        cout<<"Course Dropped Succesfully"<<endl;
        dropCourse(enrolledCourses[num-1]); 
    }

    void displayEnrolledCourses() 
    {
        cout << "Enrolled courses for student " << ID << ":" << endl;
        for (auto course : enrolledCourses) 
        {
         cout << course.getCourseCode() << " - " << course.getCourseName() << endl;
        }
    }
    void generateFee() 
    {
        int totalFee = 0;
        for (auto course : enrolledCourses) 
        {
            totalFee += course.getCourseCredits() * 5000; // fees per credit hour is 5000, constant set
        }
        cout << "Total Fee for student " << ID << ": " << totalFee <<"$"<< endl;
    }
    void display() override 
    {
        cout<<"Student Name: "<<name<<endl;
        cout<<"Student ID: "<<ID<<endl;
    }
};

class Admin : public Person 
{
    public:
    int adminID;
    Admin() { adminID = 0; }
    Admin(int IDA) { adminID = IDA; }
    Admin(int IDA, string n) { adminID = IDA; name = n; }
    // Copy constructor
    Admin(Admin& other) { name = other.name; adminID = other.adminID; } 
    int getIDA() { return adminID; }
    void setIDA(int x) { adminID = x; }   
    // Overriding the display function
    void display() override 
    {
        cout<<"Admin Name: "<<name<<endl;
        cout<<"Admin ID: "<<adminID<<endl;
    }
};
class EnrollmentSystem 
{
    public:
    int count;
    vector<Courses> coursevector;
    vector<Student> studentvector;
    vector<Admin> adminvector;
    EnrollmentSystem() {} 
    void fillCourses(Courses& c) { coursevector.push_back(c); }
    void fillStudents(Student& s) { studentvector.push_back(s); }
    void enrollStudentInCourse(Student& s, Courses& c)
    {
        try
        {
            if (c.getES() >= c.getCourseCapacity())
            {
            throw s.GetStudentID();
            }
            s.enrollCourse(c);

            cout<<"Enrollment succesful"<<endl;
        }
        catch(int x)
        {
            c.waitlist.push(x);
            cout<<"Course Capacity has been reached, you will be added to the waitlist"<<endl;
        }

    }
    void displayEnrollmentStatus() 
    {
        // for (auto course : coursevector) 
        //  {
        //     cout<<"Course: "<<course.getCourseCode()<<endl;
        //     cout<<"Enrolled Students: "<<endl;
        //     for (auto& student : course.enrolledStudents) 
        //     {
        //         student->display();
        //     }
        // }

        for (auto students : studentvector)
        {
            cout<< students.GetStudentName()<<" "<<students.GetStudentID()<<endl;
            cout<<"Enrolled Courses: "<<endl;
            students.displayEnrolledCourses();
        }
    }
    void displayAllCourses()
    {
        int c=0;
        for (auto courses : coursevector)
        {
            c++;
            cout<<c<<". "<<courses.getCourseCode()<<" - "<<courses.getCourseName()<<endl;
        }
    }
    void Courseadd(Courses& c)
    {
        coursevector.push_back(c);
    }
    void increasecap(Courses &c)
    {
        for (auto &course : coursevector)
        {
            if (c.getCourseCode() == course.getCourseCode())
            {
                int temp = 0;
                cout<<endl<<"How much do you want to increase the cap by? (Enter Integer)"<<endl;
                cin>>temp;
                temp = temp + c.getCourseCapacity();
                course.setCourseCapacity(temp);
                addFromWaitlist(c);
            }
        }
    }
    // Method to remove students from course’s waitlist and enroll
    void removestudent(Student& s)
    {
        count = 0;
        for (auto &student : studentvector)
        {
            if(student.GetStudentID() == s.GetStudentID())
            {
                coursevector.erase(coursevector.begin() + count);
            }
            count++;
        }
    }
    void removecourse(Courses& c)
    {
        count = 0;
        for (auto &course : coursevector)
        {
            if(course.getCourseCode() == c.getCourseCode())
            {
                coursevector.erase(coursevector.begin() + count);
            }
            count++;
        }
    }
    void removestudentfromcourse(Student &s, Courses &c)
    {
        for (auto &student : studentvector)
        {
            if (s.GetStudentID() == student.GetStudentID())
            {
                student.dropCourse(c);
            }
        }
    }
    // them in the course until waitlist is empty or max capacity is reached again
    void addFromWaitlist(Courses& c) // call this whenever class capacity is increased
    {
        int temp;
        int indent = c.getES();
        while (!c.waitlist.empty() && c.getES() < c.getCourseCapacity()) 
        {
            temp = c.waitlist.front();
            c.waitlist.pop();
            for (auto &student : studentvector)
            {
                if (temp == student.GetStudentID())
                {
                    student.enrollCourse(c);
                    indent++;
                    c.setES(indent);
                }
            }
            // Student s = c.waitlist.front();
            // c.waitlist.pop();
            // enrollStudentInCourse(s, c);
        }
    }
    template<class T>
    void searchCourseByInstructor(T instructor) 
    {
        for (auto& course : coursevector) 
        {
            if (course.getCourseInstructor() == instructor) 
            {
                cout<<course.getCourseCode()<<" - "<<course.getCourseName()<<endl;
            }
        }
    }
    template<class T>
    void searchCourseByLevel(T level) 
    {
        // if (course.getLevel() == level) 
        // {
        //     std::cout << *course << std::endl;
        // }
        bool tim = 1;
        string temp;
        for (auto& course : coursevector) 
        {
            temp = course.getCourseCode();
            temp = temp.substr(temp.length() - level.length(),level.length());
            for (int i = 0; i<temp.length(); i++)
            {
                if (level[i] != temp[i]) { tim = false; break; }
            }
            if (tim == 0) { cout<<"Course was not found"<<endl; }
            if (tim == 1)
            {
                cout<<course.getCourseCode()<<" - "<<course.getCourseName()<<endl;
            }
        }
    }
    template<class T>
    void searchCourseByDept(T dept) 
    {
        bool tim = 1;
        string temp;
        // if (course.getDept() == dept) 
        // {
        //     std::cout << *course << std::endl;
        // }
        for (auto& course : coursevector) 
        {
           temp = course.getCourseCode();
           temp = temp.substr(0,dept.length());
           for (int i = 0; i<temp.length(); i++)
           {
                if (dept[i] != temp[i])
                {
                    tim = false;
                }
           }
            if (tim == 0) { cout<<"Course was not found"<<endl; }
            if (tim == 1)
            {
                cout<<course.getCourseCode()<<" - "<<course.getCourseName()<<endl;
            }
        }
    }
    void enrolledcoursesforstudent(int id)
    {
        for (auto &student : studentvector)
        {
            if(student.GetStudentID() == id) { student.displayEnrolledCourses(); }
        }
    }
    void dropcourseforstudent(int coursenum, int sid)
    {
        // int i;
        // for (auto &student : studentvector)
        // {
        //     if(student.GetStudentID() == sid)
        //     {
        //         student.dropCourse(studentvector[i]);
        //     }
        //     i++;
        // }
        for (auto &student : studentvector)
        {
            if(student.GetStudentID() == sid)
            {
                student.altcodefordrop(coursenum);
            }
        }

    }
    void feechallan(int sid)
    {
        for (auto &student : studentvector)
        {
            if(student.GetStudentID() == sid)
            {
                student.generateFee();
            }
        }
    }
    void tempenrollfunction(int sid, int jig)
    {
        for (auto &student : studentvector)
        {
            if (sid == student.GetStudentID())
            {
                enrollStudentInCourse(student,coursevector[jig-1]);
                // cout<<"Enrolled!";
            }
        }
    }
};

int main()
{
    // // // you can test your own variables and functions to see // // //
    // // // no file handling used so can't use previous stored values // // //
    Courses a("CS200","Bruh", "Waqar",3,4, 1);
    Courses b("EE100","lol", "some",3,6, 1);
    Courses c("MATH100","Bruh2", "someguy",3,9, 1);
    Student g(42,"zohaib" );
    Student f(11, "rohat");
    Student k(91, "jahangir");
    f.enrollCourse(a);
    g.enrollCourse(a);
    g.enrollCourse(c);

    int choice,login;
    int id12;
    string name1;
    string code1;
    string ins1;
    int cap1;
    int credits1;
    string name12;
    bool mainmenu = 1;
    EnrollmentSystem start;
    start.fillCourses(a);
    start.fillCourses(b);
    start.fillStudents(g);
    start.fillStudents(f);
    while (mainmenu == 1)
    {
        cout << "ENROLLMENT MANAGEMENT SYSTEM" << endl;
        cout << "1. Student" << endl;
        cout << "2. Admin" << endl;
        cout << "3. Exit" << endl;
        cin>>login;
        // switch (login)
        //     case 1:

        //     case 2:

        //     case 3:
        if (login == 1)
        {
            cout<<"Enter Name, student ID"<<endl;
            cin>>name12;
            cin>>id12;
            Student s1(id12,name12);
            start.fillStudents(s1);
            system("pause");
            system("CLS");
            bool loop =1;
            while (loop == 1)
            {
                cout<<"Choose an option: "<<endl;
                cout << " 1. Enroll in Course" << endl;
                cout << " 2. Search Courses by Level" << endl;
                cout << " 3. Search Courses by Department" << endl;
                cout << " 4. Search Courses by Instructor" << endl;
                cout << " 5. Drop Course" << endl;
                cout << " 6. Generate fee challan" << endl;
                cout << " 7. Exit"<<endl;
                cin>>choice;

                if (choice == 1)
                {
                    start.displayAllCourses();
                    int corse;
                    cout<<"Choose a course you would like to enroll in"<<endl;
                    cin>>corse;
                    start.tempenrollfunction(id12,corse);
                    // Courses c1 = start.coursevector[corse-1];
                    // start.enrollStudentInCourse(s1,c1);
                }
                if (choice == 2)
                {
                    string lev;
                    cout << "Enter Course level: " << endl;
                    cin>>lev;
                    start.searchCourseByLevel(lev);
                }
                if (choice == 3)
                {
                    string de;
                    cout << "Enter Course department: " << endl;
                    cin >> de;
                    start.searchCourseByDept(de);
                }
                if (choice == 4)
                {
                    string In;
                    cout << "Enter name of instructor you want a course with: " << endl;
                    cin >> In;
                    start.searchCourseByInstructor(In);
                }
                if (choice == 5)
                {
                    int r;
                    //start.s1.displayCourses()//
                    start.enrolledcoursesforstudent(id12);
                    cout<<endl;
                    cout << "Which course are you dropping? " << endl;
                    cin>>r;
                    start.dropcourseforstudent(r,id12);
                }
                if (choice == 6)
                {
                    start.feechallan(id12);
                }
                if (choice == 7)
                {
                    loop = 0;
                    system("cls");
                }
                system("pause");
            }
        }
        else if(login == 2)
        {
            cout<<"Enter Name, admin ID"<<endl;
            cin>>name12;
            cin>>id12;
            Admin a1(id12,name12);
            system("pause");
            system("CLS");
            bool loop1 = 1;
            while (loop1 == 1)
            {
                cout << " 1. Add Course " << endl;
                cout << " 2. Remove Course" << endl;
                cout << " 3. Increase Course Cap" << endl;
                cout << " 4. Expel Student" << endl;
                cout << " 5. Exit"<<endl;
                cin>>choice;

                if (choice == 1)
                {
                    cout << "Enter course name, course code, instructor name, course cap, course credits " << endl;
                        cin >> name1;
                        cin >> code1;
                        cin >> ins1;
                        cin >> cap1;
                        cin >> credits1;
                        Courses l1(code1, name1, ins1, 0, credits1 , cap1);
                        start.Courseadd(l1);
                }
                if (choice == 2)
                {
                    int b;
                    start.displayAllCourses();
                    cout<<"Choose the course you would like to remove"<<endl;
                    cin>>b;
                    start.coursevector.erase(start.coursevector.begin() + (b-1));

                    // Courses z = start.coursevector[b-1];
                    // start.removecourse(z);
                }
                if (choice == 3)
                {
                    int f;
                    start.displayAllCourses();
                    cout<<"Enter the course number "<<endl;
                    cin>>f;
                    start.increasecap(start.coursevector[f-1]);
                }
                if (choice == 4)
                {
                    int j,cs;
                    cout << "Enter the ID of student: " << endl;
                    cin>>j;
                    for(auto &student : start.studentvector)
                    {
                        if (student.GetStudentID() == j)
                        {
                            start.studentvector.erase(start.studentvector.begin() + cs);
                            cout<<"Student Expelled"<<endl;
                        }
                        cs++;
                    }

                    // Student o = start.studentvector[j-1];
                    // start.removestudent(o);

                }
                if (choice == 5)
                {
                    loop1 = 0;
                    system("cls");
                }
            }
        }
        else 
            {
                mainmenu = 0;
                system("cls");
            }
    }
    
}
