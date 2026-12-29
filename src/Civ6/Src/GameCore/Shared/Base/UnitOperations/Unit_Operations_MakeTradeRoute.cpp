#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/Serialization/Functions.inl"

// Linux XP2 RVA 0x2da0920
bool GameCore::Unit::Operations::MakeTradeRoute::CanBeInterrupted() const {
    return false;
}

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 1;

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
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_MakeTradeRoute.cpp"),
        308, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2da10c0
void MakeTradeRoute::ClassParameters::SetResource(ResourceTypes eRes) {
    eResource = eRes;
}

// Linux XP2 RVA 0x2da10d0
MakeTradeRoute::ClassParameters::ClassParameters() : eResource(ResourceTypes::NO_RESOURCE) {}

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

// Linux XP2 RVA 0x2da05f0
AutoVariableString MakeTradeRoute::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("resource type: %d (%s), start: %d, %d, end: %d, %d, uiModifiers: %u", static_cast<int>(eResource),
                   GameCore::Types::GetName(eResource), kLocation0.x, kLocation0.y, kLocation1.x, kLocation1.y, uiModifiers);
    return result;
}

// Linux XP2 RVA 0x2da0420
void MakeTradeRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da0450
MakeTradeRoute * MakeTradeRoute::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_MakeTradeRoute.cpp"),
        32, 51, 0) MakeTradeRoute();
}

// Linux XP2 RVA 0x2da0490
UnitOperationTypes MakeTradeRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

} // namespace GameCore::Unit::Operations
