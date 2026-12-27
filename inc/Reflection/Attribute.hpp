#pragma once

#include "Libraries.hpp"

#include "Reflection/AttributeID.hpp"

namespace Reflection {

struct Attribute {
    ::Reflection::AttributeID m_kType;
    ::Reflection::Attribute * m_pNext;
    Attribute(::Reflection::AttributeID);
};

} // namespace Reflection
