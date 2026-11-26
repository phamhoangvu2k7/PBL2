#ifndef CLASS_H
#define CLASS_H

#include <iostream>
#include <string>
#include "Schedule.h"
using namespace std;

class Class {
private:
    string classId;
    string contractId;
    string studentId;
    string tutorId;
    string mon_hoc;
    Schedule schedule;  // lich da phan tich, doc / ghi tep bang chuoi_luu / doc_lich
    string ngay_bat_dau;
    string ngay_ket_thuc;
    string trang_thai;
    double hoc_phi;

public:
    Class();
    Class(const string& classId, const string& contractId, const string& studentId,
          const string& tutorId, const string& mon_hoc, const Schedule& schedule,
          const string& ngay_bat_dau, const string& ngay_ket_thuc, const string& trang_thai,
          double hoc_phi);

    string getClassId() const;
    string getContractId() const;
    string getStudentId() const;
    string getTutorId() const;
    string get_mon_hoc() const;
    const Schedule& getSchedule() const;
    string get_ngay_bat_dau() const;
    string get_ngay_ket_thuc() const;
    string get_trang_thai() const;
    double get_hoc_phi() const;

    void setClassId(const string& id);
    void setContractId(const string& id);
    void setStudentId(const string& id);
    void setTutorId(const string& id);
    void set_mon_hoc(const string& sub);
    void setSchedule(const Schedule& sch);
    void set_ngay_bat_dau(const string& start);
    void set_ngay_ket_thuc(const string& end);
    void set_trang_thai(const string& st);
    void set_hoc_phi(double fee);

    void display() const;
};

#endif