#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Reflection { struct TypeInfo; }

namespace Reflection {

class TypeID {
    const ::Reflection::TypeInfo * m_pTypeInfo;
public:
    TypeID();
    TypeID(const ::Reflection::TypeInfo *);
    TypeID(const ::Reflection::TypeInfo &);
    const bool Valid() const;
    const ::Reflection::TypeInfo * GetTypeInfo() const;
    const ::Reflection::TypeID GetParentID() const;
    const bool operator==(const ::Reflection::TypeID) const;
    const bool operator!=(const ::Reflection::TypeID) const;
};

} // namespace Reflection
