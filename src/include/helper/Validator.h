#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <string>
using namespace std;

class Validator {
public:
    static bool sdt_hop_le(const string& phone); 
    static bool email_hop_le(const string& email);  
    static bool ngay_hop_le(const string& date);  
    static bool ten_hop_le(const string& name);  
    static bool gioi_tinh_hop_le(const string& gender);

    static bool hoc_phi_hop_le(double fee);                  
    static bool kinh_nghiem_hop_le(int years);            
    static bool khong_rong(const string& str); 

    static int so_sanh_ngay(const string& a, const string& b);
    static string hom_nay();

    // thong bao loi
    static string loi_sdt(const string& phone);
    static string loi_email(const string& email);
    static string loi_ngay(const string& date);

private:
    static bool tach_ngay(const string& date, int& day, int& month, int& year);
    static bool nam_nhuan(int year);
    static int so_ngay_trong_thang(int month, int year);
};

#endif
