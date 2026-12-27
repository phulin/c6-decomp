#pragma once

#include "Libraries.hpp"

namespace Reflection { struct Attribute; }
namespace Reflection { struct EditorAttribute; }
namespace Reflection { class Field; }

#include "Reflection/TypeID.hpp"
#include "String/Global.hpp"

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
