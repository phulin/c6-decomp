#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaQueenNile.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2364d20
bool GameEffects::Effects::DiplomacyAgendaQueenNile::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2364970
const char * DiplomacyAgendaQueenNile::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_QUEEN_OF_NILE"; }

// Linux XP2 RVA 0x2364980
void DiplomacyAgendaQueenNile::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2364d10
bool DiplomacyAgendaQueenNile::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433fa0
const char * DiplomacyAgendaQueenNile::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_QUEEN_NILE";
}

// Linux XP2 RVA 0x2364990
bool DiplomacyAgendaQueenNile::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopMilitaryPercentage = args.GetNumericValue("TopMilitaryPercentage", 25).AsInt() * 0.01f;
    m_TopMilitaryBonus = args.GetNumericValue("TopMilitaryBonus", 8).AsInt();
    m_EquivalentMilitaryPercentage = args.GetNumericValue("EquivalentMilitaryPercentage", 20).AsInt() * 0.01f;
    m_BetterMilitaryBonus = args.GetNumericValue("BetterMilitaryBonus", 5).AsInt();
    return true;
}

} // namespace GameEffects::Effects
