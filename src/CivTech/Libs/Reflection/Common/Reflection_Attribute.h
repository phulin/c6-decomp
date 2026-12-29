#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/String/Common/String_GlobalID.h"

namespace Reflection {

class AttributeID : public ::String::GlobalID {
public:
    AttributeID();
    AttributeID(const char *);
};

} // namespace Reflection

namespace Reflection {

struct Attribute {
    ::Reflection::AttributeID m_kType;
    ::Reflection::Attribute * m_pNext;
    Attribute(::Reflection::AttributeID);
};

} // namespace Reflection
