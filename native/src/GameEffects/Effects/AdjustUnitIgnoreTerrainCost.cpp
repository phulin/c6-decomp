#include "GameEffects/Effects/AdjustUnitIgnoreTerrainCost.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358c00
const char * AdjustUnitIgnoreTerrainCost::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_TERRAIN_COST"; }

// Linux XP2 RVA 0x2358c10
void AdjustUnitIgnoreTerrainCost::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
