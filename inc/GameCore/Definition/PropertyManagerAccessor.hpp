#pragma once

#include "Libraries.hpp"

#include "GameCore/Definition/PropertyManager.hpp"

namespace GameCore::Definition {

class PropertyManagerAccessor {
protected:
    GameCore::Definition::PropertyManager * m_pkPropertyManager;
public:
    // XP2 declaration 0x2641510
    PropertyManagerAccessor();
    // XP2 declaration 0x2641140
    ~PropertyManagerAccessor();
    // XP2 declaration 0x2641150
    GameCore::Definition::PropertyManager * Get();
};

} // namespace GameCore::Definition
