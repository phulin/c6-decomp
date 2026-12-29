#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace String {

enum Encoding { ASCII = 0, UTF8 = 1, UTF16 = 2, UTF32 = 3, WIDE_CHAR = 4, };

} // namespace String

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/char16.hpp"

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
