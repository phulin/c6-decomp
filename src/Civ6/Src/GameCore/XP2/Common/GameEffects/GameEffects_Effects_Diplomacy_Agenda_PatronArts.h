#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class DiplomacyAgendaPatronArts final : public GameEffects::Effects::DiplomacySimpleEffect {
    float m_TopPercentage;
    float m_BottomPercentage;
    int m_TopRankingDiploMod;
    int m_BottomRankingDiploMod;
public:
    // XP2 declaration 0x23db8f0
    static const char * GetTypeName();
    // XP2 declaration 0x23db900
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dbaa0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23dbc60
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
protected:
    // XP2 declaration 0x24389e0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23db910
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24389e0
inline const char * DiplomacyAgendaPatronArts::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_PATRON_OF_ARTS";
}

} // namespace GameEffects::Effects
