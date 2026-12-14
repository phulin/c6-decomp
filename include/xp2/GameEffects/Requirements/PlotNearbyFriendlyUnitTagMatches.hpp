#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotNearbyFriendlyUnitTagMatches : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c7c00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c7e90
    // XP2 declaration 0x23c7f00
    virtual ~PlotNearbyFriendlyUnitTagMatches();
private:
    bool m_bHasTag;  // 0x88
    xp2::Type<"std::__1::string"> m_sUnitTag;  // 0x90
    int m_MinDistance;  // 0xa8
    int m_MaxDistance;  // 0xac
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0xb0
};

} // namespace xp2::GameEffects::Requirements
