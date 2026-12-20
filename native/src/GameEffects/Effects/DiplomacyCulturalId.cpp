#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23abd20
bool GameEffects::Effects::DiplomacyCulturalId::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23abc70
const char * DiplomacyCulturalId::GetTypeName() { return "EFFECT_DIPLOMACY_CULTURAL_ID"; }

// Linux XP2 RVA 0x23abc80
void DiplomacyCulturalId::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2436a90
const char * DiplomacyCulturalId::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_CULTURAL_ID";
}

} // namespace GameEffects::Effects
