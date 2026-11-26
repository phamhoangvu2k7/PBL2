#ifndef TUTOR_H
#define TUTOR_H

#include "Person.h"

class Tutor : public Person {
private:
    string mon_hoc;
    string trinh_do;
    int so_nam_kn;
    double luong_theo_gio;
    string schedule;
    bool con_nhan_lop;
    string lop_da_dang_ky;
    string thanh_tich;  // thanh tich

public:
    Tutor();
    Tutor(const string& id, const string& ho_ten, const string& sdt,
          const string& email, const string& dia_chi, const string& gioi_tinh,
          const string& ngay_sinh, const string& mon_hoc, const string& trinh_do,
          int so_nam_kn, double luong_theo_gio, const string& schedule, bool con_nhan_lop = true,
          const string& lop_da_dang_ky = "", const string& thanh_tich = "");

    string get_mon_hoc() const;
    string get_trinh_do() const;
    int get_so_nam_kn() const;
    double get_luong_theo_gio() const;
    string getSchedule() const;
    bool get_con_nhan_lop() const;
    string get_lop_da_dang_ky() const;
    string get_thanh_tich() const;

    void set_mon_hoc(const string& mon_hoc);
    void set_trinh_do(const string& trinh_do);
    void set_so_nam_kn(int exp);
    void set_luong_theo_gio(double rate);
    void setSchedule(const string& schedule);
    void set_con_nhan_lop(bool available);
    void set_lop_da_dang_ky(const string& classes);
    void set_thanh_tich(const string& thanh_tich);

    void display() const override;
};

#endif
