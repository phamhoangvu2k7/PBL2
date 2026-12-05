#include "../../include/entities/Account.h"
#include <iostream>
using namespace std;

Account::Account() : accountId(""), username(""), passwordHash(""), personId(""), vai_tro("") {}

Account::Account(const string& accountId, const string& username,
                 const string& passwordHash, const string& personId,
                 const string& vai_tro, const string& ho_ten,
                 const string& sdt, const string& email)
    : accountId(accountId), username(username), passwordHash(passwordHash),
      personId(personId), vai_tro(vai_tro), ho_ten(ho_ten), sdt(sdt), email(email) {}

string Account::getAccountId()   const { return accountId; }
string Account::getUsername()    const { return username; }
string Account::getPasswordHash() const { return passwordHash; }
string Account::getPersonId()    const { return personId; }
string Account::get_vai_tro()        const { return vai_tro; }
string Account::get_ho_ten()    const { return ho_ten; }
string Account::get_sdt()       const { return sdt; }
string Account::getEmail()       const { return email; }

string Account::getDisplayName() const { return ho_ten.empty() ? username : ho_ten; }

void Account::setAccountId(const string& id)    { this->accountId = id; }
void Account::setUsername(const string& uname)  { this->username = uname; }
void Account::setPasswordHash(const string& h)  { this->passwordHash = h; }
void Account::setPersonId(const string& pid)    { this->personId = pid; }
void Account::set_vai_tro(const string& r)          { this->vai_tro = r; }
void Account::set_ho_ten(const string& name)   { this->ho_ten = name; }
void Account::set_sdt(const string& p)         { this->sdt = p; }
void Account::setEmail(const string& e)         { this->email = e; }

void Account::display() const {
    cout << "[Account] Ma: " << accountId
         << " | Username: " << username
         << " | Ten: " << getDisplayName()
         << " | PersonId: " << personId
         << " | Role: " << vai_tro << "\n";
}
