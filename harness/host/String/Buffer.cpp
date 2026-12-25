#include "Platform/Unicode.hpp"
#include "String/Buffer.hpp"

#include <cstdarg>
#include <cstring>
#include <cwchar>

namespace Platform::Details {

template<class Character>
std::size_t impl_strlen(const Character* text);
extern template std::size_t impl_strlen(const char16_t*);

} // namespace Platform::Details

namespace String {

std::size_t GetFormatedLength(const char* format, va_list arguments);
int FormatBufferV(char* buffer, std::size_t size, const char* format, va_list arguments);

namespace Translator::Details {

template<bool Same>
struct TranslatorHelper {
    template<Encoding To, Encoding From>
    static Platform::ConvertStringResult Translate(typename EncodingTraits<To>::CharacterType* target, std::size_t size,
                                                   const typename EncodingTraits<From>::CharacterType* source, std::size_t length,
                                                   std::size_t* converted);
};

template<bool Same>
template<Encoding To, Encoding From>
Platform::ConvertStringResult TranslatorHelper<Same>::Translate(typename EncodingTraits<To>::CharacterType* target, std::size_t size,
                                                                const typename EncodingTraits<From>::CharacterType* source,
                                                                std::size_t length, std::size_t* converted) {
    std::size_t count;
    const Platform::ConvertStringResult result = Platform::ConvertString(target, size, source, length, &count);
    if (converted) *converted = static_cast<uint32>(count);
    return result;
}

} // namespace Translator::Details

static std::size_t CharacterCount(const char* text) { return text ? std::strlen(text) : 0; }
static std::size_t CharacterCount(const wchar_t* text) { return text ? std::wcslen(text) : 0; }
static std::size_t CharacterCount(const char16_t* text) { return text ? Platform::Details::impl_strlen(text) : 0; }

template<Encoding To, Encoding From, std::size_t Size>
static Platform::ConvertStringResult Translate(typename EncodingTraits<To>::CharacterType (&target)[Size],
                                               const typename EncodingTraits<From>::CharacterType* source, std::size_t length,
                                               std::size_t* converted) {
    return Translator::Details::TranslatorHelper<false>::template Translate<To, From>(target, Size, source, length, converted);
}

template<unsigned Size, Encoding E>
template<Encoding Other>
Platform::ConvertStringResult Buffer<Size, E>::TranslateFrom(const typename EncodingTraits<Other>::CharacterType* text, size_t length) {
    size_t converted;
    const Platform::ConvertStringResult result = Translate<E, Other>(m_szBuffer, text, length, &converted);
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

// Linux Civ6 VA 0x3375620
template const bool Buffer<128, ASCII>::FormatV(const char*, va_list);
// Linux Civ6 VA 0x3374cb0
template const bool Buffer<128, ASCII>::Format(const char*, ...);
// Linux Civ6 VA 0x2f7d0c0
template const bool Buffer<256, ASCII>::FormatV(const char*, va_list);
// Linux Civ6 VA 0x2f723f0
template const bool Buffer<256, ASCII>::Format(const char*, ...);
// Linux Civ6 VA 0x2f7f4f0
template Platform::ConvertStringResult Buffer<260, WIDE_CHAR>::TranslateFrom<UTF8>(const char*);
// Linux Civ6 VA 0x2f80af0
template Platform::ConvertStringResult Buffer<260, WIDE_CHAR>::TranslateFrom<UTF8>(const char*, size_t);
// Linux Civ6 VA 0x3292c10
template Platform::ConvertStringResult Buffer<260, WIDE_CHAR>::TranslateFrom<UTF16>(const char16_t*);
// Linux Civ6 VA 0x3255cc0
template Platform::ConvertStringResult Buffer<260, WIDE_CHAR>::TranslateFrom<UTF16>(const char16_t*, size_t);
// Linux Civ6 VA 0x31d0540
template Platform::ConvertStringResult Buffer<260, UTF8>::TranslateFrom<WIDE_CHAR>(const wchar_t*);
// Linux Civ6 VA 0x2f89740
template Platform::ConvertStringResult Buffer<260, UTF8>::TranslateFrom<WIDE_CHAR>(const wchar_t*, size_t);

} // namespace String
