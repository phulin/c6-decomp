#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitReference.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/OperationResultsTypes.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Trade/Edge.hpp"
#include "GameCore/Trade/Graph.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Trade/Movement.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/Functions.hpp"
#include "au/GameCore/Unit/Operations/MakeTradeRoute.cpp.h"

// Linux XP2 RVA 0x2da0920
bool GameCore::Unit::Operations::MakeTradeRoute::CanBeInterrupted() const {
    return false;
}
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2da0420
void MakeTradeRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da0450
MakeTradeRoute * MakeTradeRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.cpp",
        32, 51, 0) MakeTradeRoute();
}

// Linux XP2 RVA 0x2da0490
UnitOperationTypes MakeTradeRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da0670
MakeTradeRoute::MakeTradeRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da0ec0
bool MakeTradeRoute::MakeRequest(const PlotCoord & kStartLocation, const PlotCoord & kGoalLocation, ResourceTypes eResource, Request * pkRequest) {
    const auto *handler = static_cast<const MakeTradeRoute *>(Manager::Get().GetHandlerFromHash(Types::MAKE_TRADE_ROUTE));
    if (handler) {
        pkRequest->eOperation = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation0(kGoalLocation);
        handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation1(kStartLocation);
        handler->EditParameters(pkRequest->pkParameters.get())->SetResource(eResource);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2da0fc0
SharedParameters::InstanceRef MakeTradeRoute::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.cpp",
        308, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2da10c0
void MakeTradeRoute::ClassParameters::SetResource(ResourceTypes eRes) {
    eResource = eRes;
}

// Linux XP2 RVA 0x2da10d0
MakeTradeRoute::ClassParameters::ClassParameters() : eResource(ResourceTypes::NO_RESOURCE) {}

// Linux XP2 RVA 0x2da11c0
MakeTradeRoute::ClassParameters * MakeTradeRoute::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2da11d0
const MakeTradeRoute::ClassParameters * MakeTradeRoute::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2da04c0
bool MakeTradeRoute::ClassParameters::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << kLocation0;
    saveTo << kLocation1;
    saveTo << eResource;
    return true;
}

// Linux XP2 RVA 0x2da0520
bool MakeTradeRoute::ClassParameters::Read(Serialization::IStream & loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    loadFrom >> kLocation0;
    loadFrom >> kLocation1;
    loadFrom >> eResource;
    return true;
}

// Linux XP2 RVA 0x2da0580
bool MakeTradeRoute::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    SharedParameters::SingleLocation::Read(kParameters, 0x53777b05u, 0x4a6c4a44u, &kLocation0);
    SharedParameters::SingleLocation::Read(kParameters, 0x24704b93u, 0x3d6b7ad2u, &kLocation1);
    const auto * resource = kParameters.FindVariant(0xf6ddb036u);
    if (resource)
        eResource = ::GameCore::Types::GetIndex(static_cast<ResourceTypes>(resource->GetValue().m_iValue));
    else
        eResource = static_cast<ResourceTypes>(-1);
    return true;
}

// Linux XP2 RVA 0x2da06a0
bool MakeTradeRoute::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
    const Map::Plot::Instance *, bool bIsExclusionTest, ResultsType * pkResults) const {
    const Definition::UnitReference pkUnitInfo = Definitions::GetUnitDefinitions().At(
        static_cast<uint32>(pkUnit->GetType()));
    if (pkUnitInfo && pkUnitInfo->IsMakeTradeRoute()) {
        if (pkUnit->GetOperationQueue().GetSize() > 0 &&
            pkUnit->GetOperationQueue().GetAt(0) != &kRequest &&
            pkUnit->GetOperationQueue().GetAt(0)->eOperation == GetOperationType()) {
            return false;
        }
        if (!pkUnit->CanMove()) return false;
        if (bIsExclusionTest) return true;

        ::GameCore::Trade::Manager & kTradeManager = ::GameCore::Trade::Manager::Edit();
        PlotCoord kTargetLocation;
        if (kRequest.pkParameters)
            kTargetLocation = GetParameters(kRequest.pkParameters.get())->AsLocation();

        if (!kTargetLocation.IsValid()) {
            if (pkResults) {
                OperationResultsTypes eResultsHint = static_cast<OperationResultsTypes>(
                    static_cast<uint>(pkResults->GetVariant(0x3ba54863u)));
                if (eResultsHint != OperationResultsTypes::OPERATION_RESULTS_NO_TARGETS) {
                    ::GameCore::Trade::PlotIndexFixedArray aTradePlots;
                    if (kTradeManager.FindPotentialRouteDestinations(*pkUnit, &aTradePlots)) {
                        if (aTradePlots.size() > 0) {
                            pkResults->SetVariant(0x7341ab55u, &aTradePlots.front(), aTradePlots.size());
                        }
                        return true;
                    }
                } else {
                    return kTradeManager.FindPotentialRouteDestinations(*pkUnit, nullptr);
                }
            } else {
                return kTradeManager.FindPotentialRouteDestinations(*pkUnit, nullptr);
            }
        } else {
            const City::Instance * pOriginCity = City::CManager::GetCityAt(pkUnit->GetLocation());
            const City::Instance * pDestinationCity = City::CManager::GetCityAt(kTargetLocation);
            ResourceTypes eResourceAttachment =
                GetParameters(kRequest.pkParameters.get())->GetResource();
            if (pOriginCity && pDestinationCity) {
                if (kTradeManager.CanStartRouteWithResource(pOriginCity->GetComponentID(),
                        pDestinationCity->GetComponentID(), eResourceAttachment)) {
                    return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2da0930
void MakeTradeRoute::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    auto * originCity = City::CManager::EditCityAt(pkUnit->GetLocation());
    auto * destinationCity = City::CManager::EditCityAt(
        GetParameters(kNode.pkParameters.get())->AsLocation());
    if (!originCity || !destinationCity) return;

    const auto resource = GetParameters(kNode.pkParameters.get())->GetResource();
    ::GameCore::Trade::Manager::Edit().StartRoute(*pkUnit, originCity->GetComponentID(),
        destinationCity->GetComponentID(), resource);

    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner()))
        Reporting::Event::Send(0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());

    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
    if (Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation()))
        Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0x68e80f6cu), pkUnit->GetComponentID());
    kCallerData.bAction = true;
}

// Linux XP2 RVA 0x2da0ae0
bool MakeTradeRoute::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData &) {
    const auto destination = GetParameters(kNode.pkParameters.get())->AsLocation1();
    if (!destination.IsValid()) return false;

    auto * destinationCity = City::CManager::EditCityAt(destination);
    if (!destinationCity) return false;
    const auto origin = GetParameters(kNode.pkParameters.get())->AsLocation0();
    auto * originCity = City::CManager::EditCityAt(origin);
    if (!originCity) return false;

    auto * formation = pkUnit->EditFormation();
    if (!formation) return false;
    auto * edge = ::GameCore::Trade::Manager::Edit().m_kGraph.EditEdge(destinationCity->GetComponentID(), originCity->GetComponentID());
    if (!edge) return false;

    const int nextPlot = edge->AdvancePathToNextPlot();
    auto * plot = Context::Globals::GetMap()->GetPlot(nextPlot);
    if (!plot) return false;
    if (!plot->GetLocation().IsValid()) return false;
    ::GameCore::Trade::Movement::MoveTo(formation, plot->GetLocation());
    return false;
}

// Linux XP2 RVA 0x2da0c30
bool MakeTradeRoute::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    PlotCoord kOriginLocation = GetParameters(kNode.pkParameters.get())->AsLocation1();
    if (!kOriginLocation.IsValid()) {
        kCallerData.bDone = true;
        return false;
    }

    City::Instance * pkOriginCity = City::CManager::EditCityAt(kOriginLocation);
    City::Instance * pkDestinationCity = City::CManager::EditCityAt(
        GetParameters(kNode.pkParameters.get())->AsLocation0());
    if (!pkOriginCity || !pkDestinationCity) {
        kCallerData.bDone = true;
        return false;
    }

    ::GameCore::Trade::Manager & kTradeManager = ::GameCore::Trade::Manager::Edit();
    if (kTradeManager.HasOutgoingRoute(pkOriginCity->GetComponentID(),
            pkDestinationCity->GetComponentID(), pkUnit->GetComponentID())) {
        if (!(pkUnit->GetLocation() == kOriginLocation)) return false;

        int iStartTurn = kNode.iPushTurn;
        int iCurrentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        if (iCurrentTurn < kTradeManager.GetEarliestEndTurnForRoute(iStartTurn)) return false;
        kTradeManager.ExpireRoute(pkOriginCity->GetComponentID(), pkDestinationCity->GetComponentID());
    }
    kCallerData.bDone = true;
    return false;
}

// Linux XP2 RVA 0x2da0da0
bool MakeTradeRoute::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    auto * originCity = City::CManager::EditCityAt(
        GetParameters(kNode.pkParameters.get())->AsLocation1());
    auto * destinationCity = City::CManager::EditCityAt(
        GetParameters(kNode.pkParameters.get())->AsLocation0());

    if (originCity && destinationCity) {
        auto & trade = ::GameCore::Trade::Manager::Edit();
        if (trade.HasOutgoingRoute(originCity->GetComponentID(), destinationCity->GetComponentID(),
                pkUnit->GetComponentID()))
            trade.CancelRoute(originCity->GetComponentID(), destinationCity->GetComponentID());
    }
    if (pkUnit) pkUnit->FinishMoves();
    return BaseHandler::Deactivate(pkUnit, kNode);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da05f0
AutoVariableString MakeTradeRoute::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("resource type: %d (%s), start: %d, %d, end: %d, %d, uiModifiers: %u", static_cast<int>(eResource),
                   GameCore::Types::GetName(eResource), kLocation0.x, kLocation0.y, kLocation1.x, kLocation1.y, uiModifiers);
    return result;
}

} // namespace GameCore::Unit::Operations
