#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Containers.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Unit/Operations/TeleportTo.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db7ed0
void TeleportTo::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db8490
SharedParameters::InstanceRef TeleportTo::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_TeleportTo.cpp"),
        129, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2db8520
bool TeleportTo::MakeRequest(const PlotCoord & kWhere, Request * pkRequest) {
    const auto *handler = static_cast<const TeleportTo *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (handler) {
        pkRequest->eOperation = GetOperationType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(kWhere);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2db8060
bool TeleportTo::CanUnitEverTeleport(const Unit::Instance * pkUnit) {
    if (pkUnit) {
        const auto * pkPlot = pkUnit->GetPlot();
        if (pkPlot && pkPlot->IsWater()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2db8090
bool TeleportTo::IsValidTeleportDestination(const Unit::Instance * pkUnit,
                                            const Map::Plot::Instance * pkDestination) {
    if (pkUnit && pkDestination && pkDestination->GetLocation().IsValid()) {
        const PlotCoord destination = pkDestination->GetLocation();
        if (CanUnitEverTeleport(pkUnit) && pkUnit->GetLocation() != destination) {
            if (pkDestination->IsWater() && !pkDestination->IsShallowWater() && !pkDestination->IsLake() &&
                !pkDestination->IsImpassable() && pkDestination->GetFeatureType() == static_cast<FeatureTypes>(-1)) {
                if (Placement::IsValidLocation(pkUnit, destination, 0, nullptr, INT_MAX, {}) == 1) {
                    const auto& units = Context::Globals::GetMap()->GetUnits().GetUnits(
                        destination, pkUnit->GetLocationLayer());
                    if (Placement::GetFriendlyUnitsOfTypeCount(pkUnit, units, false) <
                        Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2db7fa0
bool TeleportTo::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
                          const Map::Plot::Instance *, bool bIsExclusionTest,
                          ResultsType *) const {
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (!CanUnitEverTeleport(pkUnit)) return false;
    if (!bIsExclusionTest) {
        const Map::Instance * const pkMap = Context::Globals::GetMap();
        if (pkMap) {
            auto kTargetLocation = kRequest.pkParameters
                ? GetParameters(kRequest.pkParameters.get())->AsLocation() : PlotCoord();
            if (kTargetLocation.IsValid()) {
                const auto * const pkTargetLocation = pkMap->GetPlot(kTargetLocation);
                if (IsValidTeleportDestination(pkUnit, pkTargetLocation)) return true;
            }
        }
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2db8210
void TeleportTo::Start(Unit::Instance * pkUnit, const Node & kNode, StartData &) {
    const PlotCoord destination = GetParameters(kNode.pkParameters.get())->AsLocation();
    if (!destination.IsValid()) return;

    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()),
                           pkUnit->GetComponentID(), 0);
    if (Placement::Set(pkUnit, destination, 0, 0) != 1) return;

    Unit::InstanceArray members;
    const auto * formation = pkUnit->GetFormation();
    formation->GetUnits(&members);
    for (auto * member : members) {
        if (member != pkUnit) Placement::Set(member, destination, 8, 0);
    }

    auto & player = Player::Manager::Edit().EditPlayer(pkUnit->GetOwner());
    const auto children = ObjectPairing::Manager::GetInstance().GetChildren(pkUnit->GetComponentID());
    for (auto childID = children.begin(); childID != children.end(); ++childID) {
        if (childID->GetType() != 1) continue;
        auto * child = player.EditUnits().Find(childID->GetID());
        if (!child) continue;
        if (child->GetActivityType() == UnitActivityTypes::ACTIVITY_INTERCEPT) {
            Unit::Manager::Edit().ReBaseUnit(child, child->GetLocation(), destination, false);
        } else {
            Placement::Set(child, destination, 8, 0);
        }
    }
}

} // namespace GameCore::Unit::Operations
