#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class PropertyManagerAccessor {
public:
    // XP2 declaration 0x2641140
    ~PropertyManagerAccessor();
    // XP2 declaration 0x2641150
    GameCore::Definition::PropertyManager * Get();
    // XP2 declaration 0x2641510
    PropertyManagerAccessor();
private:
    GameCore::Definition::PropertyManager * m_pkPropertyManager;  // 0x0
};

} // namespace xp2::GameCore::Definition
