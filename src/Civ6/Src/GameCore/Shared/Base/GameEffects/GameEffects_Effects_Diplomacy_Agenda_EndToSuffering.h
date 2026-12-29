#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class DiplomacyAgendaEndToSuffering final : public GameEffects::Effects::DiplomacySimpleEffect {
    float m_fTargetHolySitePercentage;
    float m_fDisappointingHolySitePercentage;
    float m_fTargetLargeCityPercentage;
    float m_fDisappointingLargeCityPercentage;
    int m_iMaxPositiveModifier;
    int m_iMaxNegativeModifier;
public:
    // XP2 declaration 0x23615e0
    static const char * GetTypeName();
    // XP2 declaration 0x23615f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2361840
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2361a90
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2361aa0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2361ab0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2433d60
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2361600
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433d60
inline const char * DiplomacyAgendaEndToSuffering::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_END_TO_SUFFERING";
}

} // namespace GameEffects::Effects
