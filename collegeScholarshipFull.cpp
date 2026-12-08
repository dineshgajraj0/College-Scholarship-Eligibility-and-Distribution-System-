
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <memory>
#include <stdexcept>
using namespace std;

// Student Class
class Student
{
public:
    int id;
    string name;
    double marks, attendance, income;
    double sportsScore;

    void input()
    {
        cout << "\nEnter Student ID: ";
        cin >> id;

        cout << "Enter Name: ";
        cin >> name;

        cout << "Enter Marks: ";
        cin >> marks;

        cout << "Enter Attendance: ";
        cin >> attendance;

        cout << "Enter Family Income: ";
        cin >> income;

        cout << "Enter Sports Score: ";
        cin >> sportsScore;

        if (marks < 0 || marks > 100 ||
            attendance < 0 || attendance > 100 ||
            income < 0 || sportsScore < 0 ||
            sportsScore > 100)
            throw invalid_argument("Invalid student record!");
    }
};

// Base Scholarship Class
class Scholarship
{
protected:
    Student s;
    const double maxAmount = 20000;

public:
    Scholarship(Student st) : s(st) {}

    virtual bool eligible() = 0;
    virtual double amount() = 0;
    virtual string type() = 0;

    virtual double ranking()
    {
        return s.marks + s.attendance;
    }

    Student getStudent()
    {
        return s;
    }

    virtual ~Scholarship() {}
};

// Merit Scholarship
class MeritScholarship : public Scholarship
{
public:
    MeritScholarship(Student st) : Scholarship(st) {}

    bool eligible() override
    {
        return s.marks >= 80 && s.attendance >= 75;
    }

    double amount() override
    {
        return s.marks >= 90 ? maxAmount : 10000;
    }

    string type() override
    {
        return "Merit Scholarship";
    }

    double ranking() override
    {
        return s.marks;
    }
};

// Need Based Scholarship
class NeedScholarship : public Scholarship
{
public:
    NeedScholarship(Student st) : Scholarship(st) {}

    bool eligible() override
    {
        return s.income <= 300000 && s.marks >= 50;
    }

    double amount() override
    {
        return 15000;
    }

    string type() override
    {
        return "Need-Based Scholarship";
    }

    double ranking() override
    {
        return 100 - (s.income / 3000);
    }
};

// Sports Scholarship
class SportsScholarship : public Scholarship
{
public:
    SportsScholarship(Student st) : Scholarship(st) {}

    bool eligible() override
    {
        return s.sportsScore >= 70 &&
               s.attendance >= 60;
    }

    double amount() override
    {
        return 12000;
    }

    string type() override
    {
        return "Sports Scholarship";
    }

    double ranking() override
    {
        return s.sportsScore;
    }
};

// Fund Manager Class
class FundManager
{
    double totalFund;
    vector<unique_ptr<Scholarship>> applicants;

public:
    FundManager(double fund) : totalFund(fund) {}

    void addStudent(Student s)
    {
        applicants.push_back(
            make_unique<MeritScholarship>(s));

        applicants.push_back(
            make_unique<NeedScholarship>(s));

        applicants.push_back(
            make_unique<SportsScholarship>(s));
    }

    void allocateScholarships()
    {

        sort(applicants.begin(), applicants.end(),
             [](const auto &a, const auto &b)
             {
                 return a->ranking() > b->ranking();
             });

        ofstream file("allocation_report.txt");

        if (!file)
            throw runtime_error("File cannot be opened!");

        vector<int> awarded;
        int count = 0;

        cout << "\n===== SCHOLARSHIP RESULTS =====\n";

        file << "COLLEGE SCHOLARSHIP ALLOCATION REPORT\n";
        file << "-------------------------------------\n";

        for (auto &a : applicants)
        {

            Student st = a->getStudent();

            if (!a->eligible())
                continue;

            if (find(awarded.begin(), awarded.end(), st.id) != awarded.end())
                continue;

            if (a->amount() <= totalFund)
            {

                totalFund -= a->amount();
                awarded.push_back(st.id);
                count++;

                cout << "\nStudent ID: " << st.id;
                cout << "\nName: " << st.name;
                cout << "\nScholarship: " << a->type();
                cout << "\nAmount: Rs. " << a->amount();
                cout << "\n-------------------------";

                file << "\nStudent ID: " << st.id;
                file << "\nName: " << st.name;
                file << "\nScholarship: " << a->type();
                file << "\nAmount: Rs. " << a->amount();
                file << "\n-------------------------\n";
            }
        }

        file << "\nTotal Students Awarded: " << count;
        file << "\nRemaining Fund: Rs. " << totalFund;

        cout << "\n\nTotal Students Awarded: " << count;
        cout << "\nRemaining Fund: Rs. " << totalFund;

        file.close();

        cout << "\n\nReport saved successfully!";
    }
};

// Main Function
int main()
{
    try
    {
        int n;
        double fund;

        cout << "===== COLLEGE SCHOLARSHIP SYSTEM =====";

        cout << "\nEnter Total Scholarship Fund: ";
        cin >> fund;

        if (cin.fail() || fund <= 0)
            throw invalid_argument("Invalid fund amount!");

        FundManager manager(fund);

        Student students[50];

        cout << "\nEnter Number of Students (Max 50): ";
        cin >> n;

        if (cin.fail() || n < 1 || n > 50)
            throw invalid_argument("Invalid student count!");

        for (int i = 0; i < n; i++)
        {

            cout << "\n===== Student " << i + 1 << " =====";

            try
            {
                students[i].input();
                manager.addStudent(students[i]);
            }
            catch (const exception &e)
            {
                cout << "\nError: " << e.what();
                cout << "\nStudent record skipped!\n";
            }
        }

        manager.allocateScholarships();
    }
    catch (const exception &e)
    {
        cout << "\nSystem Error: " << e.what();
    }

    return 0;
}
