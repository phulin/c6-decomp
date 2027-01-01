#include "CivTech/Libs/String/Common/String_PlatformFunctions.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#ifdef _MSC_VER
#include "CivTech/Libs/Platform/Windows/Platform_System.h"
#endif

namespace String {

// Linux Civ6 VA 0x53d2900 (ASCII), 0x53d2910 (UTF8)
template<Encoding E>
const typename Base<E>::CharType* const Base<E>::EmptyString = &Terminator;

template const char Base<ASCII>::Terminator;
template const char Base<UTF8>::Terminator;
#ifdef _WIN32
template const char16_t Base<UTF16>::Terminator;
template const wchar_t Base<WIDE_CHAR>::Terminator;
#endif
template const char* const Base<ASCII>::EmptyString;
template const char* const Base<UTF8>::EmptyString;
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
template BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>::BasicT();
template BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>::BasicT(const BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>&);
template BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>::BasicT(BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>&&);
template BasicT<Platform::StaticHeapAllocator<5, 0>, UTF8>::BasicT(const char*);

// Linux XP2 RVA 0x20b42f0
template void AsciiString::Append(const AsciiString&);
// Linux XP2 RVA 0x2cfc430
template void AsciiString::Append(const Buffer<128, ASCII>&);

} // namespace String

namespace String::Details {

const char* GetUniversalEmptyBasicString() {
#ifdef _MSC_VER
    using GetEmptyBasicString = const char* (*)();
    static const char* s_szEmpty =
        reinterpret_cast<GetEmptyBasicString>(Platform::GetProcAddress("EXP_GetEmptyBasicString"))();
    return s_szEmpty;
#else
    static const struct {
        BasicStringHeader header;
        char text[8];
    } empty{};
    return empty.text;
#endif
}

} // namespace String::Details

#include <cstdarg>
#include <cstdio>
#include <cwchar>

namespace Platform {
int strcmp(const char*, const char*);
}

namespace String {
template<>
bool Base<ASCII>::Equals(const char* text) const {
    return text && Platform::strcmp(m_sz, text) == 0;
}

template int Base<WIDE_CHAR>::CompareNoCase(const wchar_t*) const;

template<class A, Encoding E>
const bool BasicT<A, E>::operator!=(const BasicT& other) const {
    return *this != other.c_str();
}

// Linux Civ6 VA 0x3c789d6
static inline int FindIndex(const char* text, const char* pattern) {
    const char* found = Platform::strstr(text, pattern);
    return found ? static_cast<int>(found - text) : -1;
}

// Callers must pass a nonempty pattern so the search advances.
std::size_t FindCount(const char* text, const char* pattern) {
    const std::size_t length = std::strlen(pattern);
    std::size_t count = 0;
    for (const char* found = Platform::strstr(text, pattern); found; found = Platform::strstr(found + length, pattern))
        ++count;
    return count;
}

template<class A, Encoding E>
inline const bool BasicT<A, E>::operator!=(const CharType* text) const {
    return text ? Platform::strcmp(this->m_sz, text) != 0 : true;
}

// Linux Civ6 VA 0x3c78de4
template<class A, Encoding E>
BasicT<A, E>::~BasicT() { Free(this->m_sz); }

// Linux Civ6 VA 0x3c78efe
template<class A, Encoding E>
typename BasicT<A, E>::CharType* BasicT<A, E>::Alloc(const size_t uiBytes) {
    auto* pHeader = static_cast<Details::BasicStringHeader*>(
        A::StaticAlloc(sizeof(Details::BasicStringHeader) + uiBytes, STRING_DATA_ALIGNMENT));
    if (pHeader) pHeader->uiAllocSize = static_cast<uint32>(uiBytes);
    return reinterpret_cast<CharType*>(pHeader + 1);
}

// Linux Civ6 VA 0x3c78b3c
template<class A, Encoding E>
const bool BasicT<A, E>::Assign(const CharType* text) {
    if (text && *text) {
        const size_t length = std::strlen(text);
        const size_t bytes = length + 1;
        if (bytes > GetAllocSize()) {
            Free(this->m_sz);
            CharType* data = Alloc(static_cast<uint32>(bytes));
            if (!data) {
                this->m_sz = GetEmptyString();
                return false;
            }
            this->m_sz = data;
        }
        Platform::memcpy(str(), text, bytes);
        UpdateLength(length);
        return true;
    }
    if (this->c_str() != GetEmptyString()) {
        str()[0] = 0;
        UpdateLength(0);
    }
    return true;
}

// Linux Civ6 VA 0x3c78ecc
template<class A, Encoding E>
void BasicT<A, E>::Swap(BasicT& other) {
    const CharType* sz = this->m_sz;
    this->m_sz = other.m_sz;
    other.m_sz = sz;
}

template<class A, Encoding E>
void BasicT<A, E>::Append(const CharType* text, size_t count) {
    if (count) {
        const size_t length = GetLength();
        size_t capacity = GetAllocSize();
        const size_t total = length + count;
        if (total + 1 > capacity) {
            capacity *= 2;
            if (total + 1 > capacity) capacity = total + 1;
            CharType* data = Alloc(capacity);
            if (!data) return;
            Platform::memcpy(data, this->m_sz, length);
            Free(this->m_sz);
            this->m_sz = data;
        }
        Platform::memcpy(str() + length, text, count);
        str()[total] = 0;
        UpdateLength(total);
    }
}

template<class A, Encoding E>
void BasicT<A, E>::Reserve(size_t size) {
    if (size + 1 > GetAllocSize()) {
        CharType* data = Alloc(size + 1);
        if (data) {
            const size_t length = GetLength();
            Platform::memcpy(data, this->m_sz, length + 1);
            Free(this->m_sz);
            this->m_sz = data;
            UpdateLength(length);
        }
    }
}

template<class A, Encoding E>
void BasicT<A, E>::FormatV(const CharType* format, va_list arguments) {
    va_list copy;
    va_copy(copy, arguments);
    const size_t length = GetFormatedLength(format, copy);
    va_end(copy);
    if (length == 0) {
        if (this->c_str() != GetEmptyString()) {
            str()[0] = 0;
            UpdateLength(0);
        }
    } else {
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
        FormatBufferV(str(), length + 1, format, arguments);
        UpdateLength(length);
    }
}

template<class A, Encoding E>
void BasicT<A, E>::Format(const CharType* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    FormatV(format, arguments);
    va_end(arguments);
}

// Linux Civ6 VA 0x3c796fe
template<class A, Encoding E>
void BasicT<A, E>::Replace(const CharType* from, const CharType* to) {
    if (!from || !*from) return;
    int index = FindIndex(this->m_sz, from);
    if (index == -1) return;
    const size_t fromLength = std::strlen(from);
    const size_t toLength = SafeLength(to);
    if (toLength == 0) {
        CharType* at = str();
        int count = 0;
        do {
            at += index;
            const CharType* rest = at + fromLength;
            std::memmove(at, rest, std::strlen(rest) + 1);
            ++count;
            index = FindIndex(at, from);
        } while (index != -1);
        GetHeader()->uiLength -= static_cast<uint32>(fromLength * count);
    } else if (fromLength == toLength) {
        CharType* at = str();
        do {
            Platform::memcpy(at + index, to, fromLength);
            at += index + fromLength;
            index = FindIndex(at, from);
        } while (index != -1);
    } else if (fromLength > toLength) {
        CharType* at = str();
        int count = 0;
        do {
            at += index;
            Platform::memcpy(at, to, toLength);
            const CharType* rest = at + fromLength;
            at += toLength;
            std::memmove(at, rest, std::strlen(rest) + 1);
            ++count;
            index = FindIndex(at, from);
        } while (index != -1);
        GetHeader()->uiLength -= static_cast<uint32>((fromLength - toLength) * count);
    } else {
        const size_t count = *from ? FindCount(this->m_sz, from) : 0;
        const size_t bytes = GetLength() + 1 + (toLength - fromLength) * count;
        if (bytes > GetAllocSize()) {
            CharType* data = Alloc(bytes);
            if (!data) return;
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
            const size_t length = GetLength();
            Free(this->m_sz);
            this->m_sz = data;
            UpdateLength(length + (toLength - fromLength) * count);
        } else {
            CharType* at = str();
            do {
                at += index;
                const CharType* rest = at + fromLength;
                CharType* next = at + toLength;
                std::memmove(next, rest, std::strlen(rest) + 1);
                Platform::memcpy(at, to, toLength);
                at = next;
                index = FindIndex(at, from);
            } while (index != -1);
            GetHeader()->uiLength += static_cast<uint32>((toLength - fromLength) * count);
        }
    }
}

using Heap = Platform::StaticHeapAllocator<5, 0>;
using ByteString = BasicT<Heap, ASCII>;
using Utf8String = BasicT<Heap, UTF8>;
template ByteString::~BasicT();
template char* ByteString::Alloc(size_t);
template const bool ByteString::Assign(const char*);
template const bool ByteString::Assign(const char*, size_t);
template void ByteString::Swap(ByteString&);
template Utf8String::~BasicT();
template char* Utf8String::Alloc(size_t);
template const bool Utf8String::Assign(const char*);
template const bool Utf8String::Assign(const char*, size_t);
template void Utf8String::Swap(Utf8String&);
template void Utf8String::Append(const char*, size_t);
template void Utf8String::Reserve(size_t);
template void ByteString::Append(const char*);
template void ByteString::Append(const char*, size_t);
template void ByteString::Append(char);
template void ByteString::AppendLiteral<2>(const char (&)[2]);
template const ByteString& ByteString::operator+=(const char*);
template const ByteString& ByteString::operator+=<Heap>(const ByteString&);
template void ByteString::Reserve(size_t);
template void ByteString::Format(const char*, ...);
template void ByteString::Replace(const char*, const char*);
template const bool ByteString::operator!=(const ByteString&) const;
template const bool ByteString::operator!=(const char*) const;
template const bool Utf8String::operator!=(const Utf8String&) const;
template const bool Utf8String::operator!=(const char*) const;
template void Utf8String::Format(const char*, ...);
template const bool Buffer<16, ASCII>::Format(const char*, ...);
template const bool Buffer<128, ASCII>::Format(const char*, ...);
template const bool Buffer<256, ASCII>::Format(const char*, ...);
template const bool Buffer<512, ASCII>::Format(const char*, ...);
template const bool Buffer<260, IOPathEncoding>::Assign(const Buffer<260, IOPathEncoding>&);
template const Buffer<260, IOPathEncoding>& Buffer<260, IOPathEncoding>::operator+=(const Types::IOPath*);

} // namespace String
