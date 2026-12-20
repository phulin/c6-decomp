#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23dc400
bool GameEffects::Effects::DiplomacyTension::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dc350
const char * DiplomacyTension::GetTypeName() { return "EFFECT_DIPLOMACY_TENSION"; }

// Linux XP2 RVA 0x23dc360
void DiplomacyTension::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2438aa0
const char * DiplomacyTension::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TENSION";
}

} // namespace GameEffects::Effects
