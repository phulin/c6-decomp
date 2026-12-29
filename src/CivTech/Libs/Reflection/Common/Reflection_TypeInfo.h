#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Reflection {

using Construct = void (void *);

} // namespace Reflection

namespace Reflection { class AbstractField; }
namespace Reflection { class Field; }
namespace Reflection { class TypeID; }

#include "CivTech/Libs/String/Common/String_Global.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace Reflection {

struct TypeInfo {
    ::String::Global sName;
    const ::Reflection::TypeInfo * pBaseClass;
    const ::Reflection::TypeInfo * pUnderlyingType;
    const ::Reflection::Field * aFields;
    const ::Reflection::AbstractField * aAbstractFields;
    const void * pVTable;
    ::Reflection::Construct * pfnConstruct;
    uint uiFieldCount;
    uint uiAbstractFieldCount;
    uint uiSize;
    uint uiTypeTraitFlags;
    TypeInfo(::String::Global, uint, const ::Reflection::TypeInfo *);
    const ::Reflection::Field * FindField(::String::Global) const;
    const ::Reflection::AbstractField * FindAbstractField(::String::Global) const;
    const bool IsExactType(::Reflection::TypeID) const;
    const bool IsExactType(const ::Reflection::TypeInfo *) const;
    const bool IsExactType(const ::Reflection::TypeInfo &) const;
    const bool IsOfType(::Reflection::TypeID) const;
    const bool IsOfType(const ::Reflection::TypeInfo *) const;
    const bool IsOfType(const ::Reflection::TypeInfo &) const;
    const bool IsSubclassOf(::Reflection::TypeID) const;
    const bool IsSubclassOf(const ::Reflection::TypeInfo *) const;
    const bool IsSubclassOf(const ::Reflection::TypeInfo &) const;
};

} // namespace Reflection
