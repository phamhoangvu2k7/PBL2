#include "../../include/entities/Class.h"
#include "../../include/entities/Student.h"
#include "../../include/entities/Tutor.h"
#include "../../include/entities/Contract.h"

Class::Class() : trang_thai("Pending"), hoc_phi(0.0), student(nullptr), tutor(nullptr), contract(nullptr) {}

Class::Class(const string& classId, const string& contractId,
             const string& studentId, const string& tutorId,
             const string& mon_hoc, const Schedule& schedule,
             const string& ngay_bat_dau, const string& ngay_ket_thuc,
             const string& trang_thai, double hoc_phi)
    : classId(classId),
      contractId(contractId),
      studentId(studentId),
      tutorId(tutorId),
      mon_hoc(mon_hoc),
      schedule(schedule),
      ngay_bat_dau(ngay_bat_dau),
      ngay_ket_thuc(ngay_ket_thuc),
      trang_thai(trang_thai),
      hoc_phi(hoc_phi),
      student(nullptr),
      tutor(nullptr),
      contract(nullptr) {}

string Class::getClassId() const { return classId; }
string Class::getContractId() const { return contractId; }
string Class::getStudentId() const { return studentId; }
string Class::getTutorId() const { return tutorId; }
string Class::get_mon_hoc() const { return mon_hoc; }
const Schedule& Class::getSchedule() const { return schedule; }
string Class::get_ngay_bat_dau() const { return ngay_bat_dau; }
string Class::get_ngay_ket_thuc() const { return ngay_ket_thuc; }
string Class::get_trang_thai() const { return trang_thai; }
double Class::get_hoc_phi() const { return hoc_phi; }

Student* Class::getStudent() const { return student; }
Tutor* Class::getTutor() const { return tutor; }
Contract* Class::getContract() const { return contract; }

void Class::setClassId(const string& id) { this->classId = id; }
void Class::setContractId(const string& id) { this->contractId = id; }
void Class::setStudentId(const string& id) { this->studentId = id; }
void Class::setTutorId(const string& id) { this->tutorId = id; }
void Class::set_mon_hoc(const string& sub) { this->mon_hoc = sub; }
void Class::setSchedule(const Schedule& sch) { this->schedule = sch; }
void Class::set_ngay_bat_dau(const string& start) { this->ngay_bat_dau = start; }
void Class::set_ngay_ket_thuc(const string& end) { this->ngay_ket_thuc = end; }
void Class::set_trang_thai(const string& st) { this->trang_thai = st; }
void Class::set_hoc_phi(double fee) { this->hoc_phi = fee; }

void Class::setStudent(Student* s) {
  student = s;
  if (s != nullptr) studentId = s->getId();
}

void Class::setTutor(Tutor* t) {
  tutor = t;
  if (t != nullptr) tutorId = t->getId();
}

void Class::setContract(Contract* c) {
  contract = c;
  if (c != nullptr) contractId = c->getContractId();
}

void Class::removeStudent() {
  student = nullptr;
  studentId = "";
}

void Class::unlinkStudent() { student = nullptr; }
void Class::unlinkTutor() { tutor = nullptr; }

void Class::display() const {
  cout << "[Lop Hoc] Ma: " << classId << " | Hoc sinh: " << studentId
       << " | Gia su: " << tutorId << " | Mon: " << mon_hoc
       << " | Lich: " << schedule.chuoi_hien_thi() << " | Hoc phi: " << hoc_phi << " VND"
       << " | Trang thai: " << trang_thai << endl;
}
