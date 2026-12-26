#include "../../include/repositories/ClassRepository.h"
#include "../../include/helper/IdGenerator.h"
#include "../../include/helper/StringUtils.h"

const size_t CLASS_ID = 0;
const size_t CONTRACT_ID = 1;
const size_t STUDENT_ID = 2;
const size_t TUTOR_ID = 3;
const size_t MON_HOC = 4;
const size_t SCHEDULE = 5;
const size_t NGAY_BAT_DAU = 6;
const size_t NGAY_KET_THUC = 7;
const size_t TRANG_THAI = 8;
const size_t HOC_PHI = 9;

string ClassRepository::idOf(const Class& c) const { return c.getClassId(); }

vector<string> ClassRepository::toRecord(const Class& c) const {
    return {c.getClassId(), c.getContractId(), c.getStudentId(), c.getTutorId(), c.get_mon_hoc(),
            c.getSchedule().chuoi_luu(), c.get_ngay_bat_dau(), c.get_ngay_ket_thuc(), c.get_trang_thai(),
            to_string(c.get_hoc_phi())};
}

Class* ClassRepository::fromRecord(const vector<string>& r) const {
    if (r.size() < 10 || r[CLASS_ID].empty()) return nullptr;
    Schedule schedule;
    if (!Schedule::doc_lich(r[SCHEDULE], schedule)) return nullptr;
    IdGenerator::dong_bo_ma(r[CLASS_ID]);
    IdGenerator::dong_bo_ma(r[STUDENT_ID]);
    IdGenerator::dong_bo_ma(r[TUTOR_ID]);
    return new Class(r[CLASS_ID], r[CONTRACT_ID], r[STUDENT_ID], r[TUTOR_ID], r[MON_HOC], schedule,
                     r[NGAY_BAT_DAU], r[NGAY_KET_THUC], r[TRANG_THAI], StringUtils::toDouble(r[HOC_PHI]));
}
