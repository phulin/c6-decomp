#include "GameEffects/Effects/AdjustBorderExpansion.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Collections/AllPlotYields.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344dc0
const char * AdjustBorderExpansion::GetTypeName() { return "EFFECT_ADJUST_CITY_CULTURE_BORDER_EXPANSION"; }

// Linux XP2 RVA 0x2344dd0
void AdjustBorderExpansion::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
