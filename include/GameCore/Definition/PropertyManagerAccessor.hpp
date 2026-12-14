#pragma once

#include "Data/TypedVariantManager.hpp"

namespace GameCore::Definition {

class PropertyManagerAccessor {
public:
    PropertyManagerAccessor();
    ~PropertyManagerAccessor();
    PropertyManager* Get();

private:
    std::unique_ptr<PropertyManager> m_pkPropertyManager;
};

} // namespace GameCore::Definition
