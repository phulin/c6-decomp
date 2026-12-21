#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaArchipelagicState.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23606f0
bool GameEffects::Effects::DiplomacyAgendaArchipelagicState::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2360100
const char * DiplomacyAgendaArchipelagicState::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ARCHIPELAGIC_STATE"; }

// Linux XP2 RVA 0x2360110
void DiplomacyAgendaArchipelagicState::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23606e0
bool DiplomacyAgendaArchipelagicState::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2433ca0
const char * DiplomacyAgendaArchipelagicState::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ARCHIPELAGIC_STATE";
}

// Linux XP2 RVA 0x2360120
bool DiplomacyAgendaArchipelagicState::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_fAcceptableIslandPercentage = args.GetNumericValue("AcceptableIslandPercentage", 20).AsFloat() * 0.01f;
    m_iMaxTilesSmallIsland = args.GetNumericValue("MaxTilesSmallIsland", 7).AsInt();
    m_iMaxTilesMediumIsland = args.GetNumericValue("MaxTilesMediumIsland", 19).AsInt();
    m_iMaxTilesLargeIsland = args.GetNumericValue("MaxTilesLargeIsland", 37).AsInt();
    m_iMaxPositiveModifier = args.GetNumericValue("MaxPositiveModifier", 8).AsInt();
    m_iMaxNegativeModifier = args.GetNumericValue("MaxNegativeModifier", -8).AsInt();
    m_fAcceptableIslandPercentage = std::max(m_fAcceptableIslandPercentage, GameCore::FixedPoint(0.01f));
    return true;
}

} // namespace GameEffects::Effects
