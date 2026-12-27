#pragma once

#include "Libraries.hpp"

namespace Reflection { struct Attribute; }

#include "Reflection/TypeID.hpp"
#include "String/Global.hpp"

namespace Reflection {

class Field {
public:
    ::Reflection::TypeID m_kType;
    ::String::Global m_sName;
    ::Reflection::Attribute * m_pAttributes;
    ptrdiff_t m_Address;
    Field(::Reflection::TypeID, const char *, ptrdiff_t, ::Reflection::Attribute *);
    void * GetPtr(void *) const;
    const void * GetPtr(const void *) const;
};

} // namespace Reflection
