#include "GameEffects/Effects/AdjustExtraStartingPopulationOffHomeContinent.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5040
const char * AdjustExtraStartingPopulationOffHomeContinent::GetTypeName() { return "EFFECT_ADJUST_EXTRA_STARTING_POPULATION_OFF_HOME_CONTINENT"; }

// Linux XP2 RVA 0x23a5050
void AdjustExtraStartingPopulationOffHomeContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
