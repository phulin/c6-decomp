#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentToOwnerAtWar : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c4f90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c52d0
    // XP2 declaration 0x23c5380
    virtual ~PlotAdjacentToOwnerAtWar();
private:
    int m_MinDistance;  // 0x88
    int m_MaxDistance;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnWarDeclaredHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnPeaceDeclaredHandle;  // 0xb0
};

} // namespace xp2::GameEffects::Requirements
