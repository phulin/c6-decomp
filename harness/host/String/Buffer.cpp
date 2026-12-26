#include "String/Buffer.hpp"
#include "String/Translator.inl"

#include <cstdarg>
#include <cstring>

namespace Platform {
void* memcpy(void* destination, const void* source, std::size_t bytes);
}

namespace String {

std::size_t GetFormatedLength(const char* format, va_list arguments);
int FormatBufferV(char* buffer, std::size_t size, const char* format, va_list arguments);

template<unsigned Size, Encoding E>
template<Encoding Other>
Platform::ConvertStringResult Buffer<Size, E>::TranslateFrom(const typename EncodingTraits<Other>::CharacterType* text, size_t length) {
    size_t converted;
    const Platform::ConvertStringResult result = Translate<E, Other>(m_szBuffer, Size, text, length, &converted);
    m_uiLength = static_cast<uint32>(converted);
    return result;
}

template<unsigned Size, Encoding E>
template<Encoding Other>
Platform::ConvertStringResult Buffer<Size, E>::TranslateFrom(const typename EncodingTraits<Other>::CharacterType* text) {
    return TranslateFrom<Other>(text, CharacterCount(text));
}

template<unsigned Size, Encoding E>
const bool Buffer<Size, E>::FormatV(const CharType* format, va_list arguments) {
    va_list copy;
    va_copy(copy, arguments);
    const size_t length = GetFormatedLength(format, copy);
    va_end(copy);
    if (length < Size) {
        FormatBufferV(m_szBuffer, Size, format, arguments);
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
const size_t Buffer<Size, E>::GetLength() const { return m_uiLength; }

template<unsigned Size, Encoding E>
const bool Buffer<Size, E>::Assign(const CharType* text, size_t length) {
    bool fits = true;
    if (length >= Size) {
        Platform::memcpy(m_szBuffer, text, Size * sizeof(CharType));
        m_szBuffer[Size - 1] = 0;
        length = Size - 1;
        fits = false;
    } else if (length) {
        Platform::memcpy(m_szBuffer, text, length * sizeof(CharType));
        m_szBuffer[length] = 0;
    } else {
        m_szBuffer[0] = 0;
    }
    m_uiLength = static_cast<uint32>(length);
    return fits;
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

// Linux Civ6 VA 0x3375620
template const bool Buffer<128, ASCII>::FormatV(const char*, va_list);
// Linux Civ6 VA 0x3374cb0
template const bool Buffer<128, ASCII>::Format(const char*, ...);
// Linux Civ6 VA 0x2f7d0c0
template const bool Buffer<256, ASCII>::FormatV(const char*, va_list);
// Linux Civ6 VA 0x2f723f0
template const bool Buffer<256, ASCII>::Format(const char*, ...);
// Linux Civ6 VA 0x2fa9810
template const bool Buffer<512, ASCII>::FormatV(const char*, va_list);
// Linux Civ6 VA 0x2fa0720
template const bool Buffer<512, ASCII>::Format(const char*, ...);
// Linux Civ6 VA 0x2f72770
template Platform::ConvertStringResult Buffer<260, ASCII>::TranslateFrom<WIDE_CHAR>(const wchar_t*);
// Linux Civ6 VA 0x2f7c720
template Platform::ConvertStringResult Buffer<256, ASCII>::TranslateFrom<WIDE_CHAR>(const wchar_t*, size_t);
// Linux Civ6 VA 0x2f72840
template Platform::ConvertStringResult Buffer<260, ASCII>::TranslateFrom<WIDE_CHAR>(const wchar_t*, size_t);
// Linux Civ6 VA 0x2f7ccd0
template const size_t Buffer<260, WIDE_CHAR>::GetLength() const;
// Linux Civ6 VA 0x2f89420
template const bool Buffer<260, WIDE_CHAR>::Assign(const wchar_t*, size_t);
// Linux Civ6 VA 0x3a94140
template const bool Buffer<260, WIDE_CHAR>::Assign(const Buffer<260, WIDE_CHAR>&);
// Linux Civ6 VA 0x2f8b460
template const bool Buffer<260, WIDE_CHAR>::Append(const wchar_t*, size_t);
// Linux Civ6 VA 0x325ea60
template const Buffer<260, WIDE_CHAR>& Buffer<260, WIDE_CHAR>::operator+=(const wchar_t*);
// Linux Civ6 VA 0x2f7f4f0
template Platform::ConvertStringResult Buffer<260, WIDE_CHAR>::TranslateFrom<UTF8>(const char*);
// Linux Civ6 VA 0x2f80af0
template Platform::ConvertStringResult Buffer<260, WIDE_CHAR>::TranslateFrom<UTF8>(const char*, size_t);
// Linux Civ6 VA 0x3292c10
template Platform::ConvertStringResult Buffer<260, WIDE_CHAR>::TranslateFrom<UTF16>(const char16_t*);
// Linux Civ6 VA 0x3255cc0
template Platform::ConvertStringResult Buffer<260, WIDE_CHAR>::TranslateFrom<UTF16>(const char16_t*, size_t);
// Linux Civ6 VA 0x31f90f0
template Platform::ConvertStringResult Buffer<260, UTF8>::TranslateFrom<UTF16>(const char16_t*);
// Linux Civ6 VA 0x31f9160
template Platform::ConvertStringResult Buffer<260, UTF8>::TranslateFrom<UTF16>(const char16_t*, size_t);
// Linux Civ6 VA 0x31d0540
template Platform::ConvertStringResult Buffer<260, UTF8>::TranslateFrom<WIDE_CHAR>(const wchar_t*);
// Linux Civ6 VA 0x2f89740
template Platform::ConvertStringResult Buffer<260, UTF8>::TranslateFrom<WIDE_CHAR>(const wchar_t*, size_t);

} // namespace String
