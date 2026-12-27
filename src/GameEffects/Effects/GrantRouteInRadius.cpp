#include "GameCore/Definition/Route.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantRouteInRadius.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantRouteInRadius.cpp.h"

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

// Linux XP2 RVA 0x23dd250
bool GrantRouteInRadius::Apply(const GameEffects::ModifierObjectReference & object, int modifierId) {
    const auto * route = GameCore::Definitions::GetRouteDefinitions().Find(static_cast<unsigned int>(m_eRoute));
    if (!route) return true;
    const int placementValue = route->GetPlacementValue();

    auto * plotInterface = object->QueryInterface<GameEffects::IPlotInterface>();
    if (!plotInterface) return true;
    auto * plot = plotInterface->GetPlot();
    if (!plot) return true;

    GameCore::Map::Instance * map = GameCore::Context::Globals::EditMap();
    const GameCore::PlotCoord location = plot->GetLocation();
    for (int deltaY = -m_iRadius; deltaY <= m_iRadius; ++deltaY) {
        for (int deltaX = -m_iRadius; deltaX <= m_iRadius; ++deltaX) {
            auto * candidate = map->EditPlotFromDeltaWithRangeCheck(location, deltaX, deltaY, m_iRadius);
            if (!candidate || candidate->IsImpassable()) continue;
            if (candidate->IsWater() &&
                (!candidate->HasCityAttributes() ||
                 !candidate->GetCityAttributes().IsDomainValid(GameCore::DomainMask::DOMAIN_MASK_LAND)))
                continue;

            if (candidate->GetRouteType() != GameCore::RouteTypes(-1)) {
                const auto * currentRoute =
                    GameCore::Definitions::GetRouteDefinitions().Find(
                        static_cast<unsigned int>(candidate->GetRouteType()));
                if (currentRoute->GetPlacementValue() >= placementValue) continue;
            }

            map->GetRouteBuilder().SetRouteType(candidate, m_eRoute, plot->GetOwner());
        }
    }
    return true;
}

// Linux XP2 RVA 0x23dd450
bool GrantRouteInRadius::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantRouteInRadius.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>> autoregGrantRouteInRadius;
}
