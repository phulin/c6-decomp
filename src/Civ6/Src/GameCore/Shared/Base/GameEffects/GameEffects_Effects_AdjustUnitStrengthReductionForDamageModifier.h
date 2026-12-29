#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitStrengthReductionForDamageModifier final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x235b770
    static const char * GetTypeName();
    // XP2 declaration 0x235b780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235b790
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235b810
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235b830
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
