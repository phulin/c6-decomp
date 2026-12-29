#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameEffects::Effects {

class DiplomacyAgendaLastVikingKing final : public GameEffects::Effects::DiplomacySimpleEffect {
    float m_TopMilitaryPercentage;
    float m_EquivalentMilitaryPercentage;
    uint m_TopMilitaryBonus;
    uint m_BetterMilitaryBonus;
public:
    // XP2 declaration 0x2362dd0
    static const char * GetTypeName();
    // XP2 declaration 0x2362de0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2362f80
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23631b0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23631c0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23631d0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2433e30
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2362df0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433e30
inline const char * DiplomacyAgendaLastVikingKing::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_LAST_VIKING_KING";
}

} // namespace GameEffects::Effects
