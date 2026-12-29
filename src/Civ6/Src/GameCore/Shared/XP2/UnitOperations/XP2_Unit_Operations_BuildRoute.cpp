#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildRoute.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc5350
void BuildRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc5450
bool BuildRoute::CanStart(const Unit::Instance * pkUnit, const Operation &,
    const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (!pkUnit) return false;

    const auto * map = Context::Globals::GetMap();
    if (!map || !pkUnit->GetLocation().IsValid()) return false;

    const auto & routeBuilder = map->GetRouteBuilder();
    const auto routeType = routeBuilder.GetBestRouteToBuild(pkUnit->GetPlot(), pkUnit->GetOwner(), pkUnit->GetType());

    if (!bIsExclusionTest) {
        if (routeType == static_cast<RouteTypes>(-1) || routeType == pkPlot->GetRouteType()) return false;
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

                const auto cost = definition->GetBuildWithUnitCost();
                const bool hasThisResource = player.GetResources().GetResourceAmount(
                    resourceType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) >= cost;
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

            if (buildCharges >= chargeCost && hasEnoughResources) return true;
            return false;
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
        editRouteBuilder.SetRouteType(Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()), routeType, pkUnit->GetOwner());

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
            Game::Climate::Manager::Edit().ConsumeResource(player.GetID(), resourceType, cost, ResourceUsageType::RESOURCE_USAGE_ROUTE);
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
    if (handler) {
        pkRequest->eOperation = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dc5380
BuildRoute * BuildRoute::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_UNIT_OPERATIONS("XP2_Unit_Operations_BuildRoute.cpp"),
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

} // namespace GameCore::Unit::Operations::XP2
