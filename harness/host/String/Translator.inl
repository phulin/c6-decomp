#pragma once

// Civ6's String::Translator, which measures and converts text between encodings.

#include "Platform/Unicode.hpp"
#include "String/EncodingTraits.hpp"

#include <cstring>
#include <cwchar>

namespace Platform::Details {

template<class Character>
std::size_t impl_strlen(const Character* text);
extern template std::size_t impl_strlen(const char16_t*);

} // namespace Platform::Details

namespace String {

namespace Translator::Details {

template<bool Same>
struct TranslatorHelper {
    template<Encoding To, Encoding From>
    static Platform::ConvertStringResult Translate(typename EncodingTraits<To>::CharacterType* target, std::size_t size,
                                                   const typename EncodingTraits<From>::CharacterType* source, std::size_t length,
                                                   std::size_t* converted);
    template<Encoding To, Encoding From>
    static std::size_t GetRequiredCharCount(const typename EncodingTraits<From>::CharacterType* source, std::size_t length);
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

template<bool Same>
template<Encoding To, Encoding From>
std::size_t TranslatorHelper<Same>::GetRequiredCharCount(const typename EncodingTraits<From>::CharacterType* source, std::size_t length) {
    std::size_t count;
    Platform::ConvertString(static_cast<typename EncodingTraits<To>::CharacterType*>(nullptr), 0, source, length, &count);
    return static_cast<uint32>(count) + 1;
}

} // namespace Translator::Details

static std::size_t CharacterCount(const char* text) { return text ? std::strlen(text) : 0; }
static std::size_t CharacterCount(const wchar_t* text) { return text ? std::wcslen(text) : 0; }
static std::size_t CharacterCount(const char16_t* text) { return text ? Platform::Details::impl_strlen(text) : 0; }

template<Encoding To, Encoding From>
static Platform::ConvertStringResult Translate(typename EncodingTraits<To>::CharacterType* target, std::size_t size,
                                               const typename EncodingTraits<From>::CharacterType* source, std::size_t length,
                                               std::size_t* converted) {
    return Translator::Details::TranslatorHelper<false>::template Translate<To, From>(target, size, source, length, converted);
}

template<Encoding To, Encoding From>
static std::size_t GetRequiredCharCount(const typename EncodingTraits<From>::CharacterType* source, std::size_t length) {
    return Translator::Details::TranslatorHelper<false>::template GetRequiredCharCount<To, From>(source, length);
}

} // namespace String
