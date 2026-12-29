#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_AyyubidDynasty.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaAyyubidDynasty.cpp.h"

// Linux XP2 RVA 0x2360ac0
bool GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2360750
const char * DiplomacyAgendaAyyubidDynasty::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_AYYUBID_DYNASTY"; }

// Linux XP2 RVA 0x2360760
void DiplomacyAgendaAyyubidDynasty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2360ab0
bool DiplomacyAgendaAyyubidDynasty::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433cd0
const char * DiplomacyAgendaAyyubidDynasty::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AYYUBID_DYNASTY";
}

// Linux XP2 RVA 0x2360770
bool DiplomacyAgendaAyyubidDynasty::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_HasBuildingBonus = args.GetNumericValue("HasBuildingBonus", 8).AsInt();
    m_StartedOtherReligionPenalty = args.GetNumericValue("StartedOtherReligionPenalty", -4).AsInt();
    m_FightingOurReligionPenalty = args.GetNumericValue("FightingOurReligionPenalty", -8).AsInt();
    return true;
}

// Linux XP2 RVA 0x2360890
bool DiplomacyAgendaAyyubidDynasty::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        const GameCore::ReligionTypes eOurReligion = GetOwner()->GetReligion().GetReligionTypeCreated();
        if (eOurReligion != GameCore::ReligionTypes::NO_RELIGION) {
            const bool bStartedReligion = object->GetReligion().HasCreatedReligion();
            if (bStartedReligion) {
                diploAdjustment = m_StartedOtherReligionPenalty;
                if (AtWarWithOurReligion(object->GetID(), eOurReligion))
                    diploAdjustment += m_FightingOurReligionPenalty;
            } else {
                const GameCore::BuildingTypes eOurBuilding = GetOwner()->GetReligion().GetWorshipBuilding();
                if (eOurBuilding != GameCore::BuildingTypes::NO_BUILDING &&
                    HasOurReligiousBuilding(object->GetID(), eOurBuilding))
                    diploAdjustment = m_HasBuildingBonus;
            }
        }
    }
    SetModifierValue(diploAdjustment);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x2360970
bool DiplomacyAgendaAyyubidDynasty::AtWarWithOurReligion(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion) {
    const auto& player = GameCore::Context::Globals::GetPlayer(ePlayer);
    const auto& majors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    auto major = majors.begin();
    const auto end = majors.end();
    for (; major != end; ++major) {
        if (player.GetDiplomacy().IsAtWarWith((*major)->GetID()) &&
            (*major)->GetReligion().GetReligionInMajorityOfCities() == eReligion) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2360a00
bool DiplomacyAgendaAyyubidDynasty::HasOurReligiousBuilding(GameCore::PlayerTypes ePlayer, GameCore::BuildingTypes eBuilding) {
    for (const auto& city : GameCore::Context::Globals::GetPlayer(ePlayer).GetCities().GetList())
        if (city.GetBuildings().HasBuilding(eBuilding)) return true;
    return false;
}

// Linux XP2 RVA 0x2360ad0
void DiplomacyAgendaAyyubidDynasty::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
    str << m_HasBuildingBonus << m_StartedOtherReligionPenalty << m_FightingOurReligionPenalty;
    str.NameArgument(str.GetArgumentCount() - 2, "HasBuildingBonus");
    str.NameArgument(str.GetArgumentCount() - 1, "StartedOtherReligionPenalty");
    str.NameArgument(str.GetArgumentCount(), "FightingOurReligionPenalty");
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>> autoregDiplomacyAgendaAyyubidDynasty;
}
