#include "CivTech/Libs/String/Common/String_Buffer.h"
#include <cwchar>
#include <cstring>

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned, unsigned long, const wchar_t*, int, char*, int, const char*, int*);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(
    unsigned, unsigned long, const char*, int, wchar_t*, int);

namespace String {
namespace {

constexpr unsigned utf8Page = 65001;

template<class C>
size_t Count(const C* text) {
    if (!text) return 0;
    const C* p = text;
    while (*p) ++p;
    return p - text;
}

template<class Wide>
int Convert(char* out, int capacity, const Wide* text, int length) {
    static_assert(sizeof(Wide) == sizeof(wchar_t), "Windows uses UTF-16");
    return WideCharToMultiByte(utf8Page, 0x80, reinterpret_cast<const wchar_t*>(text), length,
                               out, capacity, nullptr, nullptr);
}

template<class Wide>
int Convert(Wide* out, int capacity, const char* text, int length) {
    static_assert(sizeof(Wide) == sizeof(wchar_t), "Windows uses UTF-16");
    return MultiByteToWideChar(utf8Page, 8, text, length, reinterpret_cast<wchar_t*>(out), capacity);
}

int Convert(wchar_t* out, int capacity, const char16_t* text, int length) {
    if (length > capacity) return 0;
    std::memcpy(out, text, length * sizeof(wchar_t));
    return length;
}

} // namespace

template<unsigned Size, Encoding E>
template<Encoding Other>
Platform::ConvertStringResult Buffer<Size, E>::TranslateFrom(
    const typename EncodingTraits<Other>::CharacterType* text, size_t length) {
    m_uiLength = 0;
    m_szBuffer[0] = 0;
    if (!length) return Platform::ConvertString_OK;
    if (!text) return Platform::ConvertString_InvalidArg;
    // Keep a complete prefix when the destination fills. A prefix can end
    // inside a UTF-8 sequence or between two UTF-16 surrogate code units.
    size_t prefix = length < Size * 4 ? length : Size * 4;
    for (; prefix; --prefix) {
        const int count = Convert(m_szBuffer, Size - 1, text, static_cast<int>(prefix));
        if (count) {
            m_uiLength = count;
            m_szBuffer[count] = 0;
            return prefix == length ? Platform::ConvertString_OK : Platform::ConvertString_Partial;
        }
    }
    m_szBuffer[0] = 0;
    return Platform::ConvertString_InvalidChar;
}

template<unsigned Size, Encoding E>
template<Encoding Other>
Platform::ConvertStringResult Buffer<Size, E>::TranslateFrom(
    const typename EncodingTraits<Other>::CharacterType* text) {
    return TranslateFrom<Other>(text, Count(text));
}

template<unsigned Size, Encoding E>
template<Encoding Other, unsigned N>
Platform::ConvertStringResult Buffer<Size, E>::TranslateFrom(const Buffer<N, Other>& other) {
    return TranslateFrom<Other>(other.c_str(), other.GetLength());
}

template Platform::ConvertStringResult Buffer<260, ASCII>::TranslateFrom<WIDE_CHAR>(const wchar_t*);
template Platform::ConvertStringResult Buffer<260, UTF8>::TranslateFrom<UTF16>(const char16_t*);
template Platform::ConvertStringResult Buffer<260, UTF8>::TranslateFrom<WIDE_CHAR>(const wchar_t*);
template Platform::ConvertStringResult Buffer<260, UTF8>::TranslateFrom<WIDE_CHAR, 260>(const Buffer<260, WIDE_CHAR>&);
template Platform::ConvertStringResult Buffer<260, UTF16>::TranslateFrom<UTF8>(const char*);
template Platform::ConvertStringResult Buffer<260, WIDE_CHAR>::TranslateFrom<UTF8>(const char*);
template Platform::ConvertStringResult Buffer<260, WIDE_CHAR>::TranslateFrom<UTF16>(const char16_t*);

} // namespace String
