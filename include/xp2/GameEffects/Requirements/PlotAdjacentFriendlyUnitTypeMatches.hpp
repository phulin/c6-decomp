#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentFriendlyUnitTypeMatches : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x238ae20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238b030
    // XP2 declaration 0x238b090
    virtual ~PlotAdjacentFriendlyUnitTypeMatches();
private:
    GameCore::UnitTypes m_eUnitType;  // 0x88
    bool m_bIncludeCenter;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
