#include "../../include/repositories/ContractRepository.h"
#include "../../include/helper/IdGenerator.h"

const size_t CONTRACT_ID = 0;
const size_t TUTOR_ID = 1;
const size_t STUDENT_ID = 2;
const size_t NGAY_BAT_DAU = 3;
const size_t NGAY_KET_THUC = 4;
const size_t MON_HOC = 5;
const size_t TRANG_THAI = 6;
const size_t NGUOI_YEU_CAU = 7;
const size_t LY_DO_KET_THUC = 8;
const size_t NGAY_DA_KET_THUC = 9;

string ContractRepository::idOf(const Contract& c) const { return c.getContractId(); }

vector<string> ContractRepository::toRecord(const Contract& c) const {
    return {c.getContractId(), c.getTutorId(), c.getStudentId(), c.get_ngay_bat_dau(), c.get_ngay_ket_thuc(),
            c.get_mon_hoc(), c.get_trang_thai(), c.get_nguoi_yeu_cau(), c.get_ly_do_ket_thuc(), c.get_ngay_da_ket_thuc()};
}

Contract* ContractRepository::fromRecord(const vector<string>& r) const {
    if (r.size() < 7 || r[CONTRACT_ID].empty()) return nullptr;
    IdGenerator::dong_bo_ma(r[CONTRACT_ID]);
    IdGenerator::dong_bo_ma(r[TUTOR_ID]);
    IdGenerator::dong_bo_ma(r[STUDENT_ID]);
    Contract* c = new Contract(r[CONTRACT_ID], r[TUTOR_ID], r[STUDENT_ID], r[NGAY_BAT_DAU], r[NGAY_KET_THUC],
                               r[MON_HOC], r[TRANG_THAI]);
    if (r.size() >= 10) {
        c->set_nguoi_yeu_cau(r[NGUOI_YEU_CAU]);
        c->set_ly_do_ket_thuc(r[LY_DO_KET_THUC]);
        c->set_ngay_da_ket_thuc(r[NGAY_DA_KET_THUC]);
    }
    return c;
}
