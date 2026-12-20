#include "GameEffects/Effects/AdjustUnitTradeRoutePlunderImmunity.hpp"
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

// Linux XP2 RVA 0x235bd10
const char * AdjustUnitTradeRoutePlunderImmunity::GetTypeName() { return "EFFECT_ADJUST_UNIT_TRADE_ROUTE_PLUNDER_IMMUNITY"; }

// Linux XP2 RVA 0x235bd20
void AdjustUnitTradeRoutePlunderImmunity::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
