#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyTravelNewCity.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Unit/Operations/SpyTravelNewCity.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db59c0
SpyTravelNewCity::SpyTravelNewCity() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db59f0
bool SpyTravelNewCity::CanStart(const Unit::Instance * pkUnit,
    const Operation & kRequest, const Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, ResultsType * pkResults) const {
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (!CanUnitEverTeleport(pkUnit)) return false;
    if (!bIsExclusionTest) {
        if (!pkUnit->CanMove()) return false;
        if (!pkPlot->IsCity()) return false;

        const auto * pkUnitInfo = Definitions::GetUnitDefinitions().At(
            static_cast<uint>(pkUnit->GetType()));
        if (pkUnitInfo && !pkUnitInfo->IsSpy()) {
            if (pkPlot->GetOwner() != pkUnit->GetOwner()) return false;
        }

        auto kTargetLocation = kRequest.pkParameters
            ? GetParameters(kRequest.pkParameters.get())->AsLocation()
            : PlotCoord();
        if (!kTargetLocation.IsValid()) {
            if (pkResults) {
                using DestinationFixedArray = ::Types::Vector<unsigned int,
                    ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>>;
                DestinationFixedArray kDestinations;
                for (auto * pkPlayer : Player::Manager::GetInstance().GetAlive()) {
                    for (const auto & kPlayerCity : pkPlayer->GetCities().GetList()) {
                        const auto * const pkPlayerCityPlot = kPlayerCity.GetPlot();
                        if (pkPlayerCityPlot && IsValidTeleportDestination(pkUnit,
                                pkPlayerCityPlot->GetLocation())) {
                            kDestinations.push_back(static_cast<unsigned int>(pkPlayerCityPlot->GetIndex()));
                        }
                    }
                }

                if (!kDestinations.empty()) {
                    pkResults->SetVariant(0x7341ab55u, kDestinations.begin(), kDestinations.size());
                    return true;
                }
            }
        } else {
            const auto & kMap = Map::GetInstance();
            const auto * pkPlot = kMap.GetPlot(kTargetLocation);
            if (Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(
                    pkUnit->GetOwner())) return false;
            if (IsValidTeleportDestination(pkUnit, kTargetLocation)) return true;
        }
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2db5d00
void SpyTravelNewCity::Start(Unit::Instance * pkUnit, const Node & kNode,
    StartData &) {
    const auto destination = GetParameters(kNode.pkParameters.get())->AsLocation();
    if (!destination.IsValid()) return;

    const auto * pkCity = City::CManager::GetCityAt(destination);
    if (!pkCity) return;
    const auto previousOwner = pkUnit->GetPlot()->GetOwner();
    const auto endTime = Rules::Espionage::Get().GetTravelTime(pkUnit, pkCity) +
        Rules::Espionage::Get().GetEstablishInCityTime(pkUnit, pkCity);
    Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().MoveSpyOffMap(pkUnit, (endTime + Context::Globals::GetGame()->GetCurrentGameTurn()), destination);

    Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy().RecheckVisibilityOn(
        previousOwner);
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()),
        pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2db5e50
bool SpyTravelNewCity::TurnStartCheck(Unit::Instance * pkUnit) {
    if (!pkUnit) return false;
    const auto * pkPlot = pkUnit->GetPlot();
    if (!pkPlot) return false;
    const auto * pkCity = City::CManager::GetCity(
        pkPlot->GetCityAttributes().GetOwningCity());
    if (!pkCity) return false;

    if (Context::Globals::GetPlayer(pkUnit->GetOwner()).GetDiplomacy().HasAllied(
            pkCity->GetOwner())) {
        const auto operationHash = static_cast<UnitOperationTypes>(GetHash());
        Rules::Espionage::Get().AbortMission(operationHash, pkUnit);
        return true;
    }

    if (!pkUnit->GetEspionage().GetOperationEndTurn() >
        Context::Globals::GetGame()->GetCurrentGameTurn()) {
        Unit::Placement::Set(pkUnit, pkUnit->GetEspionage().GetOperationEndDestination(), 0, 0);
        pkUnit->EditEspionage().SetOperation(static_cast<UnitOperationTypes>(-1));
        pkUnit->EditEspionage().SetOperationEndTurn(0);
        pkUnit->EditEspionage().SetOperationEndDestination(PlotCoord(-9999, -9999));
        pkUnit->FinishMoves();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2db6080
bool SpyTravelNewCity::CanUnitEverTeleport(const Unit::Instance * pkUnit) const {
    if (pkUnit) {
        const auto * pkUnitDefinition = Definitions::GetUnitDefinitions().At(
            static_cast<uint>(pkUnit->GetType()));
        if (pkUnitDefinition && pkUnitDefinition->IsSpy()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2db60d0
bool SpyTravelNewCity::IsValidTeleportDestination(const Unit::Instance * pkUnit,
    const PlotCoord kDestination) const {
    if (pkUnit && kDestination.IsValid() && CanUnitEverTeleport(pkUnit)) {
        const auto * pkCity = City::CManager::GetCityAt(kDestination);
        if (pkCity) {
            bool canTeleport = false;
            const auto * pkUnitDefinition = Definitions::GetUnitDefinitions().At(
                static_cast<uint>(pkUnit->GetType()));
            if (pkUnitDefinition) {
                const bool isSpy = pkUnitDefinition->IsSpy();
                const auto cityOwner = pkCity->GetOwner();
                if (isSpy) {
                    const auto & cityOwnerPlayer = Context::Globals::GetPlayer(cityOwner);
                    const bool isMajor = cityOwnerPlayer.IsMajor();
                    if (cityOwnerPlayer.GetID() == pkUnit->GetOwner()) return true;
                    if (cityOwnerPlayer.GetTeam() == static_cast<TeamTypes>(-1)) return true;
                    if (Context::Globals::GetPlayer(pkUnit->GetOwner()).GetTeam() ==
                        static_cast<TeamTypes>(-1)) return true;
                    if (cityOwnerPlayer.GetTeam() ==
                        Context::Globals::GetPlayer(pkUnit->GetOwner()).GetTeam()) return false;
                    canTeleport = isMajor;
                } else {
                    canTeleport = cityOwner == pkUnit->GetOwner();
                }
            }

            if (pkCity->GetLocation() != pkUnit->GetLocation() && canTeleport) {
                const auto placementResult = Unit::Placement::IsValidLocation(pkUnit,
                    kDestination, 1, nullptr, 0x7fffffff, {});
                if (placementResult == 1) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2db5fc0
int SpyTravelNewCity::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
}

// Linux XP2 RVA 0x2db5ff0
SharedParameters::InstanceRef SpyTravelNewCity::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_SpyTravelNewCity.cpp"),
        205, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2db62a0
bool SpyTravelNewCity::MakeRequest(const PlotCoord & kWhere, Request * pkRequest) {
    const auto *handler = static_cast<const SpyTravelNewCity *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (handler) {
        pkRequest->eOperation = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(kWhere);
        return true;
    }
    return false;
}

} // namespace GameCore::Unit::Operations
