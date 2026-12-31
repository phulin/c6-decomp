#pragma once

namespace String {

enum Encoding { ASCII = 0, UTF8 = 1, UTF16 = 2, UTF32 = 3, WIDE_CHAR = 4, };

#ifdef _WIN32
constexpr Encoding IOPathEncoding = UTF16;
#else
constexpr Encoding IOPathEncoding = WIDE_CHAR;
#endif

} // namespace String

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace String {

template<::String::Encoding TEncoding> struct EncodingTraits;
template<> struct EncodingTraits<::String::ASCII> {
    using CharacterType = char;
};
template<> struct EncodingTraits<::String::UTF16> {
    using CharacterType = char16;
};
template<> struct EncodingTraits<::String::UTF8> {
    using CharacterType = char;
};
template<> struct EncodingTraits<::String::WIDE_CHAR> {
    using CharacterType = wchar_t;
};

} // namespace String
