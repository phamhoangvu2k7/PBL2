#include "../../include/repositories/ContractRepository.h"
#include "../../include/helper/IdGenerator.h"

string ContractRepository::idOf(const Contract& c) const { return c.getContractId(); }

vector<string> ContractRepository::toRecord(const Contract& c) const {
    return {c.getContractId(), c.getTutorId(), c.getStudentId(), c.get_ngay_bat_dau(), c.get_ngay_ket_thuc(),
            c.get_mon_hoc(), c.get_trang_thai(), c.get_nguoi_yeu_cau(), c.get_ly_do_ket_thuc(), c.get_ngay_da_ket_thuc()};
}

// file cu 7 cot (chua co thong tin ket thuc) van doc duoc
Contract* ContractRepository::fromRecord(const vector<string>& r) const {
    if (r.size() < 7 || r[0].empty()) return nullptr;
    IdGenerator::dong_bo_ma(r[0]);
    // ma nguoi trong lich su khong duoc cap lai du nguoi do da bi xoa
    IdGenerator::dong_bo_ma(r[1]);
    IdGenerator::dong_bo_ma(r[2]);
    Contract* c = new Contract(r[0], r[1], r[2], r[3], r[4], r[5], r[6]);
    if (r.size() >= 10) {
        c->set_nguoi_yeu_cau(r[7]);
        c->set_ly_do_ket_thuc(r[8]);
        c->set_ngay_da_ket_thuc(r[9]);
    }
    return c;
}
