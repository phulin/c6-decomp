#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AdjustAlliancePlayerStrengthModifier final : public GameEffects::Effects::BaseEffect {
    GameEffects::ModifierObjectReference m_Owner;
    int m_Amount;
public:
    // XP2 declaration 0x2574c30
    AdjustAlliancePlayerStrengthModifier() = default;
    AdjustAlliancePlayerStrengthModifier(const GameEffects::Effects::AdjustAlliancePlayerStrengthModifier &);
    AdjustAlliancePlayerStrengthModifier(GameEffects::Effects::AdjustAlliancePlayerStrengthModifier &&);
    GameEffects::Effects::AdjustAlliancePlayerStrengthModifier & operator=(const GameEffects::Effects::AdjustAlliancePlayerStrengthModifier &);
    GameEffects::Effects::AdjustAlliancePlayerStrengthModifier & operator=(GameEffects::Effects::AdjustAlliancePlayerStrengthModifier &&);
    // XP2 declaration 0x2435870
    // XP2 declaration 0x24358a0
    virtual ~AdjustAlliancePlayerStrengthModifier() = default;
    // XP2 declaration 0x23a1a40
    static const char * GetTypeName();
    // XP2 declaration 0x23a1a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a1a60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a1b40
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23a1bc0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {
}
