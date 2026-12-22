#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "FixedPointT.inl"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Barbarian/Manager.inl"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/District/Instance.inl"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "Types/Vector.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9a070
void CoastalRaid::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9a0a0
CoastalRaid * CoastalRaid::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.cpp",
        41, 51, 0) CoastalRaid();
}

// Linux XP2 RVA 0x2d9a0e0
UnitOperationTypes CoastalRaid::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9a110
CoastalRaid::CoastalRaid() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9a140
void CoastalRaid::Start(GameCore::Unit::Instance * pkUnit,
                        const GameCore::Unit::Operations::Node & kNode,
                        GameCore::Unit::Operations::StartData & kCallerData) {
    const GameCore::PlotCoord & kTargetLocation =
        GetParameters(kNode.pkParameters.get())->AsLocation();
    if (!kTargetLocation.IsValid()) return;

    auto * pkMap = GameCore::Context::Globals::EditMap();
    auto * pTargetPlot = pkMap->EditPlot(kTargetLocation);
    const auto & kPlotUnits = pkMap->GetUnits().GetUnits(
        kTargetLocation, pkUnit->GetLocationLayer());
    auto itr = kPlotUnits.begin();
    for (; itr != kPlotUnits.end(); ++itr) {
        auto * pCaptureUnit = GameCore::Unit::CManager::EditUnit(*itr);
        if (pCaptureUnit->IsCombat()) continue;
        if (pCaptureUnit->IsDelayedDeath()) continue;

        auto & kPlayer = GameCore::Context::Globals::GetPlayer(pCaptureUnit->GetOwner());
        if (!kPlayer.IsAtWarWith(pkUnit->GetOwner())) continue;

        if (pCaptureUnit) {
            if (GameCore::Combat::Manager::TryCaptureUnit(
                    pCaptureUnit, pkUnit, pCaptureUnit->GetLocation(), GameCore::UnitTypes{-1}, false,
                    GameCore::Player::CityID()) ==
                GameCore::Combat::CaptureResultTypes::CAPTURE_RESULT_CAPTURED) {
                if (GameCore::Unit::Placement::IsValidLocation(
                        pCaptureUnit, pkUnit->GetLocation(), 0, nullptr, INT32_MAX, {}) == 1) {
                    GameCore::Unit::Placement::Set(pCaptureUnit, pkUnit->GetLocation(), 2, 0);
                    GameCore::Unit::Placement::CompleteMovement(pCaptureUnit);
                }
                GameCore::Context::Globals::GetGame()->GetSignals().OnCapturedUnitCoastalRaid.Dispatch(
                    pkUnit, pCaptureUnit);
            } else if (pCaptureUnit->GetFormationClass() == GameCore::FormationClassTypes{1}) {
                const int iDamageToDefender = pCaptureUnit->GetMaxDamage();
                GameCore::Unit::Manager::Edit().ChangeDamage(
                    pCaptureUnit, iDamageToDefender, pkUnit->GetOwner());
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(0x754cbd1bu),
                    pCaptureUnit->GetComponentID(), pkUnit->GetComponentID());
            }
            goto finish;
        }
        break;
    }

    {
        const bool isGoodyHut = pTargetPlot->IsGoodyHut();
        const GameCore::ImprovementTypes eImprovement = pTargetPlot->GetImprovementType();
        GameCore::BuildingTypes eBuildingToPillage{-1};
        GameCore::DistrictTypes eDistrictToPillage{-1};

        if (eImprovement != GameCore::ImprovementTypes{-1}) {
            if (pTargetPlot->IsImprovementPillaged()) goto finish;

            if (GameCore::Barbarian::Manager::Get().GetClansManager().IsActive() &&
                eImprovement == GameCore::Context::Globals::GetMap()
                                   ->GetImprovementBuilder().GetBarbarianCampImprovement()) {
                GameCore::Barbarian::Manager::Edit().EditClansManager().ClearCamp(
                    kTargetLocation, pkUnit->GetOwner(), pkUnit);
            } else if (GameCore::Rules::Improvements::Get().UnitActivateImprovement(
                           pkUnit, pTargetPlot)) {
                goto pillageComplete;
            } else {
                GameCore::Map::EditInstance().GetImprovementBuilder()
                    .SetImprovementPillaged(pTargetPlot, true, pkUnit->GetOwner());
            }
        } else {
            const auto * pkDistrict = GameCore::City::CManager::GetDistrictAt(kTargetLocation);
            if (!pkDistrict || pkDistrict->IsDefensible()) goto finish;

            auto * pkDistrictEdit = GameCore::City::CManager::EditDistrictAt(pTargetPlot->GetLocation());
            if (!pkDistrictEdit) goto finish;
            eBuildingToPillage = pkDistrictEdit->GetFirstPillagableBuilding();
            if (eBuildingToPillage != GameCore::BuildingTypes{-1}) {
                pkDistrictEdit->EditCity()->EditBuildings().SetPillaged(
                    eBuildingToPillage, true, false, pkUnit->GetOwner());
            } else {
                if (!pkDistrictEdit->IsComplete() || pkDistrictEdit->IsPillaged() ||
                    pkDistrictEdit->GetDefinition()->IsInternalOnly()) goto finish;
                eDistrictToPillage = pkDistrictEdit->GetType();
                pkDistrictEdit->EditCity()->EditDistricts().SetPillaged(
                    eDistrictToPillage, pkDistrictEdit->GetLocation(), true, pkUnit->GetOwner(),
                    GameCore::CityTransferTypes::NO_TRANSFER_TYPE);
            }
        }

pillageComplete:
        auto & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
        if (!isGoodyHut) kPlayer.EditStats().ChangeNumPillagedTiles(1);

        const int iRaidBonus = pkUnit->GetCombatModifiers().GetRaidBonus();
        const int iPillageMoveCost = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iRaidBonus);
        if (iPillageMoveCost > 0) {
            auto & kTreasury = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).EditTreasury();
            kTreasury.ChangeGoldBalance(GameCore::FixedPoint(iPillageMoveCost));

            auto szString = Localization::Lookup("LOC_KILL_GOLD");
            szString << iPillageMoveCost;
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(
                    0x45b517d6u, static_cast<unsigned int>(GameCore::YIELD_GOLD)),
                pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
        }

        const bool advancedPillaging = pkUnit->GetCombatModifiers().GetAdvancedPillaging();
        const auto * parameters = GameCore::Context::Globals::GetParameters();
        int iMovementCost = advancedPillaging ? parameters->PILLAGE_ADVANCED_MOVEMENT_COST()
                                              : parameters->PILLAGE_MOVEMENT_COST();
        iMovementCost = -iMovementCost;
        pkUnit->ChangeMovesRemaining(GameCore::FixedPoint(iMovementCost));
        GameCore::Combat::Manager::AwardPlunder(pkUnit, kTargetLocation);
        (void)GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(kTargetLocation);
        GameCore::Context::Globals::GetGame()->GetSignals().OnPillage.Dispatch(
            pkUnit, eImprovement, eBuildingToPillage, eDistrictToPillage, pTargetPlot->GetIndex());
    }

finish:
    pkUnit->FinishMoves();
    kCallerData.bDelete = true;
    kCallerData.bAction = true;
}

// Linux XP2 RVA 0x2d9a7c0
bool CoastalRaid::CanStart(
    const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation & kRequest,
    const GameCore::Map::Plot::Instance *, bool bIsExclusionTest,
    GameCore::Unit::Operations::ResultsType * pkResults) const {
    bool bCanStart = false;
    if (pkUnit->IsCombat() && pkUnit->GetPlot() &&
        pkUnit->GetDomain() == GameCore::DomainTypes{0}) {
        bCanStart = pkUnit->GetCombatModifiers().CanConductRaid();
        if (!bCanStart) return bCanStart;
        if (!bIsExclusionTest) {
            const bool advancedPillaging = pkUnit->GetCombatModifiers().GetAdvancedPillaging();
            const auto * parameters = GameCore::Context::Globals::GetParameters();
            int iPillageMoveCost = advancedPillaging
                ? parameters->PILLAGE_ADVANCED_MOVEMENT_COST()
                : parameters->PILLAGE_MOVEMENT_COST();
            if (pkUnit->GetMovesRemaining() < pkUnit->GetMaxMoves() &&
                pkUnit->GetMovesRemaining() < iPillageMoveCost) {
                if (pkResults) {
                    auto szString = Localization::Lookup(
                        "LOC_HUD_UNIT_ACTION_PILLAGE_REQUIRES_MOVEMENT");
                    GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                bCanStart = false;
                return bCanStart;
            }
        }

        const auto * pkMap = GameCore::Context::Globals::GetMap();
        const GameCore::PlotCoord kLocation(pkUnit->GetLocation());
        GameCore::PlotCoord kTargetLocation;
        if (kRequest.pkParameters) {
            kTargetLocation = GetParameters(kRequest.pkParameters.get())->AsLocation();
        }
        const auto ePlayer = pkUnit->GetOwner();
        auto & attackingPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
        if (kTargetLocation.IsValid()) {
            const auto * targetPlot = pkMap->GetPlot(kTargetLocation);
            if (targetPlot->GetOwner() == ePlayer) {
                bCanStart = false;
                return bCanStart;
            }
            if (!targetPlot->IsAdjacent(pkUnit->GetPlot())) {
                bCanStart = false;
                return bCanStart;
            }
            bCanStart = CanRaidPlot(pkUnit, targetPlot);
            return bCanStart;
        }

        bCanStart = false;
        if (!pkResults) return bCanStart;
        using PlotResultArray = ::Types::Vector<unsigned int,
            ::Types::LinearAlloc::DefaultInline<unsigned int, 8u, 51u, 0u>>;
        PlotResultArray aStrikePlots;
        for (int dir = 0; dir < 6; ++dir) {
            const auto * neighborPlot = pkMap->GetAdjacentPlot(
                kLocation, static_cast<GameCore::DirectionTypes>(dir));
            if (!neighborPlot) continue;
            if (neighborPlot->GetOwner() == GameCore::PlayerTypes{-1}) {
                if (CanRaidPlot(pkUnit, neighborPlot))
                    aStrikePlots.push_back(neighborPlot->GetIndex());
                continue;
            }
            if (neighborPlot->GetOwner() == ePlayer) continue;
            if (!attackingPlayer.IsAtWarWith(neighborPlot->GetOwner())) continue;
            if (CanRaidPlot(pkUnit, neighborPlot))
                aStrikePlots.push_back(neighborPlot->GetIndex());
        }
        bCanStart = aStrikePlots.size() != 0;
        if (bCanStart) {
            pkResults->SetVariant(0x7341ab55u, &aStrikePlots.front(), aStrikePlots.size());
            bCanStart = aStrikePlots.size() != 0;
        }
        return bCanStart;
    }
    return bCanStart;
}

// Linux XP2 RVA 0x2d9ab50
bool CoastalRaid::CanRaidPlot(const GameCore::Unit::Instance * pkUnit,
                              const GameCore::Map::Plot::Instance * pkPlot) {
    bool bCanRaidPlot = false;
    if (!pkPlot || !pkUnit->GetPlot() || pkPlot->IsWater() || pkPlot->IsImpassable() ||
        !pkUnit->GetPlot()->IsWater() || !pkUnit->GetPlot()->IsAdjacentToLand())
        return bCanRaidPlot;

    const auto * pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::PlotCoord & kLocation = pkPlot->GetLocation();
    auto & attackingPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto * pkDistrict = GameCore::City::CManager::GetDistrictAt(kLocation);
    if (pkDistrict && pkDistrict->IsDefensible()) return bCanRaidPlot;

    const auto & kPlotUnits = pkMap->GetUnits().GetUnits(
        pkPlot->GetLocation(), pkUnit->GetLocationLayer());
    bool bPlotHasCapturableUnit = false;
    auto itr = kPlotUnits.begin();
    for (; itr != kPlotUnits.end(); ++itr) {
        const auto * pkLoopUnit = GameCore::Unit::CManager::GetUnit(*itr);
        if (!pkLoopUnit) continue;
        if (!attackingPlayer.IsAtWarWith(pkLoopUnit->GetOwner())) return bCanRaidPlot;
        if (pkLoopUnit->IsCombat()) return bCanRaidPlot;
        if (pkLoopUnit->GetReligion().GetReligiousStrength() == 0)
            bPlotHasCapturableUnit = true;
    }
    if (bPlotHasCapturableUnit) {
        bCanRaidPlot = true;
    } else {
        const auto eImprovement = pkPlot->GetImprovementType();
        if (eImprovement != GameCore::ImprovementTypes{-1}) {
            if (pkPlot->IsImprovementPillaged()) return bCanRaidPlot;
            if (pkPlot->GetImprovementOwner() == pkUnit->GetOwner()) return bCanRaidPlot;
            bCanRaidPlot = true;
            if (pkPlot->GetOwner() != GameCore::PlayerTypes{-1}) {
                if (!attackingPlayer.IsAtWarWith(pkPlot->GetOwner()))
                    bCanRaidPlot = false;
            }
        } else if (pkDistrict) {
            if (pkDistrict->GetOwner() != GameCore::PlayerTypes{-1} &&
                !attackingPlayer.IsAtWarWith(pkDistrict->GetOwner())) return bCanRaidPlot;
            if (pkDistrict->IsDefensible()) return bCanRaidPlot;
            if (pkDistrict->IsPillaged()) return bCanRaidPlot;
            if (!pkDistrict->IsComplete()) return bCanRaidPlot;
            const auto & kDistrictDefinitions = GameCore::Definitions::GetDistrictDefinitions();
            if (kDistrictDefinitions.At(
                    static_cast<unsigned int>(pkDistrict->GetType()))->IsInternalOnly()) {
                bCanRaidPlot = false;
            } else {
                bCanRaidPlot = true;
            }
        }
    }
    return bCanRaidPlot;
}

// Linux XP2 RVA 0x2d9ade0
SharedParameters::InstanceRef CoastalRaid::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.cpp",
        446, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d9ae70
bool CoastalRaid::MakeRequest(PlotCoord location, Request * pkRequest) {
    const auto *handler = static_cast<const CoastalRaid *>(Manager::Get().GetHandlerFromHash(Types::COASTAL_RAID));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(location);
    return true;
}

// Linux XP2 RVA 0x2d9b060
CoastalRaid::ClassParameters * CoastalRaid::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d9b070
const CoastalRaid::ClassParameters * CoastalRaid::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
