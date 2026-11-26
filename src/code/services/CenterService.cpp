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
    lien_ket_doi_tuong();
    return found;
}

// file chi luu ID -> sau khi nap 4 kho, doi ID thanh con tro toi doi tuong
// khong tim thay (nguoi da bi xoa) -> con tro nullptr, ID van giu
void CenterService::lien_ket_doi_tuong() {
    for (Class* c : classRepo.toVector()) {
        c->setStudent(studentRepo.findById(c->getStudentId()));
        c->setTutor(tutorRepo.findById(c->getTutorId()));
        c->setContract(contractRepo.findById(c->getContractId()));
    }
    for (Contract* ct : contractRepo.toVector()) {
        ct->setStudent(studentRepo.findById(ct->getStudentId()));
        ct->setTutor(tutorRepo.findById(ct->getTutorId()));
    }
}

namespace {

// lop con chiem lich
bool chiem_lich(const Class* c) {
    const string& st = c->get_trang_thai();
    return st == "AVAILABLE" || st == "PENDING" || st == "ACTIVE";
}

}  // namespace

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
        // hoc vien chi bi chiem lich boi lop PENDING / ACTIVE
        if (c->getStudentId() == studentId &&
            (c->get_trang_thai() == "PENDING" || c->get_trang_thai() == "ACTIVE") &&
            schedule.trung_lich(c->getSchedule())) {
            return c;
        }
        cur = cur->next;
    }
    return nullptr;
}

// hoc vien & gia su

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

    // kiem tra du lieu
    if (!Validator::khong_rong(student->get_ho_ten())) {
        cout << "[Loi] Ten hoc vien khong duoc de trong!\n";
        return false;
    }
    if (!Validator::sdt_hop_le(student->get_sdt())) {
        cout << "[Loi] " << Validator::loi_sdt(student->get_sdt()) << "\n";
        return false;
    }
    if (!Validator::email_hop_le(student->getEmail())) {
        cout << "[Loi] " << Validator::loi_email(student->getEmail()) << "\n";
        return false;
    }

    // sinh ID neu chua co
    if (student->getId().empty()) {
        student->setId(IdGenerator::generateStudentId());
    } else {
        // dong bo bo dem de khong trung ID
        IdGenerator::dong_bo_ma(student->getId());
    }

    if (studentRepo.findById(student->getId()) != nullptr) {
        cout << "[Loi] Ma hoc vien " << student->getId() << " da ton tai!\n";
        return false;
    }
    return studentRepo.add(student);
}

bool CenterService::them_gia_su(Tutor* tutor) {
    if (tutor == nullptr) return false;

    // kiem tra du lieu
    if (!Validator::khong_rong(tutor->get_ho_ten())) {
        cout << "[Loi] Ten gia su khong duoc de trong!\n";
        return false;
    }
    if (!Validator::sdt_hop_le(tutor->get_sdt())) {
        cout << "[Loi] " << Validator::loi_sdt(tutor->get_sdt()) << "\n";
        return false;
    }
    if (!Validator::email_hop_le(tutor->getEmail())) {
        cout << "[Loi] " << Validator::loi_email(tutor->getEmail()) << "\n";
        return false;
    }
    if (!Validator::kinh_nghiem_hop_le(tutor->get_so_nam_kn())) {
        cout << "[Loi] So nam kinh nghiem phai >= 0!\n";
        return false;
    }

    // sinh ID neu chua co
    if (tutor->getId().empty()) {
        tutor->setId(IdGenerator::generateTutorId());
    } else {
        IdGenerator::dong_bo_ma(tutor->getId());
    }

    if (tutorRepo.findById(tutor->getId()) != nullptr) {
        cout << "[Loi] Ma gia su " << tutor->getId() << " da ton tai!\n";
        return false;
    }
    return tutorRepo.add(tutor);
}

namespace {

// kiem tra phan chung cua ho so, tra ve "" neu hop le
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

}  // namespace

bool CenterService::sua_ho_so_hv(const string& id, const StudentProfile& p, string* outError) {
    Student* st = tim_hoc_vien(id);
    if (st == nullptr) {
        StringUtils::gan(outError, "Khong tim thay Hoc vien " + id + "!");
        return false;
    }
    string err = kiem_tra_ho_so(p.fullName, p.phone, p.email, p.gender, p.dateOfBirth);
    if (err.empty() && p.budget < 0) err = "Hoc phi mong muon khong duoc am!";
    if (!err.empty()) {
        StringUtils::gan(outError, err);
        return false;
    }

    st->set_ho_ten(p.fullName);
    st->set_sdt(p.phone);
    st->setEmail(p.email);
    st->set_dia_chi(p.address);
    st->set_gioi_tinh(p.gender);
    st->set_ngay_sinh(p.dateOfBirth);
    st->set_khoi_lop(p.grade);
    st->set_mon_hoc(p.subjects);
    st->setSchedule(p.schedule);
    st->set_ngan_sach(p.budget);
    studentRepo.update(st);
    return true;
}

bool CenterService::sua_ho_so_gs(const string& id, const TutorProfile& p, string* outError) {
    Tutor* tu = tim_gia_su(id);
    if (tu == nullptr) {
        StringUtils::gan(outError, "Khong tim thay Gia su " + id + "!");
        return false;
    }
    string err = kiem_tra_ho_so(p.fullName, p.phone, p.email, p.gender, p.dateOfBirth);
    if (err.empty() && !Validator::kinh_nghiem_hop_le(p.expYears)) err = "So nam kinh nghiem phai >= 0!";
    if (!err.empty()) {
        StringUtils::gan(outError, err);
        return false;
    }

    tu->set_ho_ten(p.fullName);
    tu->set_sdt(p.phone);
    tu->setEmail(p.email);
    tu->set_dia_chi(p.address);
    tu->set_gioi_tinh(p.gender);
    tu->set_ngay_sinh(p.dateOfBirth);
    tu->set_mon_hoc(p.subjects);
    tu->set_trinh_do(p.qualification);
    tu->set_thanh_tich(p.achievements);
    tu->setSchedule(p.schedule);
    tu->set_so_nam_kn(p.expYears);
    tutorRepo.update(tu);
    return true;
}

Student* CenterService::tim_hoc_vien(const string& id) const {
    return studentRepo.findById(id);
}

Tutor* CenterService::tim_gia_su(const string& id) const {
    return tutorRepo.findById(id);
}

// gia su mo ca

bool CenterService::mo_lop(const string& tutorId, const string& subject,
                                   const string& schedule, double tuitionFee,
                                   const string& startDate, const string& endDate,
                                   string* outClassId, string* outError) {
    Tutor* tutor = tutorRepo.findById(tutorId);
    if (tutor == nullptr) {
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
    newClass->setTutor(tutor);
    classRepo.add(newClass);

    cout << "[Thanh Cong] Gia su " << tutorId << " da mo thanh cong ca hoc "
         << classId << " (Mon: " << subject << " | Lich: " << schedule << ")\n";
    return true;
}

// hoc vien dat ca

bool CenterService::dang_ky_lop(const string& studentId, const string& classId,
                                     string* outError) {
    Student* student = studentRepo.findById(studentId);
    if (student == nullptr) {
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
    cls->setStudent(student);
    cls->set_trang_thai("PENDING");

    cout << "[Thanh Cong] Hoc vien " << studentId << " da dang ky ca hoc " << classId 
         << ". Ca hoc da tam khoa cho Gia su xac nhan!\n";
    classRepo.update(cls);
    return true;
}

// gia su duyet / tu choi

bool CenterService::duyet_lop(const string& tutorId, const string& classId) {
    Class* cls = classRepo.findById(classId);
    if (cls == nullptr) {
        cout << "[Loi] Khong tim thay Lop hoc " << classId << "!\n";
        return false;
    }

    if (cls->getTutorId() != tutorId) {
        cout << "[Loi] Lop hoc " << classId << " khong thuoc quan ly cua Gia su " << tutorId << "!\n";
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
    newContract->setStudent(cls->getStudent());
    newContract->setTutor(cls->getTutor());
    contractRepo.add(newContract);

    // kich hoat lop
    cls->setContract(newContract);
    cls->set_trang_thai("ACTIVE");

    // danh dau hoc vien da co gia su
    Student* st = cls->getStudent();
    if (st != nullptr) {
        st->set_co_gia_su(true);
        studentRepo.update(st);
    }

    cout << "[Thanh Cong] Gia su da phe duyet lop " << classId 
         << ". Hop dong " << contractId << " da duoc khoi tao thanh cong!\n";
    classRepo.update(cls);
    return true;
}

bool CenterService::tu_choi_lop(const string& tutorId, const string& classId) {
    Class* cls = classRepo.findById(classId);
    if (cls == nullptr) {
        cout << "[Loi] Khong tim thay Lop hoc " << classId << "!\n";
        return false;
    }

    if (cls->getTutorId() != tutorId) {
        cout << "[Loi] Lop hoc " << classId << " khong thuoc ve Gia su " << tutorId << "!\n";
        return false;
    }

    if (cls->get_trang_thai() != "PENDING") {
        cout << "[Loi] Lop hoc " << classId << " khong o trang thai cho duyet!\n";
        return false;
    }

    // bo hoc vien, mo lai ca
    cls->removeStudent();
    cls->set_trang_thai("AVAILABLE");

    cout << "[Thong Bao] Gia su da tu choi yeu cau. Ca hoc " << classId
         << " da duoc mo lai (AVAILABLE) cho hoc vien khac!\n";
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
    cout << "[Thanh Cong] Gia su " << tutorId << " da xoa lop " << classId << "\n";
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
    cls->removeStudent();
    cls->set_trang_thai("AVAILABLE");
    classRepo.update(cls);
    cout << "[Thong Bao] Hoc vien " << studentId << " da rut dang ky lop " << classId << "\n";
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
    for (Class* c : classRepo.toVector()) {
        if (c->getContractId() == ct->getContractId() && c->get_trang_thai() == "ACTIVE") {
            c->set_trang_thai("ENDED");
            classRepo.update(c);
        }
    }

    Student* st = ct->getStudent();
    if (st != nullptr) {
        st->set_co_gia_su(con_hop_dong_mo(st->getId()));
        studentRepo.update(st);
    }
    cout << "[Thong Bao] Hop dong " << ct->getContractId() << " da ket thuc\n";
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
    for (Contract* ct : contractRepo.toVector()) {
        bool party = ct->getTutorId() == personId || ct->getStudentId() == personId;
        if (party && (ct->get_trang_thai() == "Active" || ct->get_trang_thai() == "EndRequested")) return true;
    }
    return false;
}

// xoa ho so

namespace {

// dem hop dong da ket thuc cua 1 nguoi
int dem_hop_dong_da_ket_thuc(const vector<Contract*>& contracts, const string& personId) {
    int n = 0;
    for (Contract* ct : contracts) {
        bool party = ct->getTutorId() == personId || ct->getStudentId() == personId;
        if (party && ct->get_trang_thai() == "Ended") n++;
    }
    return n;
}

}  // namespace

DeleteImpact CenterService::xem_truoc_xoa_hv(const string& id) const {
    DeleteImpact impact;
    if (tim_hoc_vien(id) == nullptr) {
        impact.reason = "Khong tim thay Hoc vien " + id + "!";
        return impact;
    }
    if (con_hop_dong_mo(id)) {
        impact.reason = "Hoc vien " + id + " con hop dong dang hieu luc, can ket thuc hop dong truoc!";
        return impact;
    }
    for (Class* c : classRepo.toVector()) {
        if (c->getStudentId() == id && c->get_trang_thai() == "PENDING") impact.releasedClasses.push_back(c->getClassId());
    }
    impact.keptHistory = dem_hop_dong_da_ket_thuc(contractRepo.toVector(), id);
    impact.allowed = true;
    return impact;
}

DeleteImpact CenterService::xem_truoc_xoa_gs(const string& id) const {
    DeleteImpact impact;
    if (tim_gia_su(id) == nullptr) {
        impact.reason = "Khong tim thay Gia su " + id + "!";
        return impact;
    }
    if (con_hop_dong_mo(id)) {
        impact.reason = "Gia su " + id + " con hop dong dang hieu luc, can ket thuc hop dong truoc!";
        return impact;
    }
    for (Class* c : classRepo.toVector()) {
        bool open = c->get_trang_thai() == "AVAILABLE" || c->get_trang_thai() == "PENDING";
        if (c->getTutorId() == id && open) impact.deletedClasses.push_back(c->getClassId());
    }
    impact.keptHistory = dem_hop_dong_da_ket_thuc(contractRepo.toVector(), id);
    impact.allowed = true;
    return impact;
}

void CenterService::tra_lop_cua_hv(const string& id) {
    for (const string& classId : xem_truoc_xoa_hv(id).releasedClasses) {
        Class* c = classRepo.findById(classId);
        c->removeStudent();
        c->set_trang_thai("AVAILABLE");
        classRepo.update(c);
    }
}

void CenterService::xoa_lop_mo_cua_gs(const string& id) {
    for (const string& classId : xem_truoc_xoa_gs(id).deletedClasses) classRepo.remove(classId);
}

// truoc khi delete phai go moi con tro dang tro toi nguoi nay (tranh con tro treo),
// ID van giu lai de hop dong lich su biet cua ai
bool CenterService::xoa_ho_so_hv(const string& id) {
    if (con_hop_dong_mo(id)) return false;
    Student* st = studentRepo.findById(id);
    if (st == nullptr) return false;
    for (Class* c : classRepo.toVector()) {
        if (c->getStudent() == st) c->unlinkStudent();
    }
    for (Contract* ct : contractRepo.toVector()) {
        if (ct->getStudent() == st) ct->unlinkStudent();
    }
    return studentRepo.remove(id);
}

bool CenterService::xoa_ho_so_gs(const string& id) {
    if (con_hop_dong_mo(id)) return false;
    Tutor* tu = tutorRepo.findById(id);
    if (tu == nullptr) return false;
    for (Class* c : classRepo.toVector()) {
        if (c->getTutor() == tu) c->unlinkTutor();
    }
    for (Contract* ct : contractRepo.toVector()) {
        if (ct->getTutor() == tu) ct->unlinkTutor();
    }
    return tutorRepo.remove(id);
}
