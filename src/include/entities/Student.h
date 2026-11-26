#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"

class Student : public Person {
private:
    string khoi_lop;
    string mon_hoc;
    string schedule;
    double ngan_sach;
    bool co_gia_su;
    string lop_da_dang_ky;

public:
    Student();
    Student(const string& id, const string& ho_ten, const string& khoi_lop,
            const string& sdt, const string& email, const string& dia_chi,
            const string& gioi_tinh, const string& ngay_sinh, const string& mon_hoc,
            const string& schedule, double ngan_sach = 0.0, bool co_gia_su = false,
            const string& lop_da_dang_ky = "");

    string get_khoi_lop() const;
    string get_mon_hoc() const;
    string getSchedule() const;
    double get_ngan_sach() const;
    bool get_co_gia_su() const;
    string get_lop_da_dang_ky() const;

    void set_khoi_lop(const string& khoi_lop);
    void set_mon_hoc(const string& mon_hoc);
    void setSchedule(const string& schedule);
    void set_ngan_sach(double ngan_sach);
    void set_co_gia_su(bool co_gia_su);
    void set_lop_da_dang_ky(const string& classes);

    void display() const override;
};

#endif