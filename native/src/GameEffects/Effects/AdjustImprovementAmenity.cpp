#include "GameEffects/Effects/AdjustImprovementAmenity.hpp"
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

// Linux XP2 RVA 0x23a5420
const char * AdjustImprovementAmenity::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_AMENITY"; }

// Linux XP2 RVA 0x23a5430
void AdjustImprovementAmenity::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
