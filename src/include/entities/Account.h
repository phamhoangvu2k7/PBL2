#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
using namespace std;

class Account {
private:
    string accountId;
    string username; 
    string passwordHash; 
    string personId;  // ma SV / GS / ADMIN
    string vai_tro;
    string ho_ten; 
    string sdt;  
    string email;

public:
    Account();
    Account(const string& accountId, const string& username,
            const string& passwordHash, const string& personId,
            const string& vai_tro, const string& ho_ten = "",
            const string& sdt = "", const string& email = "");

    string getAccountId() const;
    string getUsername() const;
    string getPasswordHash() const;
    string getPersonId() const;
    string get_vai_tro() const;
    string get_ho_ten() const;
    string get_sdt() const;
    string getEmail() const;

    // ten hien thi, thieu thi dung username
    string getDisplayName() const;

    void setAccountId(const string& id);
    void setUsername(const string& uname);
    void setPasswordHash(const string& hash);
    void setPersonId(const string& pid);
    void set_vai_tro(const string& r);
    void set_ho_ten(const string& name);
    void set_sdt(const string& sdt);
    void setEmail(const string& email);

    void display() const;
};

#endif
