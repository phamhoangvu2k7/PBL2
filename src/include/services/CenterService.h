#ifndef CENTER_SERVICE_H
#define CENTER_SERVICE_H

#include <string>
#include <vector>
#include "../entities/Student.h"
#include "../entities/Tutor.h"
#include "../entities/Class.h"
#include "../entities/Contract.h"
#include "../entities/Schedule.h"
#include "../helper/Validator.h"
#include "../helper/IdGenerator.h"
#include "../repositories/StudentRepository.h"
#include "../repositories/TutorRepository.h"
#include "../repositories/ClassRepository.h"
#include "../repositories/ContractRepository.h"

using namespace std;

struct StudentProfile {
    string ho_ten, sdt, email, dia_chi, gioi_tinh, ngay_sinh;
    string khoi_lop, mon_hoc, schedule;
    double ngan_sach = 0.0;
};

struct TutorProfile {
    string ho_ten, sdt, email, dia_chi, gioi_tinh, ngay_sinh;
    string mon_hoc, trinh_do, thanh_tich, schedule;
    int so_nam_kn = 0;
};

struct AnhHuongXoa {
    bool cho_phep = false;
    string ly_do;
    vector<string> lop_bi_xoa;
    vector<string> lop_tra_lai;
    vector<string> tai_khoan_bi_xoa;
    int so_hop_dong_giu_lai = 0;
};

class CenterService {
private:
    StudentRepository& studentRepo;
    TutorRepository& tutorRepo;
    ClassRepository& classRepo;
    ContractRepository& contractRepo;

    Class* tim_trung_lich_gia_su(const string& tutorId, const Schedule& schedule) const;
    Class* tim_trung_lich_hoc_vien(const string& studentId, const Schedule& schedule) const;

    Contract* tim_hop_dong_cua(const string& personId, const string& contractId,
                              const string& status, string* outError) const;

    void ket_thuc_hop_dong(Contract* contract);

public:
    //DI
    CenterService(StudentRepository& students, TutorRepository& tutors,
                  ClassRepository& classes, ContractRepository& contracts);

    bool nap_du_lieu();

    bool them_hoc_vien(Student* student);
    bool them_gia_su(Tutor* tutor);

    bool dam_bao_ho_so_hv(const string& id, const string& fullName,
                              const string& phone, const string& email,
                              string* outError = nullptr);
    bool dam_bao_ho_so_gs(const string& id, const string& fullName,
                            const string& phone, const string& email,
                            string* outError = nullptr);
    // sua ho so 
    bool sua_ho_so_hv(const string& id, const StudentProfile& p, string* outError = nullptr);
    bool sua_ho_so_gs(const string& id, const TutorProfile& p, string* outError = nullptr);

    Student* tim_hoc_vien(const string& id) const;
    Tutor* tim_gia_su(const string& id) const;


    // gia su mo ca 
    bool mo_lop(const string& tutorId, const string& subject,
                        const string& schedule, double tuitionFee,
                        const string& startDate = "", const string& endDate = "",
                        string* outClassId = nullptr, string* outError = nullptr);

    // hoc vien dat ca , tu choi neu trung lich lop PENDING/ACTIVE cua hoc vien
    bool dang_ky_lop(const string& studentId, const string& classId,
                          string* outError = nullptr);

    // gia su xem yeu cau, duyet / tu choi
    bool duyet_lop(const string& tutorId, const string& classId);
    bool tu_choi_lop(const string& tutorId, const string& classId);

    bool xoa_lop_trong(const string& tutorId, const string& classId, string* outError = nullptr);
    bool rut_dang_ky(const string& studentId, const string& classId, string* outError = nullptr);

    // 5. tra cuu lop & hop dong
    Contract* tim_hop_dong(const string& contractId) const;
    Class* tim_lop(const string& classId) const;

    // 6. ket thuc hop dong: Active -> EndRequested -> Ended
    bool yeu_cau_ket_thuc(const string& personId, const string& contractId,
                            const string& reason, string* outError = nullptr);
    bool dong_y_ket_thuc(const string& personId, const string& contractId, string* outError = nullptr);
    bool huy_yeu_cau_ket_thuc(const string& personId, const string& contractId, string* outError = nullptr);
    bool admin_ket_thuc(const string& contractId, const string& reason, string* outError = nullptr);
    bool con_hop_dong_mo(const string& personId) const;

    // 7. xoa ho so (AdminService goi theo thu tu: lop -> tai khoan -> ho so)
    AnhHuongXoa xem_truoc_xoa_hv(const string& id) const;
    AnhHuongXoa xem_truoc_xoa_gs(const string& id) const;
    void tra_lop_cua_hv(const string& id);  
    void xoa_lop_mo_cua_gs(const string& id); 
    bool xoa_ho_so_hv(const string& id);
    bool xoa_ho_so_gs(const string& id);

    // 8. getter cho GUI
    const DoublyLinkedList<Student*>& ds_hoc_vien() const { return studentRepo.getAll(); }
    const DoublyLinkedList<Tutor*>& ds_gia_su() const { return tutorRepo.getAll(); }
    const DoublyLinkedList<Class*>& ds_lop() const { return classRepo.getAll(); }
    const DoublyLinkedList<Contract*>& ds_hop_dong() const { return contractRepo.getAll(); }
};

#endif
