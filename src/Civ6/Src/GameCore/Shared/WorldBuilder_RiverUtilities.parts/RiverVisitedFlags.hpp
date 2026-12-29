#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::WorldBuilder::Rivers { class RiverID; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::WorldBuilder::Rivers {

class RiverVisitedFlags {
    std::vector<unsigned char, std::allocator<unsigned char> > m_Storage;
public:
    // XP2 declaration 0x2d72410
    void SetSize(uint uiPlotCount);
    // XP2 declaration 0x2d72560
    void ClearAllFlags();
    // XP2 declaration 0x2d72370
    void SetVisited(GameCore::WorldBuilder::Rivers::RiverID riverID);
    void ClearVisited(GameCore::WorldBuilder::Rivers::RiverID);
    // XP2 declaration 0x2d72330
    bool GetVisited(GameCore::WorldBuilder::Rivers::RiverID riverID) const;
};

} // namespace GameCore::WorldBuilder::Rivers
