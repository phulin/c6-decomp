#include "GameEffects/Effects/AddExpendedGreatPersonTiles.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2343d70
const char * AddExpendedGreatPersonTiles::GetTypeName() { return "EFFECT_ADD_EXPENDED_GREAT_PERSON_TILES"; }

// Linux XP2 RVA 0x2343d80
void AddExpendedGreatPersonTiles::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
