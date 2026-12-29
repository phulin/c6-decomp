#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace String { class GlobalID; }

#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_ForwardDeclarations.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace String {

class Global : public ::String::BaseA {
    using Base = ::String::BaseA;
public:
    Global();
    Global(const ::String::Global &);
    Global(const char *);
    Global(const char *, uint);
    Global(const ::String::GlobalID &);
    Global(::String::CtorType, const ::String::Base<::String::ASCII>::CharType *, ...);
private:
    void FormatCtorBodyV(const char *, va_list );
public:
    const bool Assign(const ::String::Global &);
    const bool Assign(const char *);
    const bool Assign(const char *, uint);
    const bool Assign(const ::String::GlobalID &);
    const ::String::Global & operator=(const ::String::Global &);
    const ::String::Global & operator=(const char *);
    const ::String::Global & operator=(const ::String::GlobalID &);
    void Empty();
    const bool Equals(const ::String::Global &) const;
    const bool Equals(const ::String::GlobalID &) const;
    const bool Equals(const ::String::Global::Base &) const;
    const bool Equals(const char *) const;
    const bool operator==(const ::String::Global &) const;
    const bool operator!=(const ::String::Global &) const;
    const bool operator==(const char *) const;
    const bool operator!=(const char *) const;
    const bool operator==(const ::String::Global::Base &) const;
    const bool operator!=(const ::String::Global::Base &) const;
};

} // namespace String
