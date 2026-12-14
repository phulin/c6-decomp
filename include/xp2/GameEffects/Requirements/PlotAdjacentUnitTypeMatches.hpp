#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentUnitTypeMatches : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x238c810
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238c950
    // XP2 declaration 0x238c9b0
    virtual ~PlotAdjacentUnitTypeMatches();
private:
    GameCore::UnitTypes m_eUnitType;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
