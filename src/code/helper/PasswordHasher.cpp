#include "../../include/helper/PasswordHasher.h"
#include <cstdint>

string PasswordHasher::hash(const string& s) {
    uint32_t h = 5381;
    for (unsigned char c : s) {
        h = ((h << 5) + h) + c;
    }
    return to_string(h);
}

bool PasswordHasher::verify(const string& s, const string& s2) {
    return hash(s) == s2;
}
