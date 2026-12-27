#pragma once

#include "Libraries.hpp"

#include "GameCore/ResourceTypes.hpp"
#include "uint.hpp"

namespace GameCore::Player {

struct ResourceSource {
    GameCore::ResourceTypes m_eResource;
    int m_iResourceAmount;
    uint m_uiPlotIndex;
    bool m_bPillaged;
    // XP2 declaration 0x2b74a40
    ResourceSource();
};

} // namespace GameCore::Player
