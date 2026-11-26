#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
using namespace std;

class Person {
 protected:
  string id;
  string ho_ten;
  string sdt;
  string email;
  string dia_chi;
  string gioi_tinh;
  string ngay_sinh;
  string vai_tro;

 public:
  Person();
  Person(const string& id, const string& ho_ten, const string& sdt,
         const string& email, const string& dia_chi, const string& gioi_tinh,
         const string& ngay_sinh, const string& vai_tro = "User");
  virtual ~Person();

  string getId() const;
  string get_ho_ten() const;
  string get_sdt() const;
  string getEmail() const;
  string get_dia_chi() const;
  string get_gioi_tinh() const;
  string get_ngay_sinh() const;
  string get_vai_tro() const;

  void setId(const string& id);
  void set_ho_ten(const string& ho_ten);
  void set_sdt(const string& sdt);
  void setEmail(const string& email);
  void set_dia_chi(const string& dia_chi);
  void set_gioi_tinh(const string& gioi_tinh);
  void set_ngay_sinh(const string& dob);
  void set_vai_tro(const string& vai_tro);

  virtual void display() const;
};

#endif