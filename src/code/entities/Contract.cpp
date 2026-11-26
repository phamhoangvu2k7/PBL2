#include "../../include/entities/Contract.h"
#include "../../include/entities/Student.h"
#include "../../include/entities/Tutor.h"

Contract::Contract() : trang_thai("Pending"), student(nullptr), tutor(nullptr) {}

Contract::Contract(const string& contractId, const string& tutorId,
                   const string& studentId, const string& ngay_bat_dau,
                   const string& ngay_ket_thuc, const string& mon_hoc,
                   const string& trang_thai)
    : contractId(contractId),
      tutorId(tutorId),
      studentId(studentId),
      ngay_bat_dau(ngay_bat_dau),
      ngay_ket_thuc(ngay_ket_thuc),
      mon_hoc(mon_hoc),
      trang_thai(trang_thai),
      student(nullptr),
      tutor(nullptr) {}

Contract::~Contract() {}

string Contract::getContractId() const { return contractId; }
string Contract::getTutorId() const { return tutorId; }
string Contract::getStudentId() const { return studentId; }
string Contract::get_ngay_bat_dau() const { return ngay_bat_dau; }
string Contract::get_ngay_ket_thuc() const { return ngay_ket_thuc; }
string Contract::get_mon_hoc() const { return mon_hoc; }
string Contract::get_trang_thai() const { return trang_thai; }
string Contract::get_nguoi_yeu_cau() const { return nguoi_yeu_cau; }
string Contract::get_ly_do_ket_thuc() const { return ly_do_ket_thuc; }
string Contract::get_ngay_da_ket_thuc() const { return ngay_da_ket_thuc; }

Student* Contract::getStudent() const { return student; }
Tutor* Contract::getTutor() const { return tutor; }

void Contract::setContractId(const string& id) { this->contractId = id; }
void Contract::setTutorId(const string& id) { this->tutorId = id; }
void Contract::setStudentId(const string& id) { this->studentId = id; }
void Contract::set_ngay_bat_dau(const string& start) { this->ngay_bat_dau = start; }
void Contract::set_ngay_ket_thuc(const string& end) { this->ngay_ket_thuc = end; }
void Contract::set_mon_hoc(const string& sub) { this->mon_hoc = sub; }
void Contract::set_trang_thai(const string& st) { this->trang_thai = st; }
void Contract::set_nguoi_yeu_cau(const string& personId) { this->nguoi_yeu_cau = personId; }
void Contract::set_ly_do_ket_thuc(const string& reason) { this->ly_do_ket_thuc = reason; }
void Contract::set_ngay_da_ket_thuc(const string& date) { this->ngay_da_ket_thuc = date; }

void Contract::setStudent(Student* s) {
  student = s;
  if (s != nullptr) studentId = s->getId();
}

void Contract::setTutor(Tutor* t) {
  tutor = t;
  if (t != nullptr) tutorId = t->getId();
}

void Contract::unlinkStudent() { student = nullptr; }
void Contract::unlinkTutor() { tutor = nullptr; }

void Contract::display() const {
  cout << "[Hop Dong] Ma: " << contractId << " | SV: " << studentId
       << " | GS: " << tutorId << " | Mon: " << mon_hoc
       << " | Trang thai: " << trang_thai << endl;
}
