#include "GameCore/Definition/Route.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantRouteInRadius.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dd170
const char * GrantRouteInRadius::GetTypeName() { return "EFFECT_GRANT_ROUTE_IN_RADIUS"; }

// Linux XP2 RVA 0x23dd180
void GrantRouteInRadius::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dd190
bool GrantRouteInRadius::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iRadius = args.GetNumericValue("Radius", 0).AsInt();
    m_eRoute = GameCore::RouteTypes(
        args.GetDefinitionIndex("RouteType", GameCore::Definitions::GetRouteDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23dd450
bool GrantRouteInRadius::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects
