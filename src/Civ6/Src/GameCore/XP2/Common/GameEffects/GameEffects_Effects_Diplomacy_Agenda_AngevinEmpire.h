#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class DiplomacyAgendaAngevinEmpire final : public GameEffects::Effects::DiplomacySimpleEffect {
    float m_HighPopulationThreshold;
    float m_LowPopulationThreshold;
    int m_TopRankingDiploMod;
    int m_BottomRankingDiploMod;
public:
    // XP2 declaration 0x23d9e10
    static const char * GetTypeName();
    // XP2 declaration 0x23d9e20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d9fc0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23da260
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
protected:
    // XP2 declaration 0x24388c0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23d9e30
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24388c0
inline const char * DiplomacyAgendaAngevinEmpire::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ANGEVIN_EMPIRE";
}

} // namespace GameEffects::Effects
