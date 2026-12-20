#include "GameEffects/Effects/DiplomacyAgendaBullMoose.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x235f790
bool GameEffects::Effects::DiplomacyAgendaBullMoose::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235f420
const char * DiplomacyAgendaBullMoose::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_BULL_MOOSE"; }

// Linux XP2 RVA 0x235f430
void DiplomacyAgendaBullMoose::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235f440
bool DiplomacyAgendaBullMoose::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    return true;
}

// Linux XP2 RVA 0x235f780
bool DiplomacyAgendaBullMoose::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x235f7a0
const char * DiplomacyAgendaBullMoose::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    return int(other) != -1 && GetCurrentValue(other) > 0
        ? "LOC_DIPLO_MODIFIER_BULL_MOOSE_POSITIVE_APPEAL"
        : "LOC_DIPLO_MODIFIER_BULL_MOOSE_NEGATIVE_APPEAL";
}

} // namespace GameEffects::Effects
