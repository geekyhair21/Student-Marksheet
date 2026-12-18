#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>
#include <algorithm>

struct Student
{
    char division;
    std::string name;
    int rollno;
    double marks;
};

void LoadStudents(std::vector<Student>& students, bool& success);
void SaveStudents(const std::vector<Student>& students);

void Printmenu(std::string& choice);
void Adddetails(std::vector<Student>& students);
void Editdetails(std::vector<Student>& students);
void Sortbymarks(std::vector<Student>& students);
void Sortbyrollno(std::vector<Student>& students);
void Displaymarksheet(const std::vector<Student>& students);

bool comparemarks(const Student& a, const Student& b);
bool comparerollno(const Student& a, const Student& b);

int main()
{
    bool success = false;
    std::vector<Student> students;
    LoadStudents(students, success);

    if (success)
    {
        std::cout << "\nPrevious Data Loaded Successfully.\n\n";
    }

    std::string choice;

    while(true)
    {
        Printmenu(choice);

        if (choice == "1")
        {
            Adddetails(students);
            SaveStudents(students);
        }

        else if (choice == "2")
        {
            Editdetails(students);
            SaveStudents(students);
        }

        else if (choice == "3")
        {
            Sortbymarks(students);
            Displaymarksheet(students);
        }

        else if (choice == "4")
        {
            Sortbyrollno(students);
            Displaymarksheet(students);
        }

        else if (choice == "5")
        {
            std::cout << "COOl, We End Here.\n\n";
            break;
        }

        else
        {
            std::cout << "Choose a number between 1-5.\n\n";
        }
    }
}

void LoadStudents(std::vector<Student>& students, bool& success)
{
    std::ifstream Marksheet("students.txt");

    if (!Marksheet.is_open())
    {
        std::cout << "\nPrevious Data Not Found.\n";
        return;
    }
    
    std::string del1, del2, del3, del4;

    while (std::getline(Marksheet, del1, '|') && // std::getline also acts as a indication to the end of file or an error.
           std::getline(Marksheet, del2, '|') && 
           std::getline(Marksheet, del3, '|') &&
           std::getline(Marksheet, del4)) // All four reads should be successfull before we process a record. if even one fails the condition becomes false and the loop ends.
    {
        if (del1.size() != 1)
        {
            continue;
        }

        Student student;

        student.division = del1[0];
        student.name = del2;
        student.rollno = std::stoi(del3);
        student.marks = std::stod(del4);

        students.push_back(student);
    }

    Marksheet.close();

    success = true;
}

void SaveStudents(const std::vector<Student>& students)
{
    std::ofstream Marksheet("students.txt");

    if (!Marksheet.is_open())
    {
        std::cout << "\nUnable to Open File." << '\n';
        return;
    }

    for (const Student& student : students)
    {
        Marksheet << student.division << "|" << student.name << "|" << student.rollno << "|" << student.marks << '\n';
    }
    
    if (!Marksheet)
    {
        std::cout << "\nError while writing to file.\n";
        return;
    }
    
    std::cout << "\nStudent details saved successfully.\n";
}

void Printmenu(std::string& choice)
{
    std::cout << "\n=================================STUDENTS MARKSHEET=================================\n\n";
    std::cout << "1. Add Details.\n";
    std::cout << "2. Edit Details\n";
    std::cout << "3. Sort by Marks.\n";
    std::cout << "4. Sort by Rollno.\n";
    std::cout << "5. Exit Marksheet.\n\n";

    std::cout << "Choose a number between 1-5: ";

    std::getline(std::cin, choice);
    std::cout << '\n';
}

void Adddetails(std::vector<Student>& students)
{
    int i;
    std::cout << "Enter the No. of Students data you want to Add: ";
    std::cin >> i;

    for (int j = 1; j <= i; j++)
    {
        Student Newstudent;

        std::cout << "\nStudent " << j << ":" << '\n';

        std::cout << "Division: ";
        std::cin >> Newstudent.division;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Name: ";
        std::getline(std::cin, Newstudent.name);

        std::cout << "Rollno: ";
        std::cin >> Newstudent.rollno;

        std::cout << "Marks: ";
        std::cin >> Newstudent.marks;

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        students.push_back(Newstudent);
    }
}

void Editdetails(std::vector<Student>& students)
{
    char EDiv;
    int ERoll;
    std::cout << "\nWhat Division does the Student belong to: ";
    std::cin >> EDiv;
    std::cout << "What Rollno does the Student hold: ";
    std::cin >> ERoll;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << '\n';

    std::size_t i = 0;

    for (; i < students.size(); i++)
    {
        if (students[i].division == EDiv && students[i].rollno == ERoll)
        {
            while(true)
            {
                std::string ask;
                std::cout << "1. Name: " << students[i].name << '\n';
                std::cout << "2. Division: " << students[i].division << '\n';
                std::cout << "3. Rollno: " << students[i].rollno << '\n';
                std::cout << "4. Marks: " << students[i].marks << '\n';
                std::cout << "5. Exit.\n\n";

                std::cout << "What Detail do you want to Edit(Choose a No. between 1-5): ";
                std::getline(std::cin, ask);

                if (ask == "1")
                {
                    std::string Newname;
                    std::cout << "Enter New Name: ";
                    std::getline(std::cin, Newname);
                    students[i].name = Newname;

                    std::cout << "\nNew Name (" << students[i].name << ") Successfully Saved.\n\n"; 
                }
                
                else if (ask == "2")
                {
                    char Newdivision;
                    std::cout << "Enter New Division: ";
                    std::cin >> Newdivision;
                    std::cin.ignore();
                    students[i].division = Newdivision;

                    std::cout << "\nNew Division (" << students[i].division << ") Successfully Saved.\n\n";
                }

                else if (ask == "3")
                {
                    int Newrollno;
                    std::cout << "Enter New Rollno: ";
                    std::cin >> Newrollno;
                    std::cin.ignore();
                    students[i].rollno = Newrollno;

                    std::cout << "\nNew Rollno. (" << students[i].rollno << ") Successfully Saved.\n\n";
                }

                else if (ask == "4")
                {
                    double Newmarks;
                    std::cout << "Enter New Marks: ";
                    std::cin >> Newmarks; 
                    std::cin.ignore();
                    students[i].marks = Newmarks;

                    std::cout << "\nNew Marks (" << students[i].marks << ") Successfully Saved.\n\n";
                }

                else if (ask == "5")
                {
                    break;
                }

                else
                {
                    std::cout << "\nChoose a No. between 1-5.\n\n";
                }
            }

            break;
        }
    }

    if (i == students.size())
    {
        std::cout << "\nStudent Not Found.\n\n";
    }
}

void Sortbymarks(std::vector<Student>& students)
{
    std::sort(students.begin(), students.end(), comparemarks);
}

void Sortbyrollno(std::vector<Student>& students)
{
    std::sort(students.begin(), students.end(), comparerollno);
}

void Displaymarksheet(const std::vector<Student>& students)
{
    std::cout << "\nWhat Division do you want to see Sorted: ";
    char Indivision;
    std::cin >> Indivision;
    std::cin.ignore();

    bool Found = false;

    for (const Student& student : students)
    {
        if (student.division == Indivision)
        {
            Found = true;
            
            std::cout << "\nName: " << student.name << '\n';
            std::cout << "Division: " << student.division << '\n';
            std::cout << "Rollno: " << student.rollno << '\n';
            std::cout << "Marks: " << student.marks << '\n' << '\n';
        }
    }

    if (!Found)
    {
        std::cout << "\nNo such Division Exists\n\n";
        return;
    }
}

bool comparemarks(const Student& a, const Student& b)
{
    return a.marks > b.marks;
}

bool comparerollno(const Student& a, const Student& b)
{
    return a.rollno < b.rollno;
}