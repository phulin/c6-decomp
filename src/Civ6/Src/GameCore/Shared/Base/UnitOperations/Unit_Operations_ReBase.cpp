#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReBase.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "au/GameCore/Unit/Operations/ReBase.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da7940
void ReBase::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da8100
bool ReBase::MakeRequest(const PlotCoord & kLocation, Request * pkRequest) {
    const auto *handler = static_cast<const ReBase *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (handler) {
        pkRequest->eOperation = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(kLocation);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2da81c0
SharedParameters::InstanceRef ReBase::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_ReBase.cpp"),
        234, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2da7a10
void ReBase::Start(GameCore::Unit::Instance * pkUnit, const Node & kNode,
                   StartData & kCallerData) {
    if (pkUnit) {
        const PlotCoord destination = GetParameters(kNode.pkParameters.get())->AsLocation();
        if (destination.IsValid() &&
            GameCore::Unit::Manager::Edit().ReBaseUnit(pkUnit, pkUnit->GetLocation(), destination, false)) {
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()),
                pkUnit->GetComponentID(), 0);
        }
    }
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2da7ae0
bool ReBase::CanStart(const GameCore::Unit::Instance * pkUnit, const Operation & kRequest,
                      const GameCore::Map::Plot::Instance *, bool bIsExclusionTest,
                      ResultsType * pkResults) const {
    if (pkUnit->GetDomain() != GameCore::DomainTypes::DOMAIN_AIR) return false;
    if (pkUnit->GetMovesRemaining() <= 0) return false;
    if (bIsExclusionTest) return true;

    const auto * pkMap = GameCore::Context::Globals::GetMap();
    const PlotCoord currentLocation = pkUnit->GetLocation();
    const auto * pkCurrentPlot = pkMap->GetPlot(currentLocation);
    PlotCoord destination;
    if (kRequest.pkParameters) {
        destination = GetParameters(kRequest.pkParameters.get())->AsLocation();
    }

    auto & player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    auto & pairing = GameCore::ObjectPairing::Manager::GetInstance();

    if (!destination.IsValid()) {
        if (pkResults) {
            eastl::vector<unsigned int, eastl::allocator> targetPlots;
            targetPlots.reserve(64);
            GameCore::Rules::Movement::Get().GetReBaseLocations(pkUnit, pkCurrentPlot, targetPlots);
            if (targetPlots.size() > 0) {
                pkResults->SetVariant(0x7341ab55u, &targetPlots.front(), targetPlots.size());
                return true;
            }
            return false;
        }
    } else {
        const int maxDistance = pkUnit->GetMaxMoves() * 2;
        if (pkMap->GetPlotDistance(currentLocation, destination) > maxDistance) {
            return false;
        }

        const auto * pkPlot = pkMap->GetPlot(destination);
        const auto * pkDistrict = GameCore::City::CManager::GetDistrictAt(destination);
        if (pkDistrict) {
            if (pkDistrict->GetOwner() == pkUnit->GetOwner() && !pkDistrict->IsPillaged() &&
                !GameCore::Rules::Movement::Get().IsOccupiedByEnemy(
                    pkDistrict->GetOwner(), pkPlot->GetIndex(), true)) {
                if (pkDistrict->GetComponentID() != pairing.GetParent(pkUnit->GetComponentID()) &&
                    pkDistrict->GetAirSlots() > pairing.GetNumChildren(pkDistrict->GetComponentID())) {
                    if (destination == pkUnit->GetLocation()) {
                        if (pkUnit->GetActivityType() == GameCore::UnitActivityTypes::ACTIVITY_INTERCEPT) return true;
                    } else {
                        return true;
                    }
                } else if (pkUnit->GetActivityType() == GameCore::UnitActivityTypes::ACTIVITY_INTERCEPT) {
                    return true;
                }
            }
        }

        const auto & units = player.GetUnits().GetList();
        for (auto unit = units.Begin(); unit != units.End(); unit++) {
            if (unit->GetLocation() == destination) {
                if (unit->GetAirSlots() > 0) {
                    if (unit->GetComponentID() != pairing.GetParent(pkUnit->GetComponentID()) &&
                        unit->GetAirSlots() > pairing.GetNumChildren(unit->GetComponentID())) {
                        if (destination == pkUnit->GetLocation()) {
                            if (pkUnit->GetActivityType() == GameCore::UnitActivityTypes::ACTIVITY_INTERCEPT) return true;
                        } else {
                            return true;
                        }
                    } else if (pkUnit->GetActivityType() == GameCore::UnitActivityTypes::ACTIVITY_INTERCEPT) {
                        return true;
                    }
                }
            }
        }

        if (pkPlot) {
            if (pkPlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1) &&
                pkPlot->GetImprovementOwner() == pkUnit->GetOwner()) {
                if (!player.GetImprovements().IsOccupiedByEnemy(
                        static_cast<int>(pkPlot->GetImprovementType()))) {
                    const auto * pkImprovement = GameCore::Definitions::GetImprovementDefinitions().At(
                        static_cast<unsigned int>(pkPlot->GetImprovementType()));
                    const int airSlots = pkImprovement->GetAirSlots();
                    if (pkPlot->GetImprovementID() != pairing.GetParent(pkUnit->GetComponentID()) &&
                        airSlots > pairing.GetNumChildren(pkPlot->GetImprovementID())) {
                        if (destination == pkUnit->GetLocation()) {
                            if (pkUnit->GetActivityType() == GameCore::UnitActivityTypes::ACTIVITY_INTERCEPT) return true;
                        } else {
                            return true;
                        }
                    } else if (pkUnit->GetActivityType() == GameCore::UnitActivityTypes::ACTIVITY_INTERCEPT) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

} // namespace GameCore::Unit::Operations
