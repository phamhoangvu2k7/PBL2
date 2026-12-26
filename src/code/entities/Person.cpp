#include "../../include/entities/Person.h"

Person::Person() : vai_tro("User") {}

Person::Person(const string& id, const string& ho_ten, const string& sdt,
               const string& email, const string& dia_chi, const string& gioi_tinh,
               const string& ngay_sinh, const string& vai_tro)
    : id(id),
      ho_ten(ho_ten),
      sdt(sdt),
      email(email),
      dia_chi(dia_chi),
      gioi_tinh(gioi_tinh),
      ngay_sinh(ngay_sinh),
      vai_tro(vai_tro) {}

Person::~Person() {}

string Person::getId() const { return id; }
string Person::get_ho_ten() const { return ho_ten; }
string Person::get_sdt() const { return sdt; }
string Person::getEmail() const { return email; }
string Person::get_dia_chi() const { return dia_chi; }
string Person::get_gioi_tinh() const { return gioi_tinh; }
string Person::get_ngay_sinh() const { return ngay_sinh; }
string Person::get_vai_tro() const { return vai_tro; }

void Person::setId(const string& id) { this->id = id; }
void Person::set_ho_ten(const string& ho_ten) { this->ho_ten = ho_ten; }
void Person::set_sdt(const string& sdt) { this->sdt = sdt; }
void Person::setEmail(const string& email) { this->email = email; }
void Person::set_dia_chi(const string& dia_chi) { this->dia_chi = dia_chi; }
void Person::set_gioi_tinh(const string& gioi_tinh) { this->gioi_tinh = gioi_tinh; }
void Person::set_ngay_sinh(const string& dob) { this->ngay_sinh = dob; }
void Person::set_vai_tro(const string& vai_tro) { this->vai_tro = vai_tro; }

void Person::display() const {
  cout << "[" << vai_tro << "] ID: " << id << " | Ten: " << ho_ten
       << " | SDT: " << sdt << " | Email: " << email << endl;
}