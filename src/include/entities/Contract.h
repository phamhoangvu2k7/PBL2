#ifndef CONTRACT_H
#define CONTRACT_H

#include <iostream>
#include <string>
using namespace std;

class Student;
class Tutor;

class Contract {
protected:
    string contractId;
    string tutorId;
    string studentId;
    string ngay_bat_dau;
    string ngay_ket_thuc;
    string mon_hoc;
    string trang_thai;
    // ket thuc hop dong
    string nguoi_yeu_cau; 
    string ly_do_ket_thuc;
    string ngay_da_ket_thuc;     

    //lien ket
    Student* student;
    Tutor* tutor;

public:
    Contract();
    Contract(const string& contractId, const string& tutorId, const string& studentId,
             const string& ngay_bat_dau, const string& ngay_ket_thuc, const string& mon_hoc,
             const string& trang_thai);
    virtual ~Contract();

    string getContractId() const;
    string getTutorId() const;
    string getStudentId() const;
    string get_ngay_bat_dau() const;
    string get_ngay_ket_thuc() const;
    string get_mon_hoc() const;
    string get_trang_thai() const;
    string get_nguoi_yeu_cau() const;
    string get_ly_do_ket_thuc() const;
    string get_ngay_da_ket_thuc() const;

    Student* getStudent() const;
    Tutor* getTutor() const;

    void setContractId(const string& id);
    void setTutorId(const string& id);
    void setStudentId(const string& id);
    void set_ngay_bat_dau(const string& start);
    void set_ngay_ket_thuc(const string& end);
    void set_mon_hoc(const string& sub);
    void set_trang_thai(const string& st);
    void set_nguoi_yeu_cau(const string& personId);
    void set_ly_do_ket_thuc(const string& reason);
    void set_ngay_da_ket_thuc(const string& date);

    // gan con tro, co doi tuong thi cap nhat luon ID
    void setStudent(Student* s);
    void setTutor(Tutor* t);
    void unlinkStudent();   // nguoi bi xoa: bo con tro, giu ID lich su
    void unlinkTutor();

    virtual void display() const;
};

#endif