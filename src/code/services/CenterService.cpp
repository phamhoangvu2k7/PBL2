#include "../../include/services/CenterService.h"
#include "../../include/helper/Validator.h"
#include "../../include/helper/IdGenerator.h"
#include "../../include/helper/StringUtils.h"

CenterService::CenterService(StudentRepository& students, TutorRepository& tutors,
                             ClassRepository& classes, ContractRepository& contracts)
    : studentRepo(students), tutorRepo(tutors), classRepo(classes), contractRepo(contracts) {}

bool CenterService::nap_du_lieu() {
    bool found = false;
    found = studentRepo.load() || found;
    found = tutorRepo.load() || found;
    found = classRepo.load() || found;
    found = contractRepo.load() || found;
    return found;
}

namespace {


bool chiem_lich(const Class* c) {
    const string& st = c->get_trang_thai();
    return st == "AVAILABLE" || st == "PENDING" || st == "ACTIVE";
}

}  

Class* CenterService::tim_trung_lich_gia_su(const string& tutorId, const Schedule& schedule) const {
    Node<Class*>* cur = classRepo.getAll().getHead();
    while (cur != nullptr) {
        Class* c = cur->data;
        if (c->getTutorId() == tutorId && chiem_lich(c) && schedule.trung_lich(c->getSchedule())) {
            return c;
        }
        cur = cur->next;
    }
    return nullptr;
}

Class* CenterService::tim_trung_lich_hoc_vien(const string& studentId, const Schedule& schedule) const {
    Node<Class*>* cur = classRepo.getAll().getHead();
    while (cur != nullptr) {
        Class* c = cur->data;

        if (c->getStudentId() == studentId &&
            (c->get_trang_thai() == "PENDING" || c->get_trang_thai() == "ACTIVE") &&
            schedule.trung_lich(c->getSchedule())) {
            return c;
        }
        cur = cur->next;
    }
    return nullptr;
}



bool CenterService::dam_bao_ho_so_hv(const string& id, const string& fullName,
                                         const string& phone, const string& email,
                                         string* outError) {
    if (id.empty()) {
        StringUtils::gan(outError, "Ma hoc vien rong!");
        return false;
    }
    if (studentRepo.findById(id) != nullptr) return true;

    Student* st = new Student(id, fullName, "", phone, email, "", "Nam", "", "", "", 0.0);
    if (!them_hoc_vien(st)) {
        delete st;
        StringUtils::gan(outError, "Thong tin tai khoan " + id + " khong hop le (ten/SDT/email)!");
        return false;
    }
    return true;
}

bool CenterService::dam_bao_ho_so_gs(const string& id, const string& fullName,
                                       const string& phone, const string& email,
                                       string* outError) {
    if (id.empty()) {
        StringUtils::gan(outError, "Ma gia su rong!");
        return false;
    }
    if (tutorRepo.findById(id) != nullptr) return true;

    Tutor* tu = new Tutor(id, fullName, phone, email, "", "Nam", "", "", "", 0, 0.0, "");
    if (!them_gia_su(tu)) {
        delete tu;
        StringUtils::gan(outError, "Thong tin tai khoan " + id + " khong hop le (ten/SDT/email)!");
        return false;
    }
    return true;
}

bool CenterService::them_hoc_vien(Student* student) {
    if (student == nullptr) return false;


    if (!Validator::khong_rong(student->get_ho_ten())) {
        cout << "[Loi] Ten hoc vien khong duoc de trong!\n";
        return false;
    }
    if (!Validator::sdt_hop_le(student->get_sdt())) {
        cout << "[Loi] " << Validator::loi_sdt(student->get_sdt()) << "\n";
        return false;
    }
    if (!Validator::email_hop_le(student->getEmail())) {
        return false;
    }


    if (student->getId().empty()) {
        student->setId(IdGenerator::generateStudentId());
    } else {

        IdGenerator::dong_bo_ma(student->getId());
    }

    if (studentRepo.findById(student->getId()) != nullptr) {
        return false;
    }
    return studentRepo.add(student);
}

bool CenterService::them_gia_su(Tutor* tutor) {
    if (tutor == nullptr) return false;


    if (!Validator::khong_rong(tutor->get_ho_ten())) {
        cout << "[Loi] Ten gia su khong duoc de trong!\n";
        return false;
    }
    if (!Validator::sdt_hop_le(tutor->get_sdt())) {
        cout << "[Loi] " << Validator::loi_sdt(tutor->get_sdt()) << "\n";
        return false;
    }
    if (!Validator::email_hop_le(tutor->getEmail())) {
        return false;
    }
    if (!Validator::kinh_nghiem_hop_le(tutor->get_so_nam_kn())) {
        cout << "[Loi] So nam kinh nghiem phai >= 0!\n";
        return false;
    }


    if (tutor->getId().empty()) {
        tutor->setId(IdGenerator::generateTutorId());
    } else {
        IdGenerator::dong_bo_ma(tutor->getId());
    }

    if (tutorRepo.findById(tutor->getId()) != nullptr) {
        return false;
    }
    return tutorRepo.add(tutor);
}

namespace {


string kiem_tra_ho_so(const string& fullName, const string& phone, const string& email,
                             const string& gender, const string& dob) {
    if (!Validator::khong_rong(fullName)) return "Ho va ten khong duoc de trong!";
    if (!Validator::ten_hop_le(fullName)) return "Ho va ten chi duoc chua chu cai va khoang trang!";
    if (!Validator::sdt_hop_le(phone)) return Validator::loi_sdt(phone);
    if (!Validator::khong_rong(email)) return "Email khong duoc de trong!";
    if (!Validator::email_hop_le(email)) {
        string why = Validator::loi_email(email);
        return why.empty() ? "Email khong hop le!" : why;
    }
    if (!gender.empty() && !Validator::gioi_tinh_hop_le(gender)) return "Gioi tinh chi nhan 'Nam' hoac 'Nu'!";
    if (!dob.empty() && !Validator::ngay_hop_le(dob)) return Validator::loi_ngay(dob);
    return "";
}

} 

bool CenterService::sua_ho_so_hv(const string& id, const StudentProfile& p, string* outError) {
    Student* st = tim_hoc_vien(id);
    if (st == nullptr) {
        StringUtils::gan(outError, "Khong tim thay Hoc vien " + id + "!");
        return false;
    }
    string err = kiem_tra_ho_so(p.ho_ten, p.sdt, p.email, p.gioi_tinh, p.ngay_sinh);
    if (err.empty() && p.ngan_sach < 0) err = "Hoc phi mong muon khong duoc am!";
    if (!err.empty()) {
        StringUtils::gan(outError, err);
        return false;
    }

    st->set_ho_ten(p.ho_ten);
    st->set_sdt(p.sdt);
    st->setEmail(p.email);
    st->set_dia_chi(p.dia_chi);
    st->set_gioi_tinh(p.gioi_tinh);
    st->set_ngay_sinh(p.ngay_sinh);
    st->set_khoi_lop(p.khoi_lop);
    st->set_mon_hoc(p.mon_hoc);
    st->setSchedule(p.schedule);
    st->set_ngan_sach(p.ngan_sach);
    studentRepo.update(st);
    return true;
}

bool CenterService::sua_ho_so_gs(const string& id, const TutorProfile& p, string* outError) {
    Tutor* tu = tim_gia_su(id);
    if (tu == nullptr) {
        StringUtils::gan(outError, "Khong tim thay Gia su " + id + "!");
        return false;
    }
    string err = kiem_tra_ho_so(p.ho_ten, p.sdt, p.email, p.gioi_tinh, p.ngay_sinh);
    if (err.empty() && !Validator::kinh_nghiem_hop_le(p.so_nam_kn)) err = "So nam kinh nghiem phai >= 0!";
    if (!err.empty()) {
        StringUtils::gan(outError, err);
        return false;
    }

    tu->set_ho_ten(p.ho_ten);
    tu->set_sdt(p.sdt);
    tu->setEmail(p.email);
    tu->set_dia_chi(p.dia_chi);
    tu->set_gioi_tinh(p.gioi_tinh);
    tu->set_ngay_sinh(p.ngay_sinh);
    tu->set_mon_hoc(p.mon_hoc);
    tu->set_trinh_do(p.trinh_do);
    tu->set_thanh_tich(p.thanh_tich);
    tu->setSchedule(p.schedule);
    tu->set_so_nam_kn(p.so_nam_kn);
    tutorRepo.update(tu);
    return true;
}

Student* CenterService::tim_hoc_vien(const string& id) const {
    return studentRepo.findById(id);
}

Tutor* CenterService::tim_gia_su(const string& id) const {
    return tutorRepo.findById(id);
}


bool CenterService::mo_lop(const string& tutorId, const string& subject,
                                   const string& schedule, double tuitionFee,
                                   const string& startDate, const string& endDate,
                                   string* outClassId, string* outError) {
    if (tutorRepo.findById(tutorId) == nullptr) {
        StringUtils::gan(outError, "Khong tim thay Gia su co ma " + tutorId + "!");
        return false;
    }

    Schedule parsed;
    string scheduleErr;
    if (!Schedule::doc_lich(schedule, parsed, &scheduleErr)) {
        StringUtils::gan(outError, scheduleErr);
        return false;
    }
    if (!Validator::hoc_phi_hop_le(tuitionFee)) {
        StringUtils::gan(outError, "Hoc phi phai lon hon 0!");
        return false;
    }
    if (!Validator::khong_rong(subject)) {
        StringUtils::gan(outError, "Ten mon hoc khong duoc de trong!");
        return false;
    }
    if (StringUtils::co_ky_tu(subject, "|\r\n")) {
        StringUtils::gan(outError, "Ten mon hoc khong duoc chua ky tu '|' hoac xuong dong!");
        return false;
    }

    // ngay bat dau / ket thuc co thi phai hop le, bat dau <= ket thuc
    if ((!startDate.empty() && !Validator::ngay_hop_le(startDate)) ||
        (!endDate.empty() && !Validator::ngay_hop_le(endDate))) {
        StringUtils::gan(outError, "Ngay bat dau/ket thuc khong hop le (dung dd/mm/yyyy)!");
        return false;
    }
    if (!startDate.empty() && !endDate.empty() && Validator::so_sanh_ngay(endDate, startDate) < 0) {
        StringUtils::gan(outError, "Ngay ket thuc phai sau ngay bat dau!");
        return false;
    }

    // gia su khong day 2 ca cung luc
    Class* conflict = tim_trung_lich_gia_su(tutorId, parsed);
    if (conflict != nullptr) {
        string msg = "Lich bi trung voi ca " + conflict->getClassId() + " (" +
                     conflict->get_mon_hoc() + ": " + conflict->getSchedule().chuoi_luu() + ") cua ban!";
        StringUtils::gan(outError, msg);
        return false;
    }

    // sinh ma lop, luu lich da phan tich
    string classId = IdGenerator::generateClassId();
    if (outClassId != nullptr) *outClassId = classId;

    Class* newClass = new Class(classId, "", "", tutorId, subject, parsed,
                                startDate, endDate, "AVAILABLE", tuitionFee);
    classRepo.add(newClass);

    return true;
}

// hoc vien dat ca

bool CenterService::dang_ky_lop(const string& studentId, const string& classId,
                                     string* outError) {
    if (studentRepo.findById(studentId) == nullptr) {
        StringUtils::gan(outError, "Khong tim thay Hoc vien " + studentId + "!");
        return false;
    }

    Class* cls = classRepo.findById(classId);
    if (cls == nullptr) {
        StringUtils::gan(outError, "Khong tim thay Lop hoc " + classId + "!");
        return false;
    }

    if (cls->get_trang_thai() != "AVAILABLE") {
        StringUtils::gan(outError, "Ca hoc " + classId + " da duoc nguoi khac chon hoac dang hoat dong!");
        return false;
    }

    // hoc vien khong hoc 2 ca cung luc
    Class* conflict = tim_trung_lich_hoc_vien(studentId, cls->getSchedule());
    if (conflict != nullptr) {
        string msg = "Lich bi trung voi lop " + conflict->getClassId() + " (" +
                     conflict->get_mon_hoc() + ": " + conflict->getSchedule().chuoi_luu() + ") ban da dang ky!";
        StringUtils::gan(outError, msg);
        return false;
    }

    // chuyen PENDING va gan hoc vien
    cls->setStudentId(studentId);
    cls->set_trang_thai("PENDING");

    classRepo.update(cls);
    return true;
}

// gia su duyet / tu choi

bool CenterService::duyet_lop(const string& tutorId, const string& classId) {
    Class* cls = classRepo.findById(classId);
    if (cls == nullptr) {
        return false;
    }

    if (cls->getTutorId() != tutorId) {
        return false;
    }

    if (cls->get_trang_thai() != "PENDING") {
        cout << "[Loi] Lop hoc " << classId << " khong o trang thai cho duyet (PENDING)!\n";
        return false;
    }

    // tao hop dong
    string contractId = IdGenerator::generateContractId();
    Contract* newContract = new Contract(contractId, tutorId, cls->getStudentId(),
                                        cls->get_ngay_bat_dau(), cls->get_ngay_ket_thuc(),
                                        cls->get_mon_hoc(), "Active");
    contractRepo.add(newContract);

    // kich hoat lop
    cls->setContractId(contractId);
    cls->set_trang_thai("ACTIVE");

    // danh dau hoc vien da co gia su
    Student* st = tim_hoc_vien(cls->getStudentId());
    if (st != nullptr) {
        st->set_co_gia_su(true);
        studentRepo.update(st);
    }

    classRepo.update(cls);
    return true;
}

bool CenterService::tu_choi_lop(const string& tutorId, const string& classId) {
    Class* cls = classRepo.findById(classId);
    if (cls == nullptr) {
        return false;
    }

    if (cls->getTutorId() != tutorId) {
        return false;
    }

    if (cls->get_trang_thai() != "PENDING") {
        cout << "[Loi] Lop hoc " << classId << " khong o trang thai cho duyet!\n";
        return false;
    }

    // bo hoc vien, mo lai ca
    cls->setStudentId("");
    cls->set_trang_thai("AVAILABLE");

    classRepo.update(cls);
    return true;
}

bool CenterService::xoa_lop_trong(const string& tutorId, const string& classId, string* outError) {
    Class* cls = classRepo.findById(classId);
    if (cls == nullptr) {
        StringUtils::gan(outError, "Khong tim thay Lop hoc " + classId + "!");
        return false;
    }
    if (cls->getTutorId() != tutorId) {
        StringUtils::gan(outError, "Lop hoc " + classId + " khong thuoc ve Gia su " + tutorId + "!");
        return false;
    }
    // chi xoa lop chua lien quan toi hoc vien nao
    if (cls->get_trang_thai() != "AVAILABLE") {
        StringUtils::gan(outError, "Chi xoa duoc lop trong (AVAILABLE), lop " + classId +
                                      " dang o trang thai " + cls->get_trang_thai() + "!");
        return false;
    }
    classRepo.remove(classId);
    return true;
}

bool CenterService::rut_dang_ky(const string& studentId, const string& classId, string* outError) {
    Class* cls = classRepo.findById(classId);
    if (cls == nullptr) {
        StringUtils::gan(outError, "Khong tim thay Lop hoc " + classId + "!");
        return false;
    }
    if (cls->getStudentId() != studentId) {
        StringUtils::gan(outError, "Ban khong dang ky lop " + classId + "!");
        return false;
    }
    if (cls->get_trang_thai() != "PENDING") {
        StringUtils::gan(outError, "Chi rut duoc lop dang cho duyet (PENDING)!");
        return false;
    }
    // tra lop ve trong cho nguoi khac
    cls->setStudentId("");
    cls->set_trang_thai("AVAILABLE");
    classRepo.update(cls);
    return true;
}

// tra cuu lop & hop dong

Contract* CenterService::tim_hop_dong(const string& contractId) const {
    return contractRepo.findById(contractId);
}

Class* CenterService::tim_lop(const string& classId) const {
    return classRepo.findById(classId);
}

// ket thuc hop dong

Contract* CenterService::tim_hop_dong_cua(const string& personId, const string& contractId,
                                         const string& status, string* outError) const {
    Contract* ct = contractRepo.findById(contractId);
    if (ct == nullptr) {
        StringUtils::gan(outError, "Khong tim thay Hop dong " + contractId + "!");
        return nullptr;
    }
    if (personId.empty() || (ct->getTutorId() != personId && ct->getStudentId() != personId)) {
        StringUtils::gan(outError, "Ban khong phai mot ben cua hop dong " + contractId + "!");
        return nullptr;
    }
    if (ct->get_trang_thai() != status) {
        StringUtils::gan(outError, "Hop dong " + contractId + " dang o trang thai " +
                                      ct->get_trang_thai() + ", can " + status + "!");
        return nullptr;
    }
    return ct;
}

void CenterService::ket_thuc_hop_dong(Contract* ct) {
    ct->set_trang_thai("Ended");
    ct->set_ngay_da_ket_thuc(Validator::hom_nay());
    contractRepo.update(ct);

    // lop cua hop dong: luu lich su, giai phong lich
    Node<Class*>* cur = classRepo.getAll().getHead();
    while (cur != nullptr) {
        Class* c = cur->data;
        if (c->getContractId() == ct->getContractId() && c->get_trang_thai() == "ACTIVE") {
            c->set_trang_thai("ENDED");
            classRepo.update(c);
        }
        cur = cur->next;
    }

    Student* st = tim_hoc_vien(ct->getStudentId());
    if (st != nullptr) {
        st->set_co_gia_su(con_hop_dong_mo(st->getId()));
        studentRepo.update(st);
    }
}

bool CenterService::yeu_cau_ket_thuc(const string& personId, const string& contractId,
                                       const string& reason, string* outError) {
    string why = StringUtils::trim(reason);
    if (!Validator::khong_rong(why)) {
        StringUtils::gan(outError, "Vui long nhap ly do ket thuc hop dong!");
        return false;
    }
    Contract* ct = tim_hop_dong_cua(personId, contractId, "Active", outError);
    if (ct == nullptr) return false;

    ct->set_trang_thai("EndRequested");
    ct->set_nguoi_yeu_cau(personId);
    ct->set_ly_do_ket_thuc(why);
    contractRepo.update(ct);
    return true;
}

bool CenterService::dong_y_ket_thuc(const string& personId, const string& contractId, string* outError) {
    Contract* ct = tim_hop_dong_cua(personId, contractId, "EndRequested", outError);
    if (ct == nullptr) return false;
    // nguoi yeu cau khong tu dong y
    if (ct->get_nguoi_yeu_cau() == personId) {
        StringUtils::gan(outError, "Can ben con lai dong y ket thuc hop dong!");
        return false;
    }
    ket_thuc_hop_dong(ct);
    return true;
}

bool CenterService::huy_yeu_cau_ket_thuc(const string& personId, const string& contractId, string* outError) {
    Contract* ct = tim_hop_dong_cua(personId, contractId, "EndRequested", outError);
    if (ct == nullptr) return false;
    // nguoi yeu cau rut lai, hoac ben con lai tu choi
    ct->set_trang_thai("Active");
    ct->set_nguoi_yeu_cau("");
    ct->set_ly_do_ket_thuc("");
    contractRepo.update(ct);
    return true;
}

bool CenterService::admin_ket_thuc(const string& contractId, const string& reason, string* outError) {
    Contract* ct = contractRepo.findById(contractId);
    if (ct == nullptr) {
        StringUtils::gan(outError, "Khong tim thay Hop dong " + contractId + "!");
        return false;
    }
    if (ct->get_trang_thai() != "Active" && ct->get_trang_thai() != "EndRequested") {
        StringUtils::gan(outError, "Hop dong " + contractId + " da ket thuc!");
        return false;
    }
    string why = StringUtils::trim(reason);
    ct->set_nguoi_yeu_cau("ADMIN");
    ct->set_ly_do_ket_thuc(why.empty() ? "Admin ket thuc" : why);
    ket_thuc_hop_dong(ct);
    return true;
}

bool CenterService::con_hop_dong_mo(const string& personId) const {
    Node<Contract*>* cur = contractRepo.getAll().getHead();
    while (cur != nullptr) {
        Contract* ct = cur->data;
        bool party = ct->getTutorId() == personId || ct->getStudentId() == personId;
        if (party && (ct->get_trang_thai() == "Active" || ct->get_trang_thai() == "EndRequested")) return true;
        cur = cur->next;
    }
    return false;
}

// xoa ho so

namespace {

// dem hop dong da ket thuc cua 1 nguoi
int dem_hop_dong_da_ket_thuc(const DoublyLinkedList<Contract*>& contracts, const string& personId) {
    int n = 0;
    Node<Contract*>* cur = contracts.getHead();
    while (cur != nullptr) {
        Contract* ct = cur->data;
        bool party = ct->getTutorId() == personId || ct->getStudentId() == personId;
        if (party && ct->get_trang_thai() == "Ended") n++;
        cur = cur->next;
    }
    return n;
}

}  // namespace

AnhHuongXoa CenterService::xem_truoc_xoa_hv(const string& id) const {
    AnhHuongXoa impact;
    if (tim_hoc_vien(id) == nullptr) {
        impact.ly_do = "Khong tim thay Hoc vien " + id + "!";
        return impact;
    }
    if (con_hop_dong_mo(id)) {
        impact.ly_do = "Hoc vien " + id + " con hop dong dang hieu luc, can ket thuc hop dong truoc!";
        return impact;
    }
    Node<Class*>* cur = classRepo.getAll().getHead();
    while (cur != nullptr) {
        Class* c = cur->data;
        if (c->getStudentId() == id && c->get_trang_thai() == "PENDING") impact.lop_tra_lai.push_back(c->getClassId());
        cur = cur->next;
    }
    impact.so_hop_dong_giu_lai = dem_hop_dong_da_ket_thuc(contractRepo.getAll(), id);
    impact.cho_phep = true;
    return impact;
}

AnhHuongXoa CenterService::xem_truoc_xoa_gs(const string& id) const {
    AnhHuongXoa impact;
    if (tim_gia_su(id) == nullptr) {
        impact.ly_do = "Khong tim thay Gia su " + id + "!";
        return impact;
    }
    if (con_hop_dong_mo(id)) {
        impact.ly_do = "Gia su " + id + " con hop dong dang hieu luc, can ket thuc hop dong truoc!";
        return impact;
    }
    Node<Class*>* cur = classRepo.getAll().getHead();
    while (cur != nullptr) {
        Class* c = cur->data;
        bool open = c->get_trang_thai() == "AVAILABLE" || c->get_trang_thai() == "PENDING";
        if (c->getTutorId() == id && open) impact.lop_bi_xoa.push_back(c->getClassId());
        cur = cur->next;
    }
    impact.so_hop_dong_giu_lai = dem_hop_dong_da_ket_thuc(contractRepo.getAll(), id);
    impact.cho_phep = true;
    return impact;
}

void CenterService::tra_lop_cua_hv(const string& id) {
    for (const string& classId : xem_truoc_xoa_hv(id).lop_tra_lai) {
        Class* c = classRepo.findById(classId);
        c->setStudentId("");
        c->set_trang_thai("AVAILABLE");
        classRepo.update(c);
    }
}

void CenterService::xoa_lop_mo_cua_gs(const string& id) {
    for (const string& classId : xem_truoc_xoa_gs(id).lop_bi_xoa) classRepo.remove(classId);
}

bool CenterService::xoa_ho_so_hv(const string& id) {
    if (con_hop_dong_mo(id)) return false;
    return studentRepo.remove(id);
}

bool CenterService::xoa_ho_so_gs(const string& id) {
    if (con_hop_dong_mo(id)) return false;
    return tutorRepo.remove(id);
}
