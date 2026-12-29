#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyTravelNewCity.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "au/GameCore/Unit/Operations/XP1/SpyTravelNewCity.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc15e0
void SpyTravelNewCity::Register() {
    Manager::Edit().Register(Create());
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
