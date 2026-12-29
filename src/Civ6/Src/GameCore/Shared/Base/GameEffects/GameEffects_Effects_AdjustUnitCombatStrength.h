#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects::Effects {

enum StrengthTypes { MELEE = 1, RANGED = 2, BOMBARD = 3, ANTIAIR = 4, };

} // namespace GameEffects::Effects

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitCombatStrength final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
    GameEffects::Effects::StrengthTypes m_eType;
public:
    // XP2 declaration 0x2355e40
    static const char * GetTypeName();
    // XP2 declaration 0x2355e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2355e60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23560a0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2356120
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
