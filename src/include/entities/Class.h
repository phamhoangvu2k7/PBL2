#ifndef CLASS_H
#define CLASS_H

#include <iostream>
#include <string>
#include "Schedule.h"
using namespace std;

class Student;
class Tutor;
class Contract;

class Class {
private:
    string classId;
    string contractId;
    string studentId;
    string tutorId;
    string subject;
    Schedule schedule;
    string startDate;
    string endDate;
    string status;
    double tuitionFee;

    Student* student;
    Tutor* tutor;
    Contract* contract;

public:
    Class();
    Class(const string& classId, const string& contractId, const string& studentId,
          const string& tutorId, const string& subject, const Schedule& schedule,
          const string& startDate, const string& endDate, const string& status,
          double tuitionFee);

    string getClassId() const;
    string getContractId() const;
    string getStudentId() const;
    string getTutorId() const;
    string getSubject() const;
    const Schedule& getSchedule() const;
    string getStartDate() const;
    string getEndDate() const;
    string getStatus() const;
    double getTuitionFee() const;

    Student* getStudent() const;
    Tutor* getTutor() const;
    Contract* getContract() const;

    void setClassId(const string& id);
    void setContractId(const string& id);
    void setStudentId(const string& id);
    void setTutorId(const string& id);
    void setSubject(const string& sub);
    void setSchedule(const Schedule& sch);
    void setStartDate(const string& start);
    void setEndDate(const string& end);
    void setStatus(const string& st);
    void setTuitionFee(double fee);

    // gan con tro, co doi tuong thi cap nhat luon ID
    void setStudent(Student* s);
    void setTutor(Tutor* t);
    void setContract(Contract* c);

    void removeStudent();   // hoc vien roi lop: bo ca con tro lan ID
    void unlinkStudent();   // hoc vien bi xoa: bo con tro, giu ID lich su
    void unlinkTutor();

    void display() const;
};

#endif