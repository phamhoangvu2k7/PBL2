#include "../../include/repositories/StudentRepository.h"
#include "../../include/helper/IdGenerator.h"
#include "../../include/helper/StringUtils.h"

const size_t ID = 0;
const size_t HO_TEN = 1;
const size_t KHOI_LOP = 2;
const size_t SDT = 3;
const size_t EMAIL = 4;
const size_t DIA_CHI = 5;
const size_t GIOI_TINH = 6;
const size_t NGAY_SINH = 7;
const size_t MON_HOC = 8;
const size_t SCHEDULE = 9;
const size_t NGAN_SACH = 10;
const size_t CO_GIA_SU = 11;
const size_t LOP_DA_DANG_KY = 12;

string StudentRepository::idOf(const Student& s) const { return s.getId(); }

vector<string> StudentRepository::toRecord(const Student& s) const {
    return {s.getId(), s.get_ho_ten(), s.get_khoi_lop(), s.get_sdt(), s.getEmail(), s.get_dia_chi(),
            s.get_gioi_tinh(), s.get_ngay_sinh(), s.get_mon_hoc(), s.getSchedule(),
            to_string(s.get_ngan_sach()), s.get_co_gia_su() ? "1" : "0", s.get_lop_da_dang_ky()};
}

Student* StudentRepository::fromRecord(const vector<string>& r) const {
    if (r.size() < 13 || r[ID].empty()) return nullptr;
    IdGenerator::dong_bo_ma(r[ID]);
    return new Student(r[ID], r[HO_TEN], r[KHOI_LOP], r[SDT], r[EMAIL], r[DIA_CHI], r[GIOI_TINH], r[NGAY_SINH],
                       r[MON_HOC], r[SCHEDULE], StringUtils::toDouble(r[NGAN_SACH]), r[CO_GIA_SU] == "1",
                       r[LOP_DA_DANG_KY]);
}
