#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SwapUnits.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Containers.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db76d0
void SwapUnits::Register() {
    Manager::Edit().Register(Create());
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
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_SwapUnits.cpp"),
        90, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2db7700
SwapUnits * SwapUnits::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_SwapUnits.cpp"),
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

} // namespace GameCore::Unit::Operations
