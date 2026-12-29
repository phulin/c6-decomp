#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"
#include "Reconstruction/inc/Libraries.hpp"

namespace String { class Global; }

#include "CivTech/Libs/String/Common/String_ForwardDeclarations.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/dword.hpp"

namespace String {

class GlobalID {
    dword m_dwID;
public:
    GlobalID();
    GlobalID(const ::String::GlobalID &);
    GlobalID(const char *);
    GlobalID(const ::String::Global &);
    operator const char *() const;
    const char * c_str() const;
    bool Assign(const char *);
    bool Assign(const ::String::Global &);
    bool Assign(const ::String::GlobalID &);
    const ::String::GlobalID & operator=(const ::String::GlobalID &);
    const ::String::GlobalID & operator=(const ::String::Global &);
    const ::String::GlobalID & operator=(const char *);
    const bool Equals(const ::String::GlobalID &) const;
    const bool Equals(const ::String::Global &) const;
    const bool Equals(const char *) const;
    const bool EqualsNoCase(const char *) const;
    const size_t GetLength() const;
    const bool Valid() const;
    const bool operator==(const ::String::GlobalID &) const;
    const bool operator!=(const ::String::GlobalID &) const;
    const bool operator==(const ::String::Global &) const;
    const bool operator!=(const ::String::Global &) const;
    const bool operator==(const ::String::BaseA &) const;
    const bool operator!=(const ::String::BaseA &) const;
    const bool operator==(const char *) const;
    const bool operator!=(const char *) const;
    const bool operator<(const ::String::GlobalID &) const;
    const bool operator>(const ::String::GlobalID &) const;
    const bool operator<=(const ::String::GlobalID &) const;
    const bool operator>=(const ::String::GlobalID &) const;
    dword GetID() const;
};

} // namespace String
