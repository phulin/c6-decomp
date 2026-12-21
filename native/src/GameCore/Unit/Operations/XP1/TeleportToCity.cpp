#include "GameCore/Unit/Operations/XP1/TeleportToCity.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Types/Vector.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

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
    if (bIsExclusionTest) return false;
    if (!pkUnit->CanMove()) return false;
    if (!pkPlot->IsCity()) return false;
    if (pkUnit->GetEspionage().GetOperation() != static_cast<GameCore::UnitOperationTypes>(-1)) return false;

    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (pkUnitDefinition && !pkUnitDefinition->IsSpy() &&
        !pkUnitDefinition->IsMakeTradeRoute() && pkPlot->GetOwner() != pkUnit->GetOwner()) return false;

    const auto destination = kRequest.pkParameters
        ? GetParameters(kRequest.pkParameters.get())->AsLocation()
        : GameCore::PlotCoord();
    if (destination.IsValid()) {
        if (!IsValidTeleportDestination(pkUnit, destination)) return false;
        return true;
    }

    if (pkResults) {
        ::Types::Vector<unsigned int,
            ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>> validDestinations;
        const auto & players = GameCore::Player::Manager::GetInstance().GetAlive();
        auto player = players.begin();
        const auto playerEnd = players.end();
        while (player != playerEnd) {
            const auto & districts = (*player)->GetDistricts().GetList();
            auto district = districts.begin();
            const auto districtEnd = districts.end();
            while (district != districtEnd) {
                const auto * pkDistrictPlot = (*district).GetPlot();
                if (pkDistrictPlot &&
                    IsValidTeleportDestination(pkUnit, pkDistrictPlot->GetLocation())) {
                    validDestinations.push_back(static_cast<unsigned int>(pkDistrictPlot->GetIndex()));
                }
                ++district;
            }
            ++player;
        }

        if (!validDestinations.empty()) {
            pkResults->SetVariant(0x7341ab55u, validDestinations.begin(), validDestinations.size());
            return true;
        }
    }
    return false;
}
} // namespace GameCore::Unit::Operations::XP1
