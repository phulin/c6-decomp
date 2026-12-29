#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class RandomEvent; }
namespace GameCore::Definition { class RandomEvent_Damage; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class RandomEvent_DamageRandomEventReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomEvent_DamageRandomEventReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229d9a0
    static const char * GetPropertySql();
    // XP2 declaration 0x229da20
    static void AssignProperty(GameCore::Definition::RandomEvent_Damage * randomEvent_Damage, const GameCore::Definition::RandomEvent * randomEventReference);
};

} // namespace GameCore::Definition
