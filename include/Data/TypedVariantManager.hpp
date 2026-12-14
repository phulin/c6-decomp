#pragma once

#include "XP2/Types.hpp"

#include <map>
#include <string>

namespace Data {

class VariantManager {
public:
    std::map<VariantKey, std::string> names;
    VariantKey RegisterKey(const char* name);
};

class TypedVariantManager : public VariantManager {
public:
    static TypedVariantManager* GetDefault();
};

} // namespace Data
