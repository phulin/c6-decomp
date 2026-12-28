#include "GameCore/Unit/Operations/AirAttack.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/CombatTypes.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/AirAttack.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d94cc0
void AirAttack::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d94cf0
AirAttack * AirAttack::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AirAttack.cpp",
        27, 51, 0) AirAttack();
}

// Linux XP2 RVA 0x2d94d30
UnitOperationTypes AirAttack::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d94d60
AirAttack::AirAttack() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d94d90
bool AirAttack::Update(Unit::Instance * pkUnit, const Node & kNode,
    ProcessingData & kCallerData) {
    if (Combat::Manager::TestAirAttackInto(pkUnit,
            GetParameters(kNode.pkParameters.get())->AsLocation())) {
        Combat::Manager::AirAttackInto(pkUnit,
            GetParameters(kNode.pkParameters.get())->AsLocation());
    }

    kCallerData.bDone = true;
    if (!pkUnit->IsDelayedDeath() &&
        kNode.kPreOperationState.eActivity == UnitActivityTypes::ACTIVITY_INTERCEPT) {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_INTERCEPT);
    }
    return false;
}

// Linux XP2 RVA 0x2d94e50
bool AirAttack::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
    const Map::Plot::Instance *, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (!pkUnit->IsCombat()) return false;
    if (pkUnit->GetDomain() != DomainTypes::DOMAIN_AIR) return false;
    if (bIsExclusionTest) return true;

    const Map::Instance * pkMap = Context::Globals::GetMap();
    const PlotCoord origin = pkUnit->GetLocation();
    const auto owner = pkUnit->GetOwner();
    const int range = pkUnit->GetRange();
    const auto & visibility = Context::Globals::GetPlayerVisibility(owner);
    PlotCoord destination;
    if (kRequest.pkParameters) {
        destination = GetParameters(kRequest.pkParameters.get())->AsLocation();
    }

    if (destination.IsValid()) {
        if (pkMap->GetPlotDistance(origin, destination) > range) return false;
        if (!visibility.IsVisible(destination)) return false;
        return Combat::Manager::TestAirAttackInto(pkUnit, destination);
    }
    if (pkResults) {
        Context::Globals::GetPlayer(pkUnit->GetOwner());
        ::Types::Vector<unsigned int,
            ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> plotIndices;
        ::Types::Vector<unsigned int,
            ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> attackTypes;
        bool any = false;
        // Linux XP2 RVA 0x2d953f0
        pkMap->IterateNeighbors(origin, range,
            [pkUnit, &plotIndices, &attackTypes, pkMap, range, &origin, &visibility, &any]
            (const Map::Plot::Instance * pkPlot) {
                if (!visibility.IsVisible(pkPlot->GetLocation())) return;
                if (pkMap->GetPlotDistance(origin, pkPlot->GetLocation()) > range) return;

                const District::Instance * pkDistrict =
                    City::CManager::GetDistrictAt(pkPlot->GetLocation());
                bool candidate = pkDistrict && Rules::Combat::Get().CanAttackTarget(
                    pkUnit, pkDistrict, CombatTypes::COMBAT_AIR);
                if (!candidate) {
                    const auto & units = pkMap->GetUnits().GetUnits(
                        pkPlot->GetLocation(), uint(0));
                    for (auto unit = units.begin(); unit != units.end(); ++unit) {
                        const auto * pkDefender = Unit::CManager::GetUnit(*unit);
                        if (Rules::Combat::Get().CanAttackTarget(
                                pkUnit, pkDefender, CombatTypes::COMBAT_AIR)) {
                            candidate = true;
                        }
                    }
                    if (!candidate && units.size() == 0) {
                        if (Rules::Combat::Get().CanAttackPlot(pkUnit, pkPlot)) {
                            candidate = true;
                        }
                    }
                }
                if (!candidate) return;

                plotIndices.push_back(static_cast<unsigned int>(pkPlot->GetIndex()));
                attackTypes.push_back(Combat::Manager::TestAirAttackInto(
                    pkUnit, pkPlot->GetLocation())
                    ? 0x34fec04du : 0u);
                any |= attackTypes.back() != 0;
            });

        if (plotIndices.size() == 0) return false;
        pkResults->SetVariant(0x7341ab55u, &plotIndices.front(), plotIndices.size());
        pkResults->SetVariant(0x257d8b5fu, &attackTypes.front(), attackTypes.size());
        return any;
    }
    return false;
}

// Linux XP2 RVA 0x2d951b0
SharedParameters::InstanceRef AirAttack::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AirAttack.cpp",
        170, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d95240
bool AirAttack::MakeRequest(const PlotCoord & kWhere, Request * pkRequest) {
    const auto *handler = static_cast<const AirAttack *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (handler) {
        pkRequest->eOperation = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(kWhere);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d956e0
AirAttack::ClassParameters * AirAttack::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d956f0
const AirAttack::ClassParameters * AirAttack::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
