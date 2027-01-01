#pragma once

#include <cstddef>

#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/String/Common/String_Encoding.h"

namespace String::Translator::Details {

template<bool bIsSameEncoding>
struct TranslatorHelper {
    // XP2 declaration 0x2795370
    // XP2 declaration 0x2795440
    // XP2 declaration 0x28eac60
    // XP2 declaration 0x28eacd0
    // XP2 declaration 0x28ead30
    // XP2 declaration 0x29ff4f0
    template<::String::Encoding OtherEncoding, ::String::Encoding SourceEncoding>
    static ::Platform::ConvertStringResult Translate(typename ::String::EncodingTraits<OtherEncoding>::CharacterType * szTo, size_t uiBufferCharCount, const typename ::String::EncodingTraits<SourceEncoding>::CharacterType * szFrom, size_t uiFromLength, size_t * puiConvertedStrLen);
    // XP2 declaration 0x2d73900
    template<::String::Encoding OtherEncoding, ::String::Encoding SourceEncoding>
    static size_t GetRequiredCharCount(const typename ::String::EncodingTraits<SourceEncoding>::CharacterType * szFrom, size_t uiFromLength);
};

// Linux XP2 RVA 0x28eac60 (UTF-8 to UTF-16)
template<bool bIsSameEncoding>
template<Encoding OtherEncoding, Encoding SourceEncoding>
Platform::ConvertStringResult TranslatorHelper<bIsSameEncoding>::Translate(
    typename EncodingTraits<OtherEncoding>::CharacterType * szTo, size_t uiBufferCharCount,
    const typename EncodingTraits<SourceEncoding>::CharacterType * szFrom, size_t uiFromLength,
    size_t * puiConvertedStrLen) {
    size_t stConvertedStrLen;
    const auto eResult = Platform::ConvertString(szTo, uiBufferCharCount, szFrom, uiFromLength, &stConvertedStrLen);
    if (puiConvertedStrLen) *puiConvertedStrLen = stConvertedStrLen;
    return eResult;
}

} // namespace String::Translator::Details

namespace String::Translator {

// Linux XP2 has a local copy per translation unit.
template<Encoding OtherEncoding, Encoding SourceEncoding>
static Platform::ConvertStringResult Translate(
    typename EncodingTraits<OtherEncoding>::CharacterType * szTo, size_t uiBufferCharCount,
    const typename EncodingTraits<SourceEncoding>::CharacterType * szFrom, size_t uiFromLength,
    size_t * puiConvertedStrLen) {
    return Details::TranslatorHelper<OtherEncoding == SourceEncoding>::template Translate<OtherEncoding, SourceEncoding>(
        szTo, uiBufferCharCount, szFrom, uiFromLength, puiConvertedStrLen);
}

} // namespace String::Translator

#include <cstdarg>
#include <cstring>
#include <cwchar>

namespace Platform {
int strcmp(const char*, const char*);
int wcscmp(const wchar_t*, const wchar_t*);
char* strcpy(char*, const char*);
int vsnprintf(char*, std::size_t, const char*, va_list);
int vscprintf(const char*, va_list);
}

namespace String {

static char * Copy(char * destination, const char * source) {
    return Platform::strcpy(destination, source);
}

static int Compare(const char * left, const char * right) {
    return Platform::strcmp(left, right);
}

// Linux XP2 RVA 0x28eab00
static int CompareNoCase(const wchar_t * left, const wchar_t * right) {
    return Platform::_stricmp(left, right);
}

static int CompareNoCase(const char16_t * left, const char16_t * right) {
    return Platform::_stricmp(left, right);
}

// Linux XP2 RVA 0x20f2e80
// Linux XP2 RVA 0x2d73a10 (World Builder)
static bool Equals(const char* left, const char* right) { return Platform::strcmp(left, right) == 0; }

const bool Replace(char* buffer, std::size_t size, const char* oldText, const char* newText);
std::size_t GetFormatedLength(const char* format, va_list arguments);
void FormatBufferV(char* buffer, std::size_t size, const char* format, va_list arguments);

// XP2 0x2c6a040 in Deal_Instance.cpp. Each translation unit has a
// local copy of the character-count helper.
static std::size_t Length(const char* text) {
    return std::strlen(text);
}

static std::size_t Length(const char16_t* text) {
    return Platform::strlen(text);
}

// Linux XP2 RVA 0x28eaaf0
static std::size_t Length(const wchar_t* text) {
    return std::wcslen(text);
}

// Linux XP2 RVA 0x21643d0
// Linux XP2 RVA 0x2d4ced0 (ArrayVariant)
static std::size_t SafeLength(const char* text) {
    return text ? std::strlen(text) : 0;
}

static std::size_t SafeLength(const char16_t* text) {
    return text ? Platform::strlen(text) : 0;
}

// Linux XP2 RVA 0x2d735f0
static std::size_t SafeLength(const wchar_t* text) {
    return text ? std::wcslen(text) : 0;
}

static bool Equals(const char16_t* left, const char16_t* right) {
    return Platform::Details::impl_strcmp(left, right) == 0;
}

// Linux XP2 RVA 0x2905630
static bool Equals(const wchar_t* left, const wchar_t* right) {
    return Platform::wcscmp(left, right) == 0;
}

} // namespace String
