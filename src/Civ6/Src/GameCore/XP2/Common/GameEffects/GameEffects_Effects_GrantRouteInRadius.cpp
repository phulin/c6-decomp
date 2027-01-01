#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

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
    const GameCore::Definition::Route * const route = GameCore::Definitions::GetRouteDefinitions().Find(static_cast<unsigned int>(m_eRoute));
    if (route) {
        const int placementValue = route->GetPlacementValue();
        auto * plotInterface = object->QueryInterface<GameEffects::IPlotInterface>();
        if (plotInterface) {
            GameCore::Map::Plot::Instance * const plot = plotInterface->GetPlot();
            if (plot) {
                GameCore::Map::Instance * map = GameCore::Context::Globals::EditMap();
                const GameCore::PlotCoord location = plot->GetLocation();
                for (int iY = -m_iRadius; iY <= m_iRadius; ++iY) {
                    for (int iX = -m_iRadius; iX <= m_iRadius; ++iX) {
                        GameCore::Map::Plot::Instance * pPlot = map->EditPlotFromDeltaWithRangeCheck(location, iX, iY, m_iRadius);
                        if (pPlot) {
                            if (!pPlot->IsImpassable()) {
                                if (!pPlot->IsWater() || (pPlot->HasCityAttributes() &&
                                    pPlot->GetCityAttributes().IsDomainValid(GameCore::DomainMask::DOMAIN_MASK_LAND))) {
                                    if (pPlot->GetRouteType() != GameCore::RouteTypes(-1)) {
                                        const int iExistingPlacementValue = GameCore::Definitions::GetRouteDefinitions().Find(
                                            static_cast<unsigned int>(pPlot->GetRouteType()))->GetPlacementValue();
                                        if (iExistingPlacementValue >= placementValue) continue;
                                    }
                                    map->GetRouteBuilder().SetRouteType(pPlot, m_eRoute, plot->GetOwner());
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x23dd450
bool GrantRouteInRadius::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>> autoregGrantRouteInRadius;
}
