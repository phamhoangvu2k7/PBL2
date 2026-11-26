#include "../../include/entities/Tutor.h"

Tutor::Tutor() : Person(), so_nam_kn(0), luong_theo_gio(0.0), con_nhan_lop(true) {
    this->vai_tro = "Tutor";
}

Tutor::Tutor(const string& id, const string& ho_ten, const string& sdt,
             const string& email, const string& dia_chi, const string& gioi_tinh,
             const string& ngay_sinh, const string& mon_hoc, const string& trinh_do,
             int so_nam_kn, double luong_theo_gio, const string& schedule, bool con_nhan_lop,
             const string& lop_da_dang_ky, const string& thanh_tich)
    : Person(id, ho_ten, sdt, email, dia_chi, gioi_tinh, ngay_sinh, "Tutor"),
      mon_hoc(mon_hoc), trinh_do(trinh_do), so_nam_kn(so_nam_kn),
      luong_theo_gio(luong_theo_gio), schedule(schedule), con_nhan_lop(con_nhan_lop),
      lop_da_dang_ky(lop_da_dang_ky), thanh_tich(thanh_tich) {}

string Tutor::get_mon_hoc() const { return mon_hoc; }
string Tutor::get_trinh_do() const { return trinh_do; }
int Tutor::get_so_nam_kn() const { return so_nam_kn; }
double Tutor::get_luong_theo_gio() const { return luong_theo_gio; }
string Tutor::getSchedule() const { return schedule; }
bool Tutor::get_con_nhan_lop() const { return con_nhan_lop; }
string Tutor::get_lop_da_dang_ky() const { return lop_da_dang_ky; }
string Tutor::get_thanh_tich() const { return thanh_tich; }

void Tutor::set_mon_hoc(const string& mon_hoc) { this->mon_hoc = mon_hoc; }
void Tutor::set_trinh_do(const string& trinh_do) { this->trinh_do = trinh_do; }
void Tutor::set_so_nam_kn(int exp) { this->so_nam_kn = exp; }
void Tutor::set_luong_theo_gio(double rate) { this->luong_theo_gio = rate; }
void Tutor::setSchedule(const string& schedule) { this->schedule = schedule; }
void Tutor::set_con_nhan_lop(bool available) { this->con_nhan_lop = available; }
void Tutor::set_lop_da_dang_ky(const string& classes) { this->lop_da_dang_ky = classes; }
void Tutor::set_thanh_tich(const string& thanh_tich) { this->thanh_tich = thanh_tich; }

void Tutor::display() const {
    cout << "[Gia Su] ID: " << id << " | Ten: " << ho_ten 
         << " | Mon day: " << mon_hoc << " | Kinh nghiem: " << so_nam_kn << " nam"
         << " | Hoc phi: " << luong_theo_gio << " VND/buoi"
         << " | Trang thai: " << (con_nhan_lop ? "San sang nhan lop" : "Da kin lich") 
         << endl;
}

