#pragma once

#include "Libraries.hpp"

#include "String/Encoding.hpp"
#include "char16.hpp"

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
