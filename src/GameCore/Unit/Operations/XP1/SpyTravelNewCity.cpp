#include "GameCore/Unit/Operations/XP1/SpyTravelNewCity.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "Platform/Memory.hpp"
#include "RecycledIDContainer.inl"
#include "au/GameCore/Unit/Operations/XP1/SpyTravelNewCity.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc15e0
void SpyTravelNewCity::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc1610
SpyTravelNewCity * SpyTravelNewCity::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyTravelNewCity.cpp",
        36, 51, 0) SpyTravelNewCity();
}

// Linux XP2 RVA 0x2dc1680
UnitOperationTypes SpyTravelNewCity::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc16b0
SpyTravelNewCity::SpyTravelNewCity() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc16e0
bool SpyTravelNewCity::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation & kRequest,
    const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest,
    GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (!CanUnitEverTeleport(pkUnit)) return false;
    if (!bIsExclusionTest) {
        if (!pkUnit->CanMove()) return false;
        if (!pkPlot->IsCity()) return false;
        if (pkUnit->GetEspionage().GetOperation() !=
            static_cast<GameCore::UnitOperationTypes>(-1)) return false;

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

// Linux XP2 RVA 0x2dc1a00
bool SpyTravelNewCity::IsValidTeleportDestination(const GameCore::Unit::Instance * pkUnit,
    const GameCore::PlotCoord kDestination) const {
    if (!pkUnit || !kDestination.IsValid() || !CanUnitEverTeleport(pkUnit)) return false;

    const auto * pkCity = GameCore::City::CManager::GetCityAt(kDestination);
    if (!pkCity) return false;

    bool bCanTeleport = false;
    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (pkUnitDefinition) {
        const bool bIsSpy = pkUnitDefinition->IsSpy();
        const auto eCityOwner = pkCity->GetOwner();
        if (bIsSpy) {
            const auto & pkCityOwner = GameCore::Context::Globals::GetPlayer(eCityOwner);
            bool bIsMajorOrMinor = pkCityOwner.IsMajor();
            if (!bIsMajorOrMinor) bIsMajorOrMinor = pkCityOwner.IsMinor();
            if (pkCityOwner.GetID() == pkUnit->GetOwner()) return true;
            if (pkCityOwner.GetTeam() == static_cast<GameCore::TeamTypes>(-1)) return true;
            if (GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetTeam() ==
                static_cast<GameCore::TeamTypes>(-1)) return true;
            if (pkCityOwner.GetTeam() ==
                GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetTeam()) return false;
            bCanTeleport = bIsMajorOrMinor;
        } else {
            bCanTeleport = eCityOwner == pkUnit->GetOwner();
        }
    }

    if (pkCity->GetLocation() != pkUnit->GetLocation() && bCanTeleport) {
        const auto ePlacementResult = GameCore::Unit::Placement::IsValidLocation(pkUnit, kDestination,
            1, nullptr, 0x7fffffff, {});
        if (ePlacementResult == 1) return true;
    }
    return false;
}
} // namespace GameCore::Unit::Operations::XP1
