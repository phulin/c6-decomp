#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotUnitTypeMatches : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2390460
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2390600
    // XP2 declaration 0x2390660
    virtual ~PlotUnitTypeMatches();
private:
    GameCore::UnitTypes m_eUnitType;  // 0x88
    int m_iLayerIndex;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
