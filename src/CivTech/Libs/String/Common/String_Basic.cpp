#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"

namespace String {

// Linux Civ6 VA 0x53d2900 (ASCII), 0x53d2910 (UTF8)
template<Encoding E>
const typename Base<E>::CharType* const Base<E>::EmptyString = &Terminator;

template bool Base<ASCII>::IsEmpty() const;
template bool Base<UTF8>::IsEmpty() const;
template int Base<ASCII>::Compare(const char*) const;
template int Base<UTF8>::Compare(const char*) const;

// Provide complete-object symbols to callers that only see declarations.
using AsciiString = BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>;
using Utf8String = BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>;
template BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::BasicT();
template BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::BasicT(const BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>&);
template BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::BasicT(BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>&&);
template BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::BasicT(const char*);
template BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::~BasicT();
template BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>::BasicT();
template BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>::BasicT(const BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>&);
template BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>::BasicT(BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>&&);
template BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>::BasicT(const char*);
template BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>::~BasicT();

// Linux XP2 RVA 0x20b42f0
template void AsciiString::Append(const AsciiString&);
// Linux XP2 RVA 0x2cfc430
template void AsciiString::Append(const Buffer<128, ASCII>&);

} // namespace String

namespace String::Details {

const char* GetUniversalEmptyBasicString() {
    static const struct {
        BasicStringHeader header;
        char text[8];
    } empty{};
    return empty.text;
}

} // namespace String::Details

#include <cstdarg>
#include <cstdio>
#include <cwchar>

namespace Platform {
int strcmp(const char*, const char*);
int vsnprintf(char*, std::size_t, const char*, va_list);
}

namespace String {
template<>
const char* const Base<UTF8>::EmptyString = "";

template<>
bool Base<ASCII>::Equals(const char* text) const {
    return text && Platform::strcmp(m_sz, text) == 0;
}

template<>
int Base<WIDE_CHAR>::CompareNoCase(const wchar_t* text) const {
    return text ? ::_wcsicmp(m_sz, text) : 1;
}

static std::size_t GetFormatedLength(const char* format, va_list arguments) {
    return static_cast<uint32>(::_vscprintf(format, arguments));
}

static std::size_t CharacterCount(const char* text) { return text ? std::strlen(text) : 0; }
static std::size_t CharacterCount(const wchar_t* text) { return text ? std::wcslen(text) : 0; }

template<class A, Encoding E>
const bool BasicT<A, E>::operator!=(const BasicT& other) const {
    return *this != other.c_str();
}

// Linux Civ6 VA 0x3c789d6
static inline int FindIndex(const char* text, const char* pattern) {
    const char* found = std::strstr(text, pattern);
    return found ? static_cast<int>(found - text) : -1;
}

// Other string types share this in Civ6, so it is never expanded in place.
__declspec(noinline) static std::size_t CountMatches(const char* text, const char* pattern) {
    const std::size_t length = std::strlen(pattern);
    std::size_t count = 0;
    for (const char* found = std::strstr(text, pattern); found; found = std::strstr(found + length, pattern))
        ++count;
    return count;
}

template<class A, Encoding E>
inline void BasicT<A, E>::Append(const CharType* text, size_t count) {
    if (count) {
        const size_t capacity = GetAllocSize();
        const size_t length = GetLength();
        const size_t total = length + count;
        if (length + count + 1 > capacity) {
            CharType* data = Alloc(length + count + 1 > capacity * 2 ? length + count + 1 : capacity * 2);
            Platform::memcpy(data, this->m_sz, length);
            // The appended range may come from this string.
            Platform::memcpy(data + length, text, count);
            Free(this->m_sz);
            this->m_sz = data;
        } else {
            std::memmove(str() + length, text, count);
        }
        str()[total] = 0;
        UpdateLength(total);
    }
}

template<class A, Encoding E>
inline void BasicT<A, E>::Append(const CharType* text) {
    if (text) Append(text, CharacterCount(text));
}

// Linux Civ6 VA 0x3c793cc
template<class A, Encoding E>
inline void BasicT<A, E>::Append(CharType character) { Append(&character, 1); }

template<class A, Encoding E>
inline const BasicT<A, E>& BasicT<A, E>::operator+=(const CharType* text) {
    Append(text, CharacterCount(text));
    return *this;
}

template<class A, Encoding E>
template<class OtherAlloc>
inline const BasicT<A, E>& BasicT<A, E>::operator+=(const BasicT<OtherAlloc, E>& other) {
    Append(other.c_str(), other.GetLength());
    return *this;
}

template<class A, Encoding E>
template<size_t Count>
inline void BasicT<A, E>::AppendLiteral(const CharType (&text)[Count]) {
    Append(text, Count - 1);
}

template<class A, Encoding E>
inline const bool BasicT<A, E>::operator!=(const CharType* text) const {
    return text ? Platform::strcmp(this->m_sz, text) != 0 : true;
}

template<class A, Encoding E>
inline void BasicT<A, E>::Reserve(size_t size) {
    if (size + 1 > GetAllocSize()) {
        CharType* data = Alloc(size + 1);
        const uint32 length = static_cast<uint32>(GetLength());
        Platform::memcpy(data, this->m_sz, size_t(length) + 1);
        Free(this->m_sz);
        this->m_sz = data;
        UpdateLength(length);
    }
}

template<class A, Encoding E>
inline void BasicT<A, E>::FormatV(const CharType* format, va_list arguments) {
    va_list copy;
    va_copy(copy, arguments);
    const size_t length = GetFormatedLength(format, copy);
    va_end(copy);
    if (length) {
        const uint32 bytes = static_cast<uint32>(length + 1);
        if (bytes > GetAllocSize()) {
            Free(this->m_sz);
            CharType* data = Alloc(bytes);
            if (!data) {
                this->m_sz = GetEmptyString();
                return;
            }
            this->m_sz = data;
        }
        Platform::vsnprintf(const_cast<CharType*>(static_cast<const CharType*>(this->m_sz)), length + 1, format, arguments);
        UpdateLength(length);
    } else if (this->m_sz != GetEmptyString()) {
        const_cast<CharType*>(static_cast<const CharType*>(this->m_sz))[0] = 0;
        UpdateLength(0);
    }
}

template<class A, Encoding E>
inline void BasicT<A, E>::Format(const CharType* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    FormatV(format, arguments);
    va_end(arguments);
}

// Linux Civ6 VA 0x3c796fe
template<class A, Encoding E>
inline void BasicT<A, E>::Replace(const CharType* from, const CharType* to) {
    if (!from || !*from) return;
    int index = FindIndex(this->m_sz, from);
    if (index == -1) return;
    const size_t fromLength = std::strlen(from);
    const size_t toLength = CharacterCount(to);
    if (toLength == 0) {
        CharType* at = str();
        int change = 0;
        do {
            at += index;
            CharType* rest = at + fromLength;
            std::memmove(at, rest, std::strlen(rest) + 1);
            index = FindIndex(at, from);
            change -= static_cast<int>(fromLength);
        } while (index != -1);
        GetHeader()->uiLength += change;
    } else if (fromLength == toLength) {
        CharType* at = str();
        do {
            Platform::memcpy(at + index, to, fromLength);
            at += index + fromLength;
            index = FindIndex(at, from);
        } while (index != -1);
    } else if (fromLength > toLength) {
        CharType* at = str();
        int change = 0;
        const int shorter = static_cast<int>(fromLength - toLength);
        do {
            at += index;
            Platform::memcpy(at, to, toLength);
            CharType* rest = at + fromLength;
            const size_t restLength = std::strlen(rest);
            at += toLength;
            std::memmove(at, rest, restLength + 1);
            index = FindIndex(at, from);
            change -= shorter;
        } while (index != -1);
        GetHeader()->uiLength += change;
    } else {
        const size_t count = *from ? CountMatches(this->m_sz, from) : 0;
        const size_t capacity = GetAllocSize();
        const size_t length = GetLength();
        const size_t growth = (toLength - fromLength) * count;
        if (length + growth + 1 > capacity) {
            CharType* data = Alloc(length + growth + 1);
            CharType* target = data;
            const CharType* source = this->m_sz;
            do {
                Platform::memcpy(target, source, index);
                target += index;
                source += index + fromLength;
                Platform::memcpy(target, to, toLength);
                target += toLength;
                index = FindIndex(source, from);
            } while (index != -1);
            Platform::memcpy(target, source, std::strlen(source) + 1);
            const size_t total = GetLength() + growth;
            Free(this->m_sz);
            this->m_sz = data;
            UpdateLength(total);
        } else {
            CharType* at = str();
            do {
                at += index;
                CharType* rest = at + fromLength;
                const size_t restLength = std::strlen(rest);
                CharType* next = at + toLength;
                std::memmove(next, rest, restLength + 1);
                Platform::memcpy(at, to, toLength);
                at = next;
                index = FindIndex(at, from);
            } while (index != -1);
            GetHeader()->uiLength += static_cast<uint32>(growth);
        }
    }
}

template<unsigned Size, Encoding E>
const bool Buffer<Size, E>::FormatV(const CharType* format, va_list arguments) {
    va_list copy;
    va_copy(copy, arguments);
    const size_t length = GetFormatedLength(format, copy);
    va_end(copy);
    if (length < Size) {
        Platform::vsnprintf(m_szBuffer, Size, format, arguments);
        m_uiLength = static_cast<uint32>(length);
        return true;
    }
    return false;
}

template<unsigned Size, Encoding E>
const bool Buffer<Size, E>::Format(const CharType* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    const bool result = FormatV(format, arguments);
    va_end(arguments);
    return result;
}

template<unsigned Size, Encoding E>
template<unsigned OtherSize>
const bool Buffer<Size, E>::Assign(const Buffer<OtherSize, E>& text) { return Assign(text.c_str(), text.GetLength()); }

template<unsigned Size, Encoding E>
const bool Buffer<Size, E>::Append(const CharType* text, size_t length) {
    if (!length) return true;
    const size_t total = m_uiLength + length;
    if (total < Size) {
        Platform::memcpy(m_szBuffer + m_uiLength, text, length * sizeof(CharType));
        m_szBuffer[total] = 0;
        m_uiLength = static_cast<uint32>(total);
        return true;
    }
    if (m_uiLength + 1 < Size) {
        Platform::memcpy(m_szBuffer + m_uiLength, text, (Size - m_uiLength) * sizeof(CharType));
        m_szBuffer[Size - 1] = 0;
        m_uiLength = Size - 1;
    }
    return false;
}

template<unsigned Size, Encoding E>
const Buffer<Size, E>& Buffer<Size, E>::operator+=(const CharType* text) {
    Append(text, CharacterCount(text));
    return *this;
}

using Heap = Platform::StaticHeapAllocator<5, 0>;
using ByteString = BasicT<Heap, ASCII>;
using Utf8String = BasicT<Heap, UTF8>;
template void ByteString::Append(const char*);
template void ByteString::Append(const char*, size_t);
template void ByteString::Append(char);
template void ByteString::AppendLiteral<2>(const char (&)[2]);
template const ByteString& ByteString::operator+=(const char*);
template const ByteString& ByteString::operator+=<Heap>(const ByteString&);
template void ByteString::Reserve(size_t);
template void ByteString::Format(const char*, ...);
template void ByteString::Replace(const char*, const char*);
template const bool ByteString::operator!=(const char*) const;
template const bool Utf8String::operator!=(const Utf8String&) const;
template const bool Utf8String::operator!=(const char*) const;
template void Utf8String::Format(const char*, ...);
template const bool Buffer<16, ASCII>::Format(const char*, ...);
template const bool Buffer<128, ASCII>::Format(const char*, ...);
template const bool Buffer<256, ASCII>::Format(const char*, ...);
template const bool Buffer<512, ASCII>::Format(const char*, ...);
template const bool Buffer<260, WIDE_CHAR>::Assign(const Buffer<260, WIDE_CHAR>&);
template const Buffer<260, WIDE_CHAR>& Buffer<260, WIDE_CHAR>::operator+=(const wchar_t*);

} // namespace String

#ifdef _WIN32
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
#endif
