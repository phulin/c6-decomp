#include "GameEffects/Effects/AdjustPlayerJointWarExperience.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f180
const char * AdjustPlayerJointWarExperience::GetTypeName() { return "EFFECT_ADJUST_PLAYER_JOINTWAR_EXPERIENCE"; }

// Linux XP2 RVA 0x234f190
void AdjustPlayerJointWarExperience::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
