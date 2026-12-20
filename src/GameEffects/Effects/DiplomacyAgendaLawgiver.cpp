#include "GameEffects/Effects/DiplomacyAgendaLawgiver.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23db3d0
const char* DiplomacyAgendaLawgiver::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_LAWGIVER"; }

// Linux XP2 RVA 0x23db3e0
void DiplomacyAgendaLawgiver::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23db3f0
bool DiplomacyAgendaLawgiver::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopPercentage", 70 * 256)) * 0.01f;
    m_BottomPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomPercentage", 30 * 256)) * 0.01f;
    m_TopRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopRankingDiploMod", 8 * 256));
    m_BottomRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomRankingDiploMod", -8 * 256));
    m_BonusIfNotOriginalOwner = GameCore::FixedPoint::AsInt(args.GetNumericValue("BonusIfNotOriginalOwner", 50 * 256));
    return true;
}

// Linux XP2 RVA 0x23db5d0
bool DiplomacyAgendaLawgiver::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        (void)ComputeLawgiverStatus(GetOwner());
        const int status = ComputeLawgiverStatus(object);
        int count = 1, rank = 1;
        for (const int id : manager.GetAliveMajors()) {
            if (id == object->GetID() || !manager.IsMajor(id)) continue;
            ++count;
            rank += ComputeLawgiverStatus(object->game->GetPlayer(id)) > status;
        }
        if (count > 1) {
            if (rank <= std::max(1, int((1.f - m_TopPercentage) * count))) value = m_TopRankingDiploMod;
            else if (status < 100 && rank >= (1.f - m_BottomPercentage) * count) value = m_BottomRankingDiploMod;
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23db790
int DiplomacyAgendaLawgiver::ComputeLawgiverStatus(const GameEffects::PlayerReference & object) {
    const auto& cities = *object->GetCities();
    unsigned total = 0;
    int count = 0;
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        const auto& city = it->second;
        const auto& identity = city.GetCulturalIdentity();
        total += GameCore::FixedPoint::AsInt(identity.GetLoyalty());
        const auto& yields = city.yields.value();
        using Growth = GameCore::City::Growth;
        const auto mood = yields.economic
            ? Growth::GetHappiness(city.city, Growth::GetAmenities(city.growth, *yields.economic), *yields.economic)
            : yields.happiness;
        const auto* row = GameCore::Definitions::GetHappinessDefinitions().At(unsigned(mood));
        if (const auto modifier = row->GetNonFoodYieldModifier()) total += int(*modifier);
        if (identity.original_owner != city.GetOwner()) total += m_BonusIfNotOriginalOwner;
        ++count;
    }
    return count ? int(total) / count : 0;
}

// Linux XP2 RVA 0x23db8e0
bool DiplomacyAgendaLawgiver::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x24389b0
const char * DiplomacyAgendaLawgiver::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_LAWGIVER";
}

} // namespace GameEffects::Effects
