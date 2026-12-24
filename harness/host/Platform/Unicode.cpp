#include "Platform/Unicode.hpp"

#include <cstdint>

namespace Platform {

namespace UTF {

extern std::uint32_t offsetsFromFUTF8[6];
extern signed char bytesFromFUTF8[256];

// Characters outside the basic plane still become two surrogates, even in 32-bit text.
// Linux Civ6 VA 0x3c446d9
template<class To>
ConvertStringResult ConvertFromUTF8(const unsigned char** sourceStart, const unsigned char* sourceEnd, To** targetStart, const To* targetEnd) {
    ConvertStringResult result = ConvertString_OK;
    const unsigned char* source = *sourceStart;
    To* target = *targetStart;
    while (source < sourceEnd) {
        std::uint32_t character = 0;
        const std::uint16_t extra = bytesFromFUTF8[*source];
        if (source + extra > sourceEnd) {
            result = ConvertString_InvalidChar;
            break;
        }
        switch (extra) {
        case 5: character += *source++; character <<= 6;
        case 4: character += *source++; character <<= 6;
        case 3: character += *source++; character <<= 6;
        case 2: character += *source++; character <<= 6;
        case 1: character += *source++; character <<= 6;
        case 0: character += *source++;
        }
        if (target >= targetEnd) {
            result = ConvertString_Partial;
            break;
        }
        character -= offsetsFromFUTF8[extra];
        if (character <= 0xffff) {
            *target++ = static_cast<std::uint16_t>(character);
        } else if (character > 0x10ffff) {
            *target++ = 0xfffd;
        } else {
            if (target + 1 >= targetEnd) {
                result = ConvertString_Partial;
                break;
            }
            character -= 0x10000;
            *target++ = static_cast<std::uint16_t>((character >> 10) + 0xd800);
            *target++ = static_cast<std::uint16_t>((character & 0x3ff) + 0xdc00);
        }
    }
    *sourceStart = source;
    *targetStart = target;
    return result;
}

extern template ConvertStringResult ConvertFromUTF8(const unsigned char**, const unsigned char*, char32_t**, const char32_t*);

} // namespace UTF

template<class To, class From>
ConvertStringResult ConvertString_VS2010(To* target, std::size_t size, const From* source, std::size_t length, std::size_t* converted);

// Linux Civ6 VA 0x3c435bc
template<>
ConvertStringResult ConvertString_VS2010(char32_t* target, std::size_t size, const char* source, std::size_t length, std::size_t* converted) {
    const unsigned char* at = reinterpret_cast<const unsigned char*>(source);
    if (target) {
        char32_t* next = target;
        const ConvertStringResult result = UTF::ConvertFromUTF8(&at, at + length, &next, target + size - 1);
        *next = 0;
        *converted = next - target;
        return result;
    }
    ConvertStringResult result = ConvertString_CalcLength;
    const unsigned char* next = at;
    const unsigned char* end = next + length;
    std::uint32_t count = 0;
    while (next < end) {
        const std::uint32_t extra = UTF::bytesFromFUTF8[*next];
        if (next + extra > end) {
            result = ConvertString_InvalidChar;
            break;
        }
        next += extra + 1;
        ++count;
    }
    *converted = count;
    return result;
}

// Linux Civ6 VA 0x3c436ea
template<>
ConvertStringResult ConvertString_VS2010(wchar_t* target, std::size_t size, const char* source, std::size_t length, std::size_t* converted) {
    return ConvertString_VS2010(reinterpret_cast<char32_t*>(target), size, source, length, converted);
}

// Linux Civ6 VA 0x3c436ef
template<>
ConvertStringResult ConvertString_VS2010(wchar_t* target, std::size_t size, const char16_t* source, std::size_t length, std::size_t* converted) {
    if (!target) {
        *converted = length;
        return ConvertString_CalcLength;
    }
    std::size_t count = 0;
    for (; count < size - 1 && count < length; ++count) target[count] = source[count];
    target[count] = 0;
    *converted = count;
    return count == length ? ConvertString_OK : ConvertString_Partial;
}

template<class To, class From>
ConvertStringResult ConvertString(To* target, std::size_t size, const From* source, std::size_t length, std::size_t* converted) {
    if (!source || !converted) {
        if (converted) *converted = 0;
        if (target && size) *target = 0;
        return ConvertString_InvalidArg;
    }
    if (target && !size) {
        *converted = 0;
        return ConvertString_Partial;
    }
    return ConvertString_VS2010(target, size, source, length, converted);
}

// Linux Civ6 VA 0x3c43f93
template ConvertStringResult ConvertString(wchar_t*, std::size_t, const char*, std::size_t, std::size_t*);
// Linux Civ6 VA 0x3c43fdd
template ConvertStringResult ConvertString(wchar_t*, std::size_t, const char16_t*, std::size_t, std::size_t*);

namespace UTF {

template ConvertStringResult ConvertFromUTF8(const unsigned char**, const unsigned char*, char32_t**, const char32_t*);

std::uint32_t offsetsFromFUTF8[6] = {0x00000000, 0x00003080, 0x000e2080, 0x03c82080, 0xfa082080, 0x82082080};

signed char bytesFromFUTF8[256] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5,
};

} // namespace UTF

} // namespace Platform
