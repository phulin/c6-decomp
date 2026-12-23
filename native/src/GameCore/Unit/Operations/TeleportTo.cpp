#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/InstanceArray.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "Platform/Memory.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db7ed0
void TeleportTo::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db7f00
TeleportTo * TeleportTo::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.cpp",
        34, 51, 0) TeleportTo();
}

// Linux XP2 RVA 0x2db7f40
UnitOperationTypes TeleportTo::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db7f70
TeleportTo::TeleportTo() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db8490
SharedParameters::InstanceRef TeleportTo::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.cpp",
        129, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2db8520
bool TeleportTo::MakeRequest(const PlotCoord & kWhere, Request * pkRequest) {
    const auto *handler = static_cast<const TeleportTo *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (!handler) return false;
    pkRequest->eOperation = GetOperationType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(kWhere);
    return true;
}

// Linux XP2 RVA 0x2db8610
TeleportTo::ClassParameters * TeleportTo::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2db8620
const TeleportTo::ClassParameters * TeleportTo::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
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
    if (!pkUnit || !pkDestination) return false;
    if (!pkDestination->GetLocation().IsValid()) return false;
    const PlotCoord destination = pkDestination->GetLocation();
    if (!CanUnitEverTeleport(pkUnit)) return false;
    if (!(pkUnit->GetLocation() != destination)) return false;
    if (!pkDestination->IsWater()) return false;
    if (pkDestination->IsShallowWater()) return false;
    if (pkDestination->IsLake()) return false;
    if (pkDestination->IsImpassable()) return false;
    if (pkDestination->GetFeatureType() != static_cast<FeatureTypes>(-1)) return false;

    if (Placement::IsValidLocation(pkUnit, destination, 0, nullptr,
                                   INT_MAX, {}) != 1) {
        return false;
    }

    const auto * pkMap = Context::Globals::GetMap();
    const auto & units = pkMap->GetUnits().GetUnits(destination, pkUnit->GetLocationLayer());
    const auto count = Placement::GetFriendlyUnitsOfTypeCount(pkUnit, units, false);
    if (count >= Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) return false;
    return true;
}

// Linux XP2 RVA 0x2db7fa0
bool TeleportTo::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
                          const Map::Plot::Instance *, bool bIsExclusionTest,
                          ResultsType *) const {
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (!CanUnitEverTeleport(pkUnit)) return false;
    if (bIsExclusionTest) return true;

    const Map::Instance * pkMap = Context::Globals::GetMap();
    if (!pkMap) return false;
    const PlotCoord destination = kRequest.pkParameters
        ? GetParameters(kRequest.pkParameters.get())->AsLocation() : PlotCoord();
    if (!destination.IsValid()) return false;
    if (!IsValidTeleportDestination(pkUnit, pkMap->GetPlot(destination))) return false;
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
    auto * memberList = &members;
    const auto * formation = pkUnit->GetFormation();
    formation->GetUnits(memberList);
    auto member = memberList->begin();
    const auto memberEnd = memberList->end();
    for (; member != memberEnd; ++member) {
        if (*member != pkUnit) Placement::Set(*member, destination, 8, 0);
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
