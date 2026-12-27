#pragma once

#include "Libraries.hpp"

#include "String/GlobalID.hpp"

namespace Reflection {

class AttributeID : public ::String::GlobalID {
public:
    AttributeID();
    AttributeID(const char *);
};

} // namespace Reflection
