#include "GameCore/Unit/Operations/BuildRoute.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/FieldStreams.inl"
#include "String/BasicT.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/BuildRoute.cpp.h"

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d98c90
void BuildRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d98cc0
BuildRoute * BuildRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildRoute.cpp",
        30, 51, 0) BuildRoute();
}

// Linux XP2 RVA 0x2d98d00
UnitOperationTypes BuildRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d98e40
BuildRoute::BuildRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d98d30
bool BuildRoute::ClassParameters::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << eRouteType;
    return true;
}

// Linux XP2 RVA 0x2d98d70
bool BuildRoute::ClassParameters::Read(Serialization::IStream & loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    loadFrom >> eRouteType;
    return true;
}

// Linux XP2 RVA 0x2d98db0
bool BuildRoute::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    if (const auto * route = kParameters.FindVariant(0x27394309u))
        eRouteType = GameCore::Types::GetIndex(static_cast<RouteTypes>(route->GetValue().m_iValue));
    return true;
}

// Linux XP2 RVA 0x2d98de0
AutoVariableString BuildRoute::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(0x80u);
    result.sprintf("route type: %d (%s), uiModifiers: %u", static_cast<int>(eRouteType),
        GameCore::Types::GetName(eRouteType), uiModifiers);
    return result;
}

// Linux XP2 RVA 0x2d98e70
bool BuildRoute::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, ResultsType *) const {
    if (!pkUnit) return false;

    const auto * map = Context::Globals::GetMap();
    if (!map || !pkUnit->GetLocation().IsValid()) return false;

    const auto & routeBuilder = map->GetRouteBuilder();
    const auto * unitPlot = pkUnit->GetPlot();
    const auto type = routeBuilder.GetBestRouteToBuild(unitPlot, pkUnit->GetOwner(), static_cast<UnitTypes>(-1));

    if (!bIsExclusionTest) {
        if (type == static_cast<RouteTypes>(-1)) return false;
        if (type == pkPlot->GetRouteType()) return false;
        if (!routeBuilder.CanHaveRoute(pkPlot, type)) return false;
    }

    const auto & definitions = Definitions::GetRoute_ValidBuildUnitDefinitions();
    for (auto it = definitions.begin(), end = definitions.end(); it != end; ++it) {
        const auto * definition = *it;
        const auto * unit = definition->GetUnitReference();
        const auto * route = definition->GetRouteReference();
        if (!unit || !route) continue;
        const auto unitIndex = unit->GetCollectionIndex();
        const auto routeIndex = route->GetCollectionIndex();
        const auto unitType = pkUnit->GetType();
        const bool routeMatches = routeIndex == static_cast<uint32>(type);
        if (unitIndex == static_cast<uint32>(unitType) && (routeMatches || bIsExclusionTest)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d98fc0
void BuildRoute::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        Reporting::Event::Send(0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }

    auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    auto & routes = Context::Globals::GetMap()->GetRouteBuilder();
    const auto type = routes.GetBestRouteToBuild(pkUnit->GetPlot(), pkUnit->GetOwner(), static_cast<UnitTypes>(-1));
    if (type != static_cast<RouteTypes>(-1)) {
        Context::Globals::EditMap()->GetRouteBuilder().SetRouteType(
            Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()), type, static_cast<PlayerTypes>(-1));
        Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u,
            GetHash()),
            pkUnit->GetComponentID(), static_cast<int>(type));
        if (Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit)) {
            Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0x5b4aebc1u), pkUnit->GetComponentID());
        }

        pkUnit->ChangeBuildCharges(-1);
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

// Linux XP2 RVA 0x2d991c0
RouteTypes BuildRoute::GetRequestRouteType(const SharedParameters::InstanceRef pkOperationRequest) const {
    const auto *parameters = static_cast<const ClassParameters *>(pkOperationRequest.get());
    return parameters ? parameters->eRouteType : RouteTypes::NO_ROUTE;
}

// Linux XP2 RVA 0x2d991e0
void BuildRoute::SetAsRequestRouteType(SharedParameters::InstanceRef pkOperationRequest, RouteTypes eRouteType) const {
    if (pkOperationRequest) static_cast<ClassParameters *>(pkOperationRequest.get())->eRouteType = eRouteType;
}

// Linux XP2 RVA 0x2d991f0
SharedParameters::InstanceRef BuildRoute::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildRoute.cpp",
        206, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Operations
