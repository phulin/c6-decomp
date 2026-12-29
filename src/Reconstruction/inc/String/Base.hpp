#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/String/Common/String_Encoding.h"
#include "CivTech/Libs/String/Common/String_Encoding.h"
#include "CivTech/Libs/Types/Types_ptr64.h"

namespace String {

template<::String::Encoding TEncoding>
class Base {
public:
    using CharType = typename ::String::EncodingTraits<TEncoding>::CharacterType;
    static const CharType * const EmptyString;
protected:
    static const CharType Terminator;
    ::Types::ptr64<const CharType> m_sz;
public:
    Base();
    Base(const CharType *);
    ~Base();
    operator const CharType *() const;
    const CharType * c_str() const;
    bool IsEmpty() const;
    bool Equals(const CharType * text) const;
    int Compare(const CharType * text) const;
    int CompareNoCase(const CharType * text) const;
};

} // namespace String
