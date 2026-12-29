#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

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
