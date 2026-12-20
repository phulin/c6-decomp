#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Player {

class ResourceSource {
public:
    // XP2 declaration 0x2b74a40
    ResourceSource();
    bool operator==(const ResourceSource&) const = default;
    GameCore::ResourceTypes m_eResource;  // 0x0
    int m_iResourceAmount;  // 0x4
    unsigned int m_uiPlotIndex;  // 0x8
    bool m_bPillaged;  // 0xc
};

} // namespace GameCore::Player
