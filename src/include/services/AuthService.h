#ifndef AUTH_SERVICE_H
#define AUTH_SERVICE_H

#include <string>
#include <vector>
#include "../entities/Account.h"
#include "../repositories/AccountRepository.h"
using namespace std;

class AuthService {
private:
    AccountRepository& accountRepo; 
    Account* currentUser;     

public:
    explicit AuthService(AccountRepository& accounts);

    bool registerAccount(const string& username, const string& password,
                         const string& role, const string& fullName = "",
                         const string& phone = "", const string& email = "",
                         string* outError = nullptr, string* outPersonId = nullptr);

    bool login(const string& username, const string& password);

    void logout();

    bool da_dang_nhap() const;
    Account* tai_khoan_hien_tai() const;
    string vai_tro_hien_tai() const;
    string ma_nguoi_hien_tai() const;
    string ten_hien_tai() const;

    bool la_admin() const;

    bool username_ton_tai(const string& username) const;

    vector<string> tai_khoan_cua(const string& personId) const; 

    bool co_the_xoa_tai_khoan(const string& personId, string* outError = nullptr) const;
    bool xoa_tai_khoan_cua(const string& personId, string* outError = nullptr);

    bool luu_file() const { return accountRepo.save(); }

    const DoublyLinkedList<Account*>& ds_tai_khoan() const { return accountRepo.getAll(); }
};

#endif
