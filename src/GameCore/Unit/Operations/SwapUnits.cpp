#include "GameCore/Unit/Operations/SwapUnits.hpp"
#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/Instance.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Unit/InstanceArray.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Operations/SwapUnits.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db76d0
void SwapUnits::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db7700
SwapUnits * SwapUnits::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SwapUnits.cpp",
        21, 51, 0) SwapUnits();
}

// Linux XP2 RVA 0x2db7740
UnitOperationTypes SwapUnits::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db7770
SwapUnits::SwapUnits() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db77a0
bool SwapUnits::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
    const Map::Plot::Instance *, bool, ResultsType *) const {
    const PlotCoord location = kRequest.pkParameters
        ? GetParameters(kRequest.pkParameters.get())->AsLocation() : PlotCoord();
    return GetSwapUnit(pkUnit, location) != nullptr;
}

// Linux XP2 RVA 0x2db7800
void SwapUnits::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    kCallerData.bDelete = true;
    const PlotCoord kTargetLocation = kNode.pkParameters
        ? GetParameters(kNode.pkParameters.get())->AsLocation() : PlotCoord();
    Unit::Instance * pkSwapUnit = GetSwapUnit(pkUnit, kTargetLocation);
    if (pkUnit && pkSwapUnit) {
        Unit::InstanceArray aFormationUnits;
        pkUnit->GetFormation()->GetUnits(&aFormationUnits);
        for (Unit::Instance *& pkOtherUnit : aFormationUnits) {
            if (pkOtherUnit != pkUnit) {
                Unit::Operations::Manager::Edit().Clear(pkOtherUnit);
                Unit::Operations::Manager::Edit().SetActivityType(pkOtherUnit, UnitActivityTypes::ACTIVITY_AWAKE);
            }
        }

        const PlotCoord kStartLocation = pkUnit->GetLocation();
        Formation::Movement::MoveTo(pkUnit->EditFormation(), kTargetLocation,
            kNode.pkParameters->GetModifiers() | 4);

        pkSwapUnit->GetFormation()->GetUnits(&aFormationUnits);
        for (Unit::Instance *& pkOtherUnit : aFormationUnits) {
            Unit::Operations::Manager::Edit().Clear(pkOtherUnit);
            Unit::Operations::Manager::Edit().SetActivityType(pkOtherUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        }

        Formation::Movement::MoveTo(pkSwapUnit->EditFormation(), kStartLocation,
            kNode.pkParameters->GetModifiers());
    }
}

// Linux XP2 RVA 0x2db7a20
Request SwapUnits::MakeRequest(int iX, int iY, int iFlags) {
    const auto * pkHandler = static_cast<const SwapUnits *>(
        Manager::Get().GetHandlerFromHash(GetOperationHash()));
    Request request = pkHandler ? Request(pkHandler->GetType()) : Request();
    if (pkHandler) {
        request.pkParameters = pkHandler->MakeParameters();
        pkHandler->EditParameters(request.pkParameters.get())->SetAsLocation(iX, iY);
        request.pkParameters->uiModifiers = iFlags;
        request.iFlags = iFlags;
    }
    return request;
}

// Linux XP2 RVA 0x2db7bc0
Unit::Instance * SwapUnits::GetSwapUnit(const Unit::Instance * pkUnit,
    const PlotCoord & kTargetLocation) const {
    if (pkUnit && pkUnit->CanMove() && !pkUnit->HasMovedIntoZOC()) {
        const PlotCoord kStartLocation = pkUnit->GetLocation();
        const Map::Plot::Instance * pTargetPlot = Context::Globals::GetMap()->GetPlot(kTargetLocation);
        if (!pTargetPlot) return nullptr;
        if (Context::Globals::GetMap()->GetPlotDistance(kStartLocation, kTargetLocation) != 1) {
            return nullptr;
        }
        if (!pkUnit->HasMoved() || Formation::Movement::TestMoveTo(
                pkUnit->GetFormation(), kTargetLocation, 4)) {
            const Map::Plot::Instance * pStartPlot = Context::Globals::GetMap()->GetPlot(kStartLocation);
            const auto & kPlotUnits = Context::Globals::GetMap()->GetUnits().GetUnits(
                kTargetLocation, pkUnit->GetLocationLayer());
            if (pStartPlot && kPlotUnits.size() != 0) {
                for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
                    Unit::Instance * pkLoopUnit = Unit::CManager::EditUnit(*itr);
                    if (pkLoopUnit && pkLoopUnit->GetOwner() == pkUnit->GetOwner() &&
                        Unit::Manager::Get().AreSameFormationClass(pkLoopUnit->GetType(), pkUnit->GetType()) &&
                        pkLoopUnit->CanMove() && !pkLoopUnit->HasMovedIntoZOC() &&
                        (pkLoopUnit->GetMovesRemaining() >= FixedPoint(pStartPlot->GetMovementCost()) ||
                            !pkLoopUnit->HasMoved())) {
                        Unit::Instance * thisUnit = const_cast<Unit::Instance *>(pkUnit);
                        if (Formation::Movement::TestMoveTo(
                                thisUnit->EditFormation(), kTargetLocation, 4) &&
                            Formation::Movement::TestMoveTo(pkLoopUnit->EditFormation(), kStartLocation, 4)) {
                            return pkLoopUnit;
                        }
                    }
                }
            }
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2db7b30
SharedParameters::InstanceRef SwapUnits::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SwapUnits.cpp",
        90, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2db7eb0
SwapUnits::ClassParameters * SwapUnits::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2db7ec0
const SwapUnits::ClassParameters * SwapUnits::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
