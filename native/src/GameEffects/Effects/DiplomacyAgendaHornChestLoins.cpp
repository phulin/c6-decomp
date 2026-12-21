#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/DiplomacyAgendaHornChestLoins.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23ac330
bool GameEffects::Effects::DiplomacyAgendaHornChestLoins::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23abea0
const char * DiplomacyAgendaHornChestLoins::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_HORN_CHEST_LOINS"; }

// Linux XP2 RVA 0x23abeb0
void DiplomacyAgendaHornChestLoins::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ac320
bool DiplomacyAgendaHornChestLoins::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2436ac0
const char * DiplomacyAgendaHornChestLoins::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_HORN_CHEST_LOINS";
}

// Linux XP2 RVA 0x23abec0
bool DiplomacyAgendaHornChestLoins::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = args.GetNumericValue("TopPercentage", 70).AsInt() * 0.01f;
    m_BottomPercentage = args.GetNumericValue("BottomPercentage", 30).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 6).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -7).AsInt();
    m_CantBuildDiploMod = args.GetNumericValue("CantBuildDiploMod", -3).AsInt();
    m_eCantBuildCivic = GameCore::CivicTypes(args.GetDefinitionIndex(
        "CorpsPrereqCivic", GameCore::Definitions::GetCivicDefinitions(), UINT32_MAX));
    return true;
}

} // namespace GameEffects::Effects
