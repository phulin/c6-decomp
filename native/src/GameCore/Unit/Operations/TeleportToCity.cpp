#include "GameCore/Unit/Operations/TeleportToCity.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Districts.inl"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/UnitID.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db8630
void TeleportToCity::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db8660
TeleportToCity * TeleportToCity::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportToCity.cpp",
        35, 51, 0) TeleportToCity();
}

// Linux XP2 RVA 0x2db86a0
UnitOperationTypes TeleportToCity::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db86d0
TeleportToCity::TeleportToCity() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db8700
bool TeleportToCity::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation & kRequest,
    const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest,
    GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (!CanUnitEverTeleport(pkUnit)) return false;
    if (!bIsExclusionTest) {
        if (!pkUnit->CanMove()) return false;
        if (!pkPlot->IsCity()) return false;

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

// Linux XP2 RVA 0x2db89e0
void TeleportToCity::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node & kNode,
    GameCore::Unit::Operations::StartData &) {
    const GameCore::PlotCoord destination = GetParameters(kNode.pkParameters.get())->AsLocation();
    if (!destination.IsValid()) return;

    auto * pkFormation = pkUnit->EditFormation();
    if (pkFormation->GetUnitCount() >= 2) {
        pkFormation->RemoveUnit(pkUnit->GetID());
        GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).EditFormations().Create(pkUnit->GetID());
    }

    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()),
        pkUnit->GetComponentID(), 0);
    GameCore::Unit::Placement::Set(pkUnit, destination, 0, 0);
    pkUnit->FinishMoves();
}

// Linux XP2 RVA 0x2db8b70
bool TeleportToCity::CanUnitEverTeleport(const GameCore::Unit::Instance * pkUnit) const {
    if (pkUnit) {
        const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
            static_cast<uint>(pkUnit->GetType()));
        if (pkUnitDefinition) {
            if (pkUnitDefinition->IsMakeTradeRoute()) return true;
            if (pkUnit->IsGreatPerson()) return true;
            const auto * pkDefinition = pkUnit->GetDefinition();
            if (pkDefinition && pkDefinition->GetProperty(0x3f9140c1u)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2db8bf0
bool TeleportToCity::IsValidTeleportDestination(const GameCore::Unit::Instance * pkUnit,
    const GameCore::PlotCoord kDestination) const {
    if (!pkUnit) return false;
    if (!kDestination.IsValid()) return false;
    if (!CanUnitEverTeleport(pkUnit)) return false;
    if (!(pkUnit->GetLocation() != kDestination)) return false;
    const auto domain = pkUnit->GetDomain();

    const auto * pkCity = GameCore::City::CManager::GetCityAt(kDestination);
    const auto * pkDistrict = GameCore::City::CManager::GetDistrictAt(kDestination);
    if (!pkCity || pkCity->GetOwner() != pkUnit->GetOwner()) {
        if (!pkDistrict) return false;
        if (pkDistrict->GetOwner() != pkUnit->GetOwner() ||
            domain != GameCore::DomainTypes::DOMAIN_SEA) return false;
    }

    if (GameCore::Unit::Placement::IsValidLocation(pkUnit, kDestination, 1, nullptr,
        0x7fffffff, {}) != 1) return false;
    const auto & unitContainer = GameCore::Context::Globals::GetMap()->GetUnits();
    const auto locationLayer = pkUnit->GetLocationLayer();
    const auto & units = unitContainer.GetUnits(kDestination, locationLayer);
    const auto count = GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(pkUnit, units, false);
    if (count < GameCore::Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) return true;
    return false;
}

// Linux XP2 RVA 0x2db8ae0
SharedParameters::InstanceRef TeleportToCity::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportToCity.cpp",
        142, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2db8d90
TeleportToCity::ClassParameters * TeleportToCity::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2db8da0
const TeleportToCity::ClassParameters * TeleportToCity::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
