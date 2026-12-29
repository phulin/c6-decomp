#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AdjustCityFreePower final : public GameEffects::Effects::BaseEffect {
    int m_Amount;
    GameCore::FreePowerSourceTypes m_SourceType;
public:
    // XP2 declaration 0x23ceab0
    static const char * GetTypeName();
    // XP2 declaration 0x23ceac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cead0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cebc0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23cec90
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
