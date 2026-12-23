#include "GameCore/Unit/Operations/Deploy.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "Platform/Memory.hpp"

#include <cstring>

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9b930
void Deploy::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9b960
Deploy * Deploy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Deploy.cpp",
        37, 51, 0) Deploy();
}

// Linux XP2 RVA 0x2d9b9a0
UnitOperationTypes Deploy::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9b9d0
Deploy::Deploy() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9c140
SharedParameters::InstanceRef Deploy::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Deploy.cpp",
        147, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d9c1d0
bool Deploy::MakeRequest(PlotCoord location, Request * pkRequest) {
    const auto *handler = static_cast<const Deploy *>(Manager::Get().GetHandlerFromHash(Types::DEPLOY));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(location);
    return true;
}

// Linux XP2 RVA 0x2d9c460
Deploy::ClassParameters * Deploy::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d9c470
const Deploy::ClassParameters * Deploy::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d9ba00
void Deploy::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    if (pkUnit) {
        const PlotCoord kLocation = GetParameters(kNode.pkParameters.get())->AsLocation();
        Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()),
            pkUnit->GetComponentID(), 0);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_INTERCEPT);
        Formation::Movement::MoveTo(pkUnit->EditFormation(), kLocation,
            kNode.pkParameters->GetModifiers() | 0x800u);
        pkUnit->FinishMoves();
    }
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2d9baf0
bool Deploy::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
    const Map::Plot::Instance *, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (pkUnit->GetDomain() != DomainTypes::DOMAIN_AIR) return false;
    bool bCanStart = std::strcmp(pkUnit->GetDefinition()->GetPromotionClass(),
        "PROMOTION_CLASS_AIR_BOMBER") != 0;
    if (!bCanStart) return bCanStart;
    if (bIsExclusionTest) return bCanStart;

    const Map::Instance * pkMap = Context::Globals::GetMap();
    const PlotCoord kOrigin = pkUnit->GetLocation();
    const auto eOwner = pkUnit->GetOwner();
    const int iRange = pkUnit->GetMaxMoves();
    const auto & kVisibility = Context::Globals::GetPlayerVisibility(eOwner);
    PlotCoord kDestination;
    if (kRequest.pkParameters) {
        kDestination = GetParameters(kRequest.pkParameters.get())->AsLocation();
    }

    if (kDestination.IsValid()) {
        const Map::Plot::Instance * pkDestination = pkMap->GetPlot(kDestination);
        if (!kVisibility.IsVisible(pkDestination->GetLocation())) goto can_start_failed;
        if (pkMap->GetPlotDistance(kOrigin, pkDestination->GetLocation()) > iRange)
            goto can_start_failed;
        bCanStart = true;
        if (!CanDeployInPlot(pkUnit, pkDestination)) goto can_start_failed;
        goto can_start_done;
    }
    if (!pkResults) goto can_start_failed;

    {
        ::Types::Vector<unsigned int,
            ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> aDeploymentPlots;
        // Linux XP2 RVA 0x2d9c380
        auto canDeployFcn = [pkUnit, &aDeploymentPlots, pkMap, iRange, this, &kOrigin, &kVisibility]
            (const Map::Plot::Instance * pkPlot) {
                if (!kVisibility.IsVisible(pkPlot->GetLocation())) return;
                if (pkMap->GetPlotDistance(kOrigin, pkPlot->GetLocation()) > iRange) return;
                if (!CanDeployInPlot(pkUnit, pkPlot)) return;
                aDeploymentPlots.push_back(static_cast<unsigned int>(pkPlot->GetIndex()));
            };
        pkMap->IterateNeighbors(kOrigin, iRange, canDeployFcn);
        if (aDeploymentPlots.size() == 0) {
            bCanStart = false;
        } else {
            bCanStart = true;
            pkResults->SetVariant(0x7341ab55u, &aDeploymentPlots.front(), aDeploymentPlots.size());
        }
    }

    goto can_start_done;

can_start_failed:
    bCanStart = false;
can_start_done:
    return bCanStart;
}

// Linux XP2 RVA 0x2d9be00
bool Deploy::CanDeployInPlot(const Unit::Instance * pkUnit,
    const Map::Plot::Instance * pkPlot) const {
    if (!pkPlot) return false;

    const Map::Instance * pkMap = Context::Globals::GetMap();
    const PlotCoord kPlotLocation = pkPlot->GetLocation();
    const int iMaxMoves = pkUnit->GetMaxMoves();
    if (pkPlot->IsImpassable()) return false;

    const auto & kDiplomacy = Context::Globals::GetPlayer(pkUnit->GetOwner()).GetDiplomacy();
    if (pkPlot->GetOwner() != pkUnit->GetOwner() &&
        pkPlot->GetOwner() != PlayerTypes{-1} &&
        !kDiplomacy.HasAllied(pkPlot->GetOwner())) return false;

    const auto eFeature = pkPlot->GetFeature().GetType();
    if (eFeature != FeatureTypes::NO_FEATURE) {
        const auto * pkFeature = Definitions::GetFeatureDefinitions().At(
            static_cast<unsigned int>(eFeature));
        if (pkFeature && pkFeature->GetUnitMovements().GetCount() != 0) {
            const auto * pkMovement = pkFeature->GetUnitMovements().At(0);
            if (!pkMovement->IsAllowPassthrough()) return false;
            if (!pkMovement->IsAllowDestination()) return false;
        }
    }

    PlotCoord kParentLocation;
    const auto & kPairing = ObjectPairing::Manager::GetInstance();
    const Player::ComponentID kParent = kPairing.GetParent(pkUnit->GetComponentID());
    const auto & kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (kParent.GetType() == 3) {
        const auto * pkDistrict = kPlayer.GetDistricts().Find(kParent.GetID());
        if (pkDistrict) kParentLocation = pkDistrict->GetLocation();
    }
    if (!kParentLocation.IsValid() && kParent.GetType() == 1) {
        const auto * pkCarrier = kPlayer.GetUnits().Find(kParent.GetID());
        if (pkCarrier) kParentLocation = pkCarrier->GetLocation();
    }
    if (!kParentLocation.IsValid() && kParent.GetType() == 0x46) {
        const auto * pkParentPlot = pkMap->GetPlot(static_cast<int>(kParent.GetID()));
        if (pkParentPlot) kParentLocation = pkParentPlot->GetLocation();
    }
    if (!kParentLocation.IsValid()) return false;
    if (pkMap->GetPlotDistance(kParentLocation, kPlotLocation) > iMaxMoves) return false;

    const auto & kUnits = pkMap->GetUnits().GetUnits(kPlotLocation, pkUnit->GetLocationLayer());
    if (kUnits.size() == 0) return true;
    for (auto it = kUnits.begin(); it != kUnits.end(); ++it) {
        const auto * pkOtherUnit = Unit::CManager::GetUnit(*it);
        if (pkOtherUnit->GetOwner() != pkUnit->GetOwner()) return false;
        const auto eOtherFormationClass = pkOtherUnit->GetFormationClass();
        const auto eUnitFormationClass = pkUnit->GetFormationClass();
        if (pkOtherUnit != pkUnit && eOtherFormationClass == eUnitFormationClass) return false;
    }
    return true;
}

} // namespace GameCore::Unit::Operations
