#pragma once

#include "XP2/Types.hpp"

#include <map>
#include <string>

namespace GameCore::Definition {

// Name registration for the default Data::TypedVariantManager.
struct PropertyManager {
    std::map<Data::VariantKey, std::string> names;
    Data::VariantKey RegisterKey(const char* name);
};

class PropertyManagerAccessor {
public:
    PropertyManagerAccessor();
    ~PropertyManagerAccessor();
    PropertyManager* Get();

private:
    std::unique_ptr<PropertyManager> m_pkPropertyManager;
};

} // namespace GameCore::Definition
