#include "GameCore/Unit/Operations/XP2/BuildRoute.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Route_ResourceCost.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"
#include "GameCore/Definition/Route_XP2.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/ResourceUsageType.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Map/Player/Visibility/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP2/BuildRoute.cpp.h"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc5350
void BuildRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc5380
BuildRoute * BuildRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildRoute.cpp",
        36, 51, 0) BuildRoute();
}

// Linux XP2 RVA 0x2dc53f0
UnitOperationTypes BuildRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc5420
BuildRoute::BuildRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc5450
bool BuildRoute::CanStart(const Unit::Instance * pkUnit, const Operation &,
    const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (!pkUnit) return false;

    const auto * map = Context::Globals::GetMap();
    if (!map || !pkUnit->GetLocation().IsValid()) return false;

    const auto & routeBuilder = map->GetRouteBuilder();
    const auto * unitPlot = pkUnit->GetPlot();
    const auto routeType = routeBuilder.GetBestRouteToBuild(unitPlot, pkUnit->GetOwner(), pkUnit->GetType());

    if (!bIsExclusionTest) {
        if (routeType == static_cast<RouteTypes>(-1)) return false;
        if (routeType == pkPlot->GetRouteType()) return false;
        if (!routeBuilder.CanHaveRoute(pkPlot, routeType)) return false;
    }

    const auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    for (auto * const buildUnit : Definitions::GetRoute_ValidBuildUnitDefinitions()) {
        const auto * const unit = buildUnit->GetUnitReference();
        const auto * const route = buildUnit->GetRouteReference();
        if (!unit || !route) continue;

        const auto unitType = static_cast<UnitTypes>(unit->GetCollectionIndex());
        const auto buildRoute = static_cast<RouteTypes>(route->GetCollectionIndex());
        if (unitType == pkUnit->GetType()) {
            if (bIsExclusionTest) return true;
            if (buildRoute != routeType) continue;

            if (pkResults) {
                auto text = Localization::Lookup("LOC_HUD_UNIT_ACTION_BUILD_ROUTE_BY_TYPE");
                text << route->GetName();
                pkResults->SetVariant(0x1f6eef50u, text.toUTF8());
                pkResults->SetVariant(0x3b130e7bu, route->GetTypeName());
            }

            const auto * routeDefinition = Definitions::GetRouteDefinitions().Find(
                static_cast<uint32>(buildRoute));
            int chargeCost = 0;
            if (routeDefinition) {
                const auto * routeXP2 = Definitions::GetRoute_XP2Definitions().Find(
                    routeDefinition->GetRouteTypeHash());
                if (routeXP2) chargeCost = routeXP2->GetBuildWithUnitChargeCost();
            }
            const auto buildCharges = pkUnit->GetBuildCharges();

            if (pkResults) {
                auto text = Localization::Lookup("LOC_HUD_UNIT_ACTION_BUILD_ROUTE_REQUIRES_BUILD_CHARGES");
                text << chargeCost;
                Reporting::AddString(*pkResults, 0xa3540d8du, text);
            }

            bool hasEnoughResources = true;
            for (auto * const definition : Definitions::GetRoute_ResourceCostDefinitions()) {
                if (!definition) continue;

                const auto * route = definition->GetRouteReference();
                if (!route) continue;
                const auto * resource = definition->GetResourceReference();
                if (!resource) continue;
                const auto routeIndex = definition->GetRouteReference()->GetCollectionIndex();
                const auto resourceType = static_cast<ResourceTypes>(
                    definition->GetResourceReference()->GetCollectionIndex());
                if (routeIndex != static_cast<uint32>(buildRoute)) continue;

                const auto amount = player.GetResources().GetResourceAmount(
                    resourceType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
                const auto cost = definition->GetBuildWithUnitCost();
                const bool hasThisResource = amount >= cost;
                if (!hasThisResource) {
                    hasEnoughResources = false;
                }
                if (pkResults) {
                    if (hasThisResource) {
                        auto text = Localization::Lookup(
                            "LOC_HUD_UNIT_ACTION_BUILD_ROUTE_REQUIRES_RESOURCE_AMOUNT_MET");
                        text << definition->GetBuildWithUnitCost();
                        text << definition->GetResourceReference()->GetName();
                        Reporting::AddString(*pkResults, 0xa3540d8du, text);
                    } else {
                        auto text = Localization::Lookup(
                            "LOC_HUD_UNIT_ACTION_BUILD_ROUTE_REQUIRES_RESOURCE_AMOUNT_UNMET");
                        text << definition->GetBuildWithUnitCost();
                        text << definition->GetResourceReference()->GetName();
                        Reporting::AddString(*pkResults, 0x87150719u, text);
                    }
                }
            }

            return buildCharges >= chargeCost && hasEnoughResources;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2dc58f0
void BuildRoute::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        Reporting::Event::Send(0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }

    auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    auto & routes = Context::Globals::GetMap()->GetRouteBuilder();
    const auto routeType = routes.GetBestRouteToBuild(pkUnit->GetPlot(), pkUnit->GetOwner(), pkUnit->GetType());
    if (routeType != static_cast<RouteTypes>(-1)) {
        auto & editRouteBuilder = Context::Globals::EditMap()->GetRouteBuilder();
        auto * editPlot = Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation());
        editRouteBuilder.SetRouteType(editPlot, routeType, pkUnit->GetOwner());

        Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()),
            pkUnit->GetComponentID(), static_cast<int>(routeType));
        if (Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit)) {
            Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0x5b4aebc1u),
                pkUnit->GetComponentID());
        }

        const auto & resourceCosts = Definitions::GetRoute_ResourceCostDefinitions();
        for (auto it = resourceCosts.begin(), end = resourceCosts.end(); it != end; ++it) {
            const auto * definition = *it;
            if (!definition) continue;

            const auto * route = definition->GetRouteReference();
            if (!route) continue;
            const auto * resource = definition->GetResourceReference();
            if (!resource) continue;
            const auto routeIndex = definition->GetRouteReference()->GetCollectionIndex();
            const auto resourceType = static_cast<ResourceTypes>(
                definition->GetResourceReference()->GetCollectionIndex());
            if (routeIndex != static_cast<uint32>(routeType)) continue;

            const auto cost = definition->GetBuildWithUnitCost();
            if (player.GetResources().GetResourceAmount(
                    resourceType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) <
                definition->GetBuildWithUnitCost()) continue;

            player.EditResources().ChangeResourceAmount(
                resourceType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -cost);
            auto & climate = Game::Climate::Manager::Edit();
            climate.ConsumeResource(player.GetID(), resourceType, cost, ResourceUsageType::RESOURCE_USAGE_ROUTE);
        }

        int chargeCost = 0;
        const auto * routeDefinition = Definitions::GetRouteDefinitions().Find(
            static_cast<uint32>(routeType));
        if (routeDefinition) {
            const auto * routeXP2 = Definitions::GetRoute_XP2Definitions().Find(
                routeDefinition->GetRouteTypeHash());
            if (routeXP2) chargeCost = routeXP2->GetBuildWithUnitChargeCost();
        }

        pkUnit->ChangeBuildCharges(-chargeCost);
        if (pkUnit->GetBuildCharges() > 0 || pkUnit->IsCombat()) {
            pkUnit->FinishMoves();
        } else {
            Reporting::Event::Send(0xc1300ee7u, pkUnit->GetComponentID(), 0);
            player.EditUnits().DelayedDestroy(pkUnit);
        }
        kCallerData.bAction = true;
    }
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2dc5c90
bool BuildRoute::MakeRequest(Request * pkRequest) {
    const auto *handler = static_cast<const BuildRoute *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    return true;
}

} // namespace GameCore::Unit::Operations::XP2
