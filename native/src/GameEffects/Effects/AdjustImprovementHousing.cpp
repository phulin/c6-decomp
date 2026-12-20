#include "GameEffects/Effects/AdjustImprovementHousing.hpp"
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

// Linux XP2 RVA 0x234d730
const char * AdjustImprovementHousing::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_HOUSING"; }

// Linux XP2 RVA 0x234d740
void AdjustImprovementHousing::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
