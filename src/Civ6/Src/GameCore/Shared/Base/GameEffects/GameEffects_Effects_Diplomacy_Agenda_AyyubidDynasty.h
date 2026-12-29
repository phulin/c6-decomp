#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class DiplomacyAgendaAyyubidDynasty final : public GameEffects::Effects::DiplomacySimpleEffect {
    int m_HasBuildingBonus;
    int m_StartedOtherReligionPenalty;
    int m_FightingOurReligionPenalty;
public:
    // XP2 declaration 0x2360750
    static const char * GetTypeName();
    // XP2 declaration 0x2360760
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2360890
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2360ab0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2360ac0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2360ad0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2433cd0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2360770
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2360a00
    bool HasOurReligiousBuilding(GameCore::PlayerTypes ePlayer, GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2360970
    bool AtWarWithOurReligion(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion);
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433cd0
inline const char * DiplomacyAgendaAyyubidDynasty::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AYYUBID_DYNASTY";
}

} // namespace GameEffects::Effects
