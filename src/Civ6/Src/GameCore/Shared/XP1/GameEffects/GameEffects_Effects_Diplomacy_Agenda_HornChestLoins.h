#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class DiplomacyAgendaHornChestLoins final : public GameEffects::Effects::DiplomacySimpleEffect {
    float m_TopPercentage;
    float m_BottomPercentage;
    int m_TopRankingDiploMod;
    int m_BottomRankingDiploMod;
    int m_CantBuildDiploMod;
    GameCore::CivicTypes m_eCantBuildCivic;
public:
    // XP2 declaration 0x23abea0
    static const char * GetTypeName();
    // XP2 declaration 0x23abeb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ac0e0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23ac320
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23ac330
    virtual bool SupportsRemove() const;
protected:
    // XP2 declaration 0x2436ac0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23abec0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2436ac0
inline const char * DiplomacyAgendaHornChestLoins::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_HORN_CHEST_LOINS";
}

} // namespace GameEffects::Effects
