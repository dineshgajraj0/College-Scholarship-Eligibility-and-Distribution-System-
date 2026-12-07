
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <memory>
#include <stdexcept>
using namespace std;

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
        return 1000000 - s.income;
    }
};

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
};