#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaHammurabiDistricts.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.inl"
#include "au/GameEffects/Effects/DiplomacyAgendaHammurabiDistricts.cpp.h"

#include <algorithm>

// Linux XP2 RVA 0x23627d0
bool GameEffects::Effects::DiplomacyAgendaHammurabiDistricts::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23623a0
const char * DiplomacyAgendaHammurabiDistricts::GetTypeName() { return "EFFECT_PLAYER_DIPLOMACY_AGENDA_DISTRICT_SPREAD"; }

// Linux XP2 RVA 0x23623b0
void DiplomacyAgendaHammurabiDistricts::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23627c0
bool DiplomacyAgendaHammurabiDistricts::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2362830
const char * DiplomacyAgendaHammurabiDistricts::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int value = int(other) == -1 ? 0 : GetCurrentValue(other);
    if (value > 0) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_HAMMURABI_DISTRICT_POSITIVE";
    if (value < 0) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_HAMMURABI_DISTRICT_NEGATIVE";
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_HAMMURABI_DISTRICT";
}

// Linux XP2 RVA 0x23623c0
bool DiplomacyAgendaHammurabiDistricts::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_bonusForFullCity = args.GetNumericValue("BonusForFullCity", 5).AsInt();
    m_penaltyForEmptyCity = args.GetNumericValue("PenaltyForEmptyCity", 2).AsInt();
    m_bonusForGoodSpread = args.GetNumericValue("BonusForGoodSpread", 2).AsInt();
    m_penaltyForBadSpread = args.GetNumericValue("PenaltyForBadSpread", 8).AsInt();
    return true;
}

// Linux XP2 RVA 0x2362530
bool DiplomacyAgendaHammurabiDistricts::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    GameCore::IndexList<int, GameCore::Definition::DistrictCollection,
        &GameCore::Definitions::GetDistrictDefinitions, void> districtCounts(0);

    for (const auto& city : object->GetCities()) {
        if (city.GetDistricts().GetNumDistricts(true, true, true, false, false) + 1 >=
            city.GetDistricts().GetNumAllowedDistricts())
            diploAdjustment += m_bonusForFullCity;
        else
            diploAdjustment -= m_penaltyForEmptyCity;
    }

    int numCities = static_cast<int>(object->GetCities().GetCount());
    int numTooOften = 0;
    int numGood = 0;
    for (const auto& districtDef : GameCore::Definitions::GetDistrictDefinitions()) {
        int numDistricts = object->GetDistricts().GetNumDistrictsOfType(
            static_cast<GameCore::DistrictTypes>(districtDef->GetCollectionIndex()), true, false);
        if (numDistricts > 0) {
            if (numDistricts >= numCities * 0.75f)
                ++numTooOften;
            if (numDistricts < numCities * 0.5f)
                ++numGood;
        }
    }

    diploAdjustment -= m_penaltyForBadSpread * numTooOften;
    if (numTooOften == 0) diploAdjustment += m_bonusForGoodSpread * numGood;
    const int MAX_DIPLO_ADJUST = 15;
    diploAdjustment = std::min(std::max(diploAdjustment, -MAX_DIPLO_ADJUST), MAX_DIPLO_ADJUST);

    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}


// Linux XP2 RVA 0x23627e0
void DiplomacyAgendaHammurabiDistricts::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaHammurabiDistricts.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>> autoregDiplomacyAgendaHammurabiDistricts;
}
