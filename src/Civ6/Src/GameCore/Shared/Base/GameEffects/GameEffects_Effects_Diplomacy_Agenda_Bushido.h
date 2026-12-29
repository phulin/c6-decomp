#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class DiplomacyAgendaBushido final : public GameEffects::Effects::DiplomacySimpleEffect {
    float m_TopMilitaryPercentage;
    float m_TopFaithCulturePercentage;
    int m_FollowsBushidoBonus;
    int m_IgnoresBushidoPenalty;
public:
    // XP2 declaration 0x23610c0
    static const char * GetTypeName();
    // XP2 declaration 0x23610d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2361270
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23614b0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23614c0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23614d0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2433d30
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23610e0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2361440
    int GetFaithCultureStrength(GameCore::PlayerTypes ePlayer);
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433d30
inline const char * DiplomacyAgendaBushido::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_BUSHIDO";
}

} // namespace GameEffects::Effects
