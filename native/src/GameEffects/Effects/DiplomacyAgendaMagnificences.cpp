#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaMagnificences.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2363940
bool GameEffects::Effects::DiplomacyAgendaMagnificences::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2363660
const char * DiplomacyAgendaMagnificences::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_MAGNIFICENCES"; }

// Linux XP2 RVA 0x2363670
void DiplomacyAgendaMagnificences::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2363680
const char * DiplomacyAgendaMagnificences::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    return int(other) != -1 && GetCurrentValue(other) > 0
        ? "LOC_DIPLO_MODIFIER_MAGNIFICENCES_POSITIVE_TRADE"
        : "LOC_DIPLO_MODIFIER_MAGNIFICENCES_NEGATIVE_TRADE";
}

// Linux XP2 RVA 0x2363930
bool DiplomacyAgendaMagnificences::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x23636b0
bool DiplomacyAgendaMagnificences::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_maxNetValue = args.GetNumericValue("MaxNetValue", 3).AsInt();
    m_adjustPerResource = args.GetNumericValue("AdjustPerResource", 3).AsInt();
    return true;
}

} // namespace GameEffects::Effects
