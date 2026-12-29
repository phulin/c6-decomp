#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AdjustDefenderStrengthModifier final : public GameEffects::Effects::BaseEffect {
    GameEffects::Instance * m_pGameEffects;
    GameEffects::ModifierId m_ModifierId;
    int m_Amount;
    int m_StackPercent;
public:
    // XP2 declaration 0x25803a0
    AdjustDefenderStrengthModifier() = default;
    AdjustDefenderStrengthModifier(const GameEffects::Effects::AdjustDefenderStrengthModifier &);
    AdjustDefenderStrengthModifier(GameEffects::Effects::AdjustDefenderStrengthModifier &&);
    GameEffects::Effects::AdjustDefenderStrengthModifier & operator=(const GameEffects::Effects::AdjustDefenderStrengthModifier &);
    GameEffects::Effects::AdjustDefenderStrengthModifier & operator=(GameEffects::Effects::AdjustDefenderStrengthModifier &&);
    // XP2 declaration 0x2435d10
    // XP2 declaration 0x2435d40
    virtual ~AdjustDefenderStrengthModifier() = default;
    // XP2 declaration 0x23a4340
    static const char * GetTypeName();
    // XP2 declaration 0x23a4350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a4360
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a4460
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23a4520
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
