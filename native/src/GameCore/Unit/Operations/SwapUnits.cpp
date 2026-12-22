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
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/InstanceArray.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"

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
    const PlotCoord destination = kNode.pkParameters
        ? GetParameters(kNode.pkParameters.get())->AsLocation() : PlotCoord();
    Unit::Instance * pkOtherUnit = GetSwapUnit(pkUnit, destination);
    if (!pkUnit || !pkOtherUnit) return;

    Unit::InstanceArray units;
    auto * pkUnits = &units;
    pkUnit->GetFormation()->GetUnits(pkUnits);
    auto unit = pkUnits->begin();
    const auto unitEnd = pkUnits->end();
    for (; unit != unitEnd; ++unit) {
        if (*unit == pkUnit) continue;
        Unit::Operations::Manager::Edit().Clear(*unit);
        Unit::Operations::Manager::Edit().SetActivityType(*unit, UnitActivityTypes::ACTIVITY_AWAKE);
    }

    const PlotCoord origin = pkUnit->GetLocation();
    Formation::Movement::MoveTo(pkUnit->EditFormation(), destination,
        kNode.pkParameters->GetModifiers() | 4);

    pkOtherUnit->GetFormation()->GetUnits(pkUnits);
    unit = pkUnits->begin();
    const auto otherUnitEnd = pkUnits->end();
    for (; unit != otherUnitEnd; ++unit) {
        Unit::Operations::Manager::Edit().Clear(*unit);
        Unit::Operations::Manager::Edit().SetActivityType(*unit, UnitActivityTypes::ACTIVITY_AWAKE);
    }

    Formation::Movement::MoveTo(pkOtherUnit->EditFormation(), origin,
        kNode.pkParameters->GetModifiers());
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
    if (!pkUnit || !pkUnit->CanMove() || pkUnit->HasMovedIntoZOC()) return nullptr;

    const PlotCoord location = pkUnit->GetLocation();
    if (!Context::Globals::GetMap()->GetPlot(kTargetLocation)) return nullptr;
    if (Context::Globals::GetMap()->GetPlotDistance(location, kTargetLocation) != 1) {
        return nullptr;
    }
    if (pkUnit->HasMoved() && !Formation::Movement::TestMoveTo(
            pkUnit->GetFormation(), kTargetLocation, 4)) {
        return nullptr;
    }

    const Map::Plot::Instance * pkOriginPlot = Context::Globals::GetMap()->GetPlot(location);
    const auto & units = Context::Globals::GetMap()->GetUnits().GetUnits(
        kTargetLocation, pkUnit->GetLocationLayer());
    if (!pkOriginPlot || units.size() == 0) return nullptr;

    auto unit = units.begin();
    const auto unitEnd = units.end();
    for (; unit != unitEnd; ++unit) {
        Unit::Instance * pkOtherUnit = Unit::CManager::EditUnit(*unit);
        if (pkOtherUnit && pkOtherUnit->GetOwner() == pkUnit->GetOwner() &&
            Unit::Manager::Get().AreSameFormationClass(pkOtherUnit->GetType(), pkUnit->GetType()) &&
            pkOtherUnit->CanMove() && !pkOtherUnit->HasMovedIntoZOC() &&
            (pkOtherUnit->GetMovesRemaining() >= FixedPoint(pkOriginPlot->GetMovementCost()) ||
                !pkOtherUnit->HasMoved())) {
            if (Formation::Movement::TestMoveTo(
                    const_cast<Unit::Instance *>(pkUnit)->EditFormation(), kTargetLocation, 4) &&
                Formation::Movement::TestMoveTo(pkOtherUnit->EditFormation(), location, 4)) {
                return pkOtherUnit;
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
