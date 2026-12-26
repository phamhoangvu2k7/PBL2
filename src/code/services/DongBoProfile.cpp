#include "../../include/services/DongBoProfile.h"

int dong_bo_ho_so(AuthService& auth, CenterService& center, int* outFailed) {
    int created = 0;
    int failed = 0;
    Node<Account*>* cur = auth.ds_tai_khoan().getHead();
    while (cur != nullptr) {
        Account* a = cur->data;
        const string& role = a->get_vai_tro();
        if (role == "Student" || role == "Tutor") {
            const string& id = a->getPersonId();
            bool existed = (role == "Student") ? (center.tim_hoc_vien(id) != nullptr)
                                               : (center.tim_gia_su(id) != nullptr);
            if (!existed) {
                bool ok = (role == "Student")
                    ? center.dam_bao_ho_so_hv(id, a->getDisplayName(), a->get_sdt(), a->getEmail())
                    : center.dam_bao_ho_so_gs(id, a->getDisplayName(), a->get_sdt(), a->getEmail());
                if (ok) created++;
                else failed++;
            }
        }
        cur = cur->next;
    }
    if (outFailed != nullptr) *outFailed = failed;
    return created;
}
