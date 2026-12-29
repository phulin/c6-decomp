#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Reflection { struct Attribute; }

#include "CivTech/Libs/Reflection/Common/Reflection_TypeID.h"
#include "CivTech/Libs/String/Common/String_Global.h"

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

namespace Reflection { struct Attribute; }
namespace Reflection { struct EditorAttribute; }
namespace Reflection { class Field; }

namespace Reflection {

class AbstractField {
public:
    ::Reflection::TypeID m_kType;
    ::String::Global m_sName;
    ::Reflection::Attribute * m_pAttributes;
private:
    ptrdiff_t m_Getter;
    ptrdiff_t m_Setter;
    bool m_bDirectGet;
    bool m_bDirectSet;
    bool m_bGetterPassByRef;
    bool m_bSetterPassByRef;
public:
    AbstractField();
    AbstractField(const ::Reflection::Field &, const ::Reflection::EditorAttribute &);
    void WrapField(const ::Reflection::Field &);
    void WrapField(const ::Reflection::Field &, const ::Reflection::EditorAttribute &);
    void * GetRawPtr(void *) const;
    void InvokeSetter(void *, void *) const;
    const bool HasDirectGet() const;
    const bool HasDirectSet() const;
    const bool SetterPassByRef() const;
};

} // namespace Reflection
