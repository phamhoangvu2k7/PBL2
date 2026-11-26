#include "../../include/repositories/TutorRepository.h"
#include "../../include/helper/IdGenerator.h"
#include "../../include/helper/StringUtils.h"

string TutorRepository::idOf(const Tutor& t) const { return t.getId(); }

vector<string> TutorRepository::toRecord(const Tutor& t) const {
    return {t.getId(), t.get_ho_ten(), t.get_sdt(), t.getEmail(), t.get_dia_chi(), t.get_gioi_tinh(),
            t.get_ngay_sinh(), t.get_mon_hoc(), t.get_trinh_do(), to_string(t.get_so_nam_kn()),
            to_string(t.get_luong_theo_gio()), t.getSchedule(), t.get_con_nhan_lop() ? "1" : "0",
            t.get_lop_da_dang_ky(), t.get_thanh_tich()};
}

// file cu khong co cot thanh tich (cot thu 15) van doc duoc
Tutor* TutorRepository::fromRecord(const vector<string>& r) const {
    if (r.size() < 14 || r[0].empty()) return nullptr;
    IdGenerator::dong_bo_ma(r[0]);
    return new Tutor(r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7], r[8],
                     StringUtils::toInt(r[9]), StringUtils::toDouble(r[10]), r[11], r[12] == "1", r[13],
                     r.size() > 14 ? r[14] : "");
}
