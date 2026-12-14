#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_DamageRandomEventReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::RandomEvent_DamageRandomEventReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229d9a0
    static const char * GetPropertySql();
    // XP2 declaration 0x229da20
    static void AssignProperty(GameCore::Definition::RandomEvent_Damage * randomEvent_Damage, const GameCore::Definition::RandomEvent * randomEventReference);
};

} // namespace xp2::GameCore::Definition
