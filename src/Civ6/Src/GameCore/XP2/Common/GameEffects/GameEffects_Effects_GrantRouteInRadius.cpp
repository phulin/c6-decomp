#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_GrantRouteInRadius.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>> autoregGrantRouteInRadius;
}
