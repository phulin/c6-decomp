#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaHammurabiDistricts.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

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

    const auto& cities = object->GetCities();
    auto cityIt = cities.begin();
    const auto cityEnd = cities.end();
    if (cityIt != cityEnd) {
        do {
            const auto& city = *cityIt;
            int numDistricts = city.GetDistricts().GetNumDistricts(true, true, true, false, false);
            if (numDistricts + 1 >= city.GetDistricts().GetNumAllowedDistricts())
                diploAdjustment += m_bonusForFullCity;
            else
                diploAdjustment -= m_penaltyForEmptyCity;
            ++cityIt;
        } while (cityIt != cityEnd);
    }

    int numCities = static_cast<int>(object->GetCities().GetCount());
    int numTooOften = 0;
    int numGood = 0;
    for (const auto& districtDef : GameCore::Definitions::GetDistrictDefinitions()) {
        int numDistricts = object->GetDistricts().GetNumDistrictsOfType(
            static_cast<GameCore::DistrictTypes>(districtDef->GetCollectionIndex()), true, false);
        if (numDistricts <= 0) continue;
        numTooOften += numDistricts >= numCities * 0.75f;
        if (numCities * 0.5f > numDistricts)
            ++numGood;
        else
            continue;
    }

    diploAdjustment -= m_penaltyForBadSpread * numTooOften;
    if (numTooOften == 0) diploAdjustment += m_bonusForGoodSpread * numGood;
    const int MAX_DIPLO_ADJUST = 15;
    diploAdjustment = std::min(std::max(diploAdjustment, -MAX_DIPLO_ADJUST), MAX_DIPLO_ADJUST);

    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects
