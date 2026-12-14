#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Rivers {

class RiverVisitedFlags {
public:
    // XP2 declaration 0x2d72330
    bool GetVisited(GameCore::WorldBuilder::Rivers::RiverID riverID) const;
    // XP2 declaration 0x2d72370
    void SetVisited(GameCore::WorldBuilder::Rivers::RiverID riverID);
    // XP2 declaration 0x2d72400
    RiverVisitedFlags();
    // XP2 declaration 0x2d72410
    void SetSize(unsigned int uiPlotCount);
    // XP2 declaration 0x2d72450
    ~RiverVisitedFlags();
    // XP2 declaration 0x2d72560
    void ClearAllFlags();
private:
    xp2::Type<"std::__1::vector<unsigned char, std::__1::allocator<unsigned char> >"> m_Storage;  // 0x0
};

} // namespace xp2::GameCore::WorldBuilder::Rivers
