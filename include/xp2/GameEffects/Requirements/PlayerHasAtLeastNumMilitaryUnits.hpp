#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasAtLeastNumMilitaryUnits : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237f970
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237fb40
    // XP2 declaration 0x237fbc0
    virtual ~PlayerHasAtLeastNumMilitaryUnits();
private:
    int m_Amount;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitCreated;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitDestroyed;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
