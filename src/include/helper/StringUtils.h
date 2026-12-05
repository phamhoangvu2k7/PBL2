#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <string>
using namespace std;

class StringUtils {
public:
    StringUtils() = delete;

    static string trim(const string& s);
    static string toUpper(string s);
    static bool co_khoang_trang(const string& s);
    static bool co_ky_tu(const string& s, const string& chars);

    static int toInt(const string& s);
    static double toDouble(const string& s);

    static void gan(string* out, const string& value);
};

#endif
