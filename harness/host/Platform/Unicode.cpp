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

extern unsigned char firstByteMark[7];

// Reads one character, joining a surrogate pair.
template<class From>
static inline int NextCharacter(const From*& source, const From* end) {
    int character = *source++;
    if (source < end && static_cast<From>(character & 0xfffffc00) == 0xd800) {
        const int low = *source;
        if ((low & 0xfffffc00) == 0xdc00) {
            character = (character << 10) + low - 0x35fdc00;
            ++source;
        }
    }
    return character;
}

// Linux Civ6 VA 0x3c4448a
template<class From>
unsigned GetConvertToUTF8Size(const From* source, unsigned length) {
    unsigned size = 0;
    if (source && length) {
        const From* end = source + length;
        do {
            const int character = NextCharacter(source, end);
            const std::uint32_t code = character;
            size += code < 0x80 ? 1 : code < 0x800 ? 2 : code < 0x10000 ? 3 : code < 0x200000 ? 4 : code < 0x4000000 ? 5 : character >= 0 ? 6 : 2;
        } while (source < end);
    }
    return size;
}

// Linux Civ6 VA 0x3c44542
template<class From>
ConvertStringResult ConvertToUTF8(const From** sourceStart, const From* sourceEnd, unsigned char** targetStart, const unsigned char* targetEnd) {
    ConvertStringResult result = ConvertString_OK;
    const From* source = *sourceStart;
    unsigned char* target = *targetStart;
    while (source < sourceEnd) {
        const From* next = source;
        std::uint32_t character = NextCharacter(next, sourceEnd);
        source = next;
        std::uint16_t bytes;
        if (character < 0x80) bytes = 1;
        else if (character < 0x800) bytes = 2;
        else if (character < 0x10000) bytes = 3;
        else if (character < 0x200000) bytes = 4;
        else if (character < 0x4000000) bytes = 5;
        else if (character <= 0x7fffffff) bytes = 6;
        else {
            bytes = 2;
            character = 0xfffd;
        }
        target += bytes;
        if (target > targetEnd) {
            target -= bytes;
            result = ConvertString_Partial;
            break;
        }
        switch (bytes) {
        case 6: *--target = (character | 0x80) & 0xbf; character >>= 6;
        case 5: *--target = (character | 0x80) & 0xbf; character >>= 6;
        case 4: *--target = (character | 0x80) & 0xbf; character >>= 6;
        case 3: *--target = (character | 0x80) & 0xbf; character >>= 6;
        case 2: *--target = (character | 0x80) & 0xbf; character >>= 6;
        case 1: *--target = character | firstByteMark[bytes];
        }
        target += bytes;
    }
    *sourceStart = source;
    *targetStart = target;
    return result;
}

extern template unsigned GetConvertToUTF8Size(const char32_t*, unsigned);
extern template ConvertStringResult ConvertToUTF8(const char32_t**, const char32_t*, unsigned char**, const unsigned char*);
extern template unsigned GetConvertToUTF8Size(const char16_t*, unsigned);
extern template ConvertStringResult ConvertToUTF8(const char16_t**, const char16_t*, unsigned char**, const unsigned char*);

} // namespace UTF

template<class To, class From>
ConvertStringResult ConvertString_VS2010(To* target, std::size_t size, const From* source, std::size_t length, std::size_t* converted);

// Linux Civ6 VA 0x3c43421
template<>
ConvertStringResult ConvertString_VS2010(char* target, std::size_t size, const char32_t* source, std::size_t length, std::size_t* converted) {
    if (target) {
        unsigned char* next = reinterpret_cast<unsigned char*>(target);
        const ConvertStringResult result = UTF::ConvertToUTF8(&source, source + length, &next, reinterpret_cast<unsigned char*>(target) + size - 1);
        *next = 0;
        *converted = next - reinterpret_cast<unsigned char*>(target);
        return result;
    }
    *converted = UTF::GetConvertToUTF8Size(source, length);
    return ConvertString_CalcLength;
}

// Linux Civ6 VA 0x3c433b8
template<>
ConvertStringResult ConvertString_VS2010(char* target, std::size_t size, const char16_t* source, std::size_t length, std::size_t* converted) {
    if (target) {
        unsigned char* next = reinterpret_cast<unsigned char*>(target);
        const ConvertStringResult result = UTF::ConvertToUTF8(&source, source + length, &next, reinterpret_cast<unsigned char*>(target) + size - 1);
        *next = 0;
        *converted = next - reinterpret_cast<unsigned char*>(target);
        return result;
    }
    *converted = UTF::GetConvertToUTF8Size(source, length);
    return ConvertString_CalcLength;
}

// Linux Civ6 VA 0x3c4348a
template<>
ConvertStringResult ConvertString_VS2010(char* target, std::size_t size, const wchar_t* source, std::size_t length, std::size_t* converted) {
    return ConvertString_VS2010(target, size, reinterpret_cast<const char32_t*>(source), length, converted);
}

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

// Linux Civ6 VA 0x3c43bfa
template ConvertStringResult ConvertString(char*, std::size_t, const char16_t*, std::size_t, std::size_t*);
// Linux Civ6 VA 0x3c43c88
template ConvertStringResult ConvertString(char*, std::size_t, const wchar_t*, std::size_t, std::size_t*);
// Linux Civ6 VA 0x3c43f93
template ConvertStringResult ConvertString(wchar_t*, std::size_t, const char*, std::size_t, std::size_t*);
// Linux Civ6 VA 0x3c43fdd
template ConvertStringResult ConvertString(wchar_t*, std::size_t, const char16_t*, std::size_t, std::size_t*);

namespace UTF {

template ConvertStringResult ConvertFromUTF8(const unsigned char**, const unsigned char*, char32_t**, const char32_t*);
template unsigned GetConvertToUTF8Size(const char32_t*, unsigned);
template ConvertStringResult ConvertToUTF8(const char32_t**, const char32_t*, unsigned char**, const unsigned char*);

unsigned char firstByteMark[7] = {0x00, 0x00, 0xc0, 0xe0, 0xf0, 0xf8, 0xfc};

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
// Linux Civ6 VA 0x3c440fe
template unsigned GetConvertToUTF8Size(const char16_t*, unsigned);
// Linux Civ6 VA 0x3c441bb
template ConvertStringResult ConvertToUTF8(const char16_t**, const char16_t*, unsigned char**, const unsigned char*);

} // namespace UTF

} // namespace Platform
