#include <cwctype>

extern "C" {

// Linux Civ6 VA 0x2d7555c
int _wcsicmp(const wchar_t* left, const wchar_t* right) {
    int a, b;
    while ((a = std::towlower(*left)) == (b = std::towlower(*right))) {
        if (!a) return 0;
        ++left;
        ++right;
    }
    return a - b;
}

}
