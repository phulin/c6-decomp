#include "GameEffects/Effects/AdjustPlayerReligiousTourismReduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234ff70
const char * AdjustPlayerReligiousTourismReduction::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RELIGIOUS_TOURISM_REDUCTION"; }

// Linux XP2 RVA 0x234ff80
void AdjustPlayerReligiousTourismReduction::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
