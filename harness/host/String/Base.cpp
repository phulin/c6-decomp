#include "String/Base.inl"

namespace Platform {
int strcmp(const char* left, const char* right);
int _wcsicmp(const wchar_t* left, const wchar_t* right);
} // namespace Platform

namespace String {

template<Encoding E>
int Base<E>::CompareNoCase(const CharType* text) const {
    return text ? Platform::_wcsicmp(m_sz, text) : 1;
}

template<Encoding E>
bool Base<E>::Equals(const CharType* text) const {
    return text && Platform::strcmp(m_sz, text) == 0;
}

// Linux Civ6 VA 0x3c77528
template bool Base<ASCII>::Equals(const char*) const;
// Linux Civ6 VA 0x3c77880
template Base<ASCII>::Base(const char*);
// Linux Civ6 VA 0x3c77884
template Base<ASCII>::~Base();
// Linux Civ6 VA 0x3c774fc
template const char* Base<ASCII>::c_str() const;
// Linux Civ6 VA 0x3c7799e
template int Base<WIDE_CHAR>::CompareNoCase(const wchar_t*) const;

} // namespace String
