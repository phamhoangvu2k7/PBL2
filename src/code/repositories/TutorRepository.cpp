#include "../../include/repositories/TutorRepository.h"
#include "../../include/helper/IdGenerator.h"
#include "../../include/helper/StringUtils.h"

const size_t ID = 0;
const size_t HO_TEN = 1;
const size_t SDT = 2;
const size_t EMAIL = 3;
const size_t DIA_CHI = 4;
const size_t GIOI_TINH = 5;
const size_t NGAY_SINH = 6;
const size_t MON_HOC = 7;
const size_t TRINH_DO = 8;
const size_t SO_NAM_KN = 9;
const size_t LUONG_THEO_GIO = 10;
const size_t SCHEDULE = 11;
const size_t CON_NHAN_LOP = 12;
const size_t LOP_DA_DANG_KY = 13;
const size_t THANH_TICH = 14;

string TutorRepository::idOf(const Tutor& t) const { return t.getId(); }

vector<string> TutorRepository::toRecord(const Tutor& t) const {
    return {t.getId(), t.get_ho_ten(), t.get_sdt(), t.getEmail(), t.get_dia_chi(), t.get_gioi_tinh(),
            t.get_ngay_sinh(), t.get_mon_hoc(), t.get_trinh_do(), to_string(t.get_so_nam_kn()),
            to_string(t.get_luong_theo_gio()), t.getSchedule(), t.get_con_nhan_lop() ? "1" : "0",
            t.get_lop_da_dang_ky(), t.get_thanh_tich()};
}

Tutor* TutorRepository::fromRecord(const vector<string>& r) const {
    if (r.size() < 14 || r[ID].empty()) return nullptr;
    IdGenerator::dong_bo_ma(r[ID]);
    return new Tutor(r[ID], r[HO_TEN], r[SDT], r[EMAIL], r[DIA_CHI], r[GIOI_TINH], r[NGAY_SINH], r[MON_HOC],
                     r[TRINH_DO], StringUtils::toInt(r[SO_NAM_KN]), StringUtils::toDouble(r[LUONG_THEO_GIO]),
                     r[SCHEDULE], r[CON_NHAN_LOP] == "1", r[LOP_DA_DANG_KY],
                     r.size() > THANH_TICH ? r[THANH_TICH] : "");
}
