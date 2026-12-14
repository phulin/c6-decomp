#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class ResourceSource {
public:
    // XP2 declaration 0x2b74a40
    ResourceSource();
private:
    GameCore::ResourceTypes m_eResource;  // 0x0
    int m_iResourceAmount;  // 0x4
    unsigned int m_uiPlotIndex;  // 0x8
    bool m_bPillaged;  // 0xc
};

} // namespace xp2::GameCore::Player
