#include "../../include/entities/Student.h"

Student::Student() : Person(), ngan_sach(0.0), co_gia_su(false) {
  this->vai_tro = "Student";
}

Student::Student(const string& id, const string& ho_ten, const string& khoi_lop,
                 const string& sdt, const string& email,
                 const string& dia_chi, const string& gioi_tinh,
                 const string& ngay_sinh, const string& mon_hoc,
                 const string& schedule, double ngan_sach, bool co_gia_su,
                 const string& lop_da_dang_ky)
    : Person(id, ho_ten, sdt, email, dia_chi, gioi_tinh, ngay_sinh,
             "Student"),
      khoi_lop(khoi_lop),
      mon_hoc(mon_hoc),
      schedule(schedule),
      ngan_sach(ngan_sach),
      co_gia_su(co_gia_su),
      lop_da_dang_ky(lop_da_dang_ky) {}

string Student::get_khoi_lop() const { return khoi_lop; }
string Student::get_mon_hoc() const { return mon_hoc; }
string Student::getSchedule() const { return schedule; }
double Student::get_ngan_sach() const { return ngan_sach; }
bool Student::get_co_gia_su() const { return co_gia_su; }
string Student::get_lop_da_dang_ky() const { return lop_da_dang_ky; }

void Student::set_khoi_lop(const string& khoi_lop) { this->khoi_lop = khoi_lop; }
void Student::set_mon_hoc(const string& mon_hoc) { this->mon_hoc = mon_hoc; }
void Student::setSchedule(const string& schedule) { this->schedule = schedule; }
void Student::set_ngan_sach(double ngan_sach) { this->ngan_sach = ngan_sach; }
void Student::set_co_gia_su(bool co_gia_su) { this->co_gia_su = co_gia_su; }
void Student::set_lop_da_dang_ky(const string& classes) {
  this->lop_da_dang_ky = classes;
}

void Student::display() const {
  cout << "[Hoc Sinh] ID: " << id << " | Ten: " << ho_ten
       << " | Lop: " << khoi_lop << " | Mon hoc: " << mon_hoc
       << " | Hoc phi mong muon: " << ngan_sach << " VND"
       << " | Trang thai: " << (co_gia_su ? "Da co gia su" : "Chua co gia su")
       << endl;
}
