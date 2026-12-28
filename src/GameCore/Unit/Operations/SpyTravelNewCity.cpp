#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Unit/Operations/SpyTravelNewCity.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"
#include "RecycledIDContainer.inl"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Operations/SpyTravelNewCity.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db58f0
void SpyTravelNewCity::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db5920
SpyTravelNewCity * SpyTravelNewCity::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyTravelNewCity.cpp",
        36, 51, 0) SpyTravelNewCity();
}

// Linux XP2 RVA 0x2db5990
UnitOperationTypes SpyTravelNewCity::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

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
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyTravelNewCity.cpp",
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

// Linux XP2 RVA 0x2db6390
SpyTravelNewCity::ClassParameters * SpyTravelNewCity::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2db63a0
const SpyTravelNewCity::ClassParameters * SpyTravelNewCity::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
