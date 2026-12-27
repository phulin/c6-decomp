#include "GameCore/Unit/Operations/XP1/TeleportToCity.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Districts.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Types/Vector.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP1/TeleportToCity.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc1c10
void TeleportToCity::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc1c40
TeleportToCity * TeleportToCity::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_TeleportToCity.cpp",
        34, 51, 0) TeleportToCity();
}

// Linux XP2 RVA 0x2dc1cb0
UnitOperationTypes TeleportToCity::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc1ce0
TeleportToCity::TeleportToCity() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc1d10
bool TeleportToCity::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation & kRequest,
    const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest,
    GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (!CanUnitEverTeleport(pkUnit)) return false;
    if (!bIsExclusionTest) {
        if (!pkUnit->CanMove()) return false;
        if (!pkPlot->IsCity()) return false;
        if (pkUnit->GetEspionage().GetOperation() != static_cast<GameCore::UnitOperationTypes>(-1)) return false;

        const auto * pkUnitInfo = Definitions::GetUnitDefinitions().At(
            static_cast<uint>(pkUnit->GetType()));
        if (pkUnitInfo) {
            if (!pkUnitInfo->IsSpy() && !pkUnitInfo->IsMakeTradeRoute()) {
                if (pkPlot->GetOwner() != pkUnit->GetOwner()) return false;
            }
        }

        auto kTargetLocation = kRequest.pkParameters
            ? GetParameters(kRequest.pkParameters.get())->AsLocation() : PlotCoord();
        if (!kTargetLocation.IsValid()) {
            if (pkResults) {
                using DestinationFixedArray = ::Types::Vector<unsigned int,
                    ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>>;
                DestinationFixedArray kDestinations;
                for (auto * pkPlayer : Player::Manager::GetInstance().GetAlive()) {
                    for (const auto & kPlayerDistrict : pkPlayer->GetDistricts().GetList()) {
                        const auto * const pkPlayerDistrictPlot = kPlayerDistrict.GetPlot();
                        if (pkPlayerDistrictPlot && IsValidTeleportDestination(pkUnit,
                                pkPlayerDistrictPlot->GetLocation())) {
                            kDestinations.push_back(static_cast<unsigned int>(pkPlayerDistrictPlot->GetIndex()));
                        }
                    }
                }

                if (!kDestinations.empty()) {
                    pkResults->SetVariant(0x7341ab55u, kDestinations.begin(), kDestinations.size());
                    return true;
                }
            }
        } else if (IsValidTeleportDestination(pkUnit, kTargetLocation)) {
            return true;
        }
    } else {
        return true;
    }
    return false;
}
} // namespace GameCore::Unit::Operations::XP1
