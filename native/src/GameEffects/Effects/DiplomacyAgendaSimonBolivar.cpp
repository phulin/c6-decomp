#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaSimonBolivar.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23d9db0
bool GameEffects::Effects::DiplomacyAgendaSimonBolivar::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d9a00
const char * DiplomacyAgendaSimonBolivar::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_SIMON_BOLIVAR"; }

// Linux XP2 RVA 0x23d9a10
void DiplomacyAgendaSimonBolivar::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d9da0
bool DiplomacyAgendaSimonBolivar::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2438890
const char * DiplomacyAgendaSimonBolivar::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_SIMON_BOLIVAR";
}

// Linux XP2 RVA 0x23d9a20
bool DiplomacyAgendaSimonBolivar::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_MinPromotedUnits = args.GetNumericValue("MinPromotedUnits", 5).AsInt();
    m_PercentageDiffPerStep = args.GetNumericValue("PercentageDifferencePerStep", 10).AsInt() * 0.01f;
    m_NumSteps = args.GetNumericValue("NumSteps", 4).AsInt();
    m_ScorePerStep = args.GetNumericValue("ScorePerStep", 3).AsInt();
    return true;
}

} // namespace GameEffects::Effects
