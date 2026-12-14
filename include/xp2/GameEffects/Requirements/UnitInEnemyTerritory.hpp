#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitInEnemyTerritory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23970b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2397190
    // XP2 declaration 0x23971f0
    virtual ~UnitInEnemyTerritory();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
