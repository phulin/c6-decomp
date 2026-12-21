#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaPerpetuallyOnGuard.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2364910
bool GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23646e0
const char * DiplomacyAgendaPerpetuallyOnGuard::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_PERPETUALLY_ON_GUARD"; }

// Linux XP2 RVA 0x23646f0
void DiplomacyAgendaPerpetuallyOnGuard::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2364900
bool DiplomacyAgendaPerpetuallyOnGuard::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2433f70
const char * DiplomacyAgendaPerpetuallyOnGuard::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_DIPLO_MODIFIER_ON_GUARD_OCCUPY";
}

// Linux XP2 RVA 0x2364700
bool DiplomacyAgendaPerpetuallyOnGuard::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_PenaltyPerOccupiedCity = args.GetNumericValue("PenaltyPerOccupiedCity", -2).AsFloat();
    return true;
}

} // namespace GameEffects::Effects
