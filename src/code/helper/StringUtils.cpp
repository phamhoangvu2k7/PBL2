#include "../../include/helper/StringUtils.h"
#include <cctype>

// xoa khoang trang hai dau
string StringUtils::trim(const string& s) {
    size_t b = 0, e = s.size();
    while (b < e && isspace((unsigned char)s[b])) b++;
    while (e > b && isspace((unsigned char)s[e - 1])) e--;
    return s.substr(b, e - b);
}

string StringUtils::toUpper(string s) {
    for (char& c : s) c = (char)toupper((unsigned char)c);
    return s;
}

bool StringUtils::co_khoang_trang(const string& s) {
    for (char c : s) {
        if (isspace((unsigned char)c)) return true;
    }
    return false;
}

bool StringUtils::co_ky_tu(const string& s, const string& chars) {
    return s.find_first_of(chars) != string::npos;
}

int StringUtils::toInt(const string& s) {
    try { return stoi(s); } catch (...) { return 0; }
}

double StringUtils::toDouble(const string& s) {
    try { return stod(s); } catch (...) { return 0.0; }
}

void StringUtils::gan(string* out, const string& value) {
    if (out != nullptr) *out = value;
}
