#include "../../include/repositories/StudentRepository.h"
#include "../../include/helper/IdGenerator.h"
#include "../../include/helper/StringUtils.h"

string StudentRepository::idOf(const Student& s) const { return s.getId(); }

vector<string> StudentRepository::toRecord(const Student& s) const {
    return {s.getId(), s.get_ho_ten(), s.get_khoi_lop(), s.get_sdt(), s.getEmail(), s.get_dia_chi(),
            s.get_gioi_tinh(), s.get_ngay_sinh(), s.get_mon_hoc(), s.getSchedule(),
            to_string(s.get_ngan_sach()), s.get_co_gia_su() ? "1" : "0", s.get_lop_da_dang_ky()};
}

Student* StudentRepository::fromRecord(const vector<string>& r) const {
    if (r.size() < 13 || r[0].empty()) return nullptr;
    IdGenerator::dong_bo_ma(r[0]);
    return new Student(r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7], r[8], r[9],
                       StringUtils::toDouble(r[10]), r[11] == "1", r[12]);
}
