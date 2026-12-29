#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_CoastalRaid.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Improvements/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc5dc0
void CoastalRaid::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc5ec0
void CoastalRaid::Start(GameCore::Unit::Instance * pkUnit,
                        const GameCore::Unit::Operations::Node & kNode,
                        GameCore::Unit::Operations::StartData & kCallerData) {
    const GameCore::PlotCoord kTargetLocation =
        GetParameters(kNode.pkParameters.get())->AsLocation();
    if (!kTargetLocation.IsValid()) return;

    auto * map = GameCore::Context::Globals::EditMap();
    auto * pTargetPlot = map->EditPlot(kTargetLocation);
    const auto & kPlotUnits = map->GetUnits().GetUnits(
        kTargetLocation, pkUnit->GetLocationLayer());
    auto itr = kPlotUnits.begin();
    for (; itr != kPlotUnits.end(); ++itr) {
        auto * pCaptureUnit = GameCore::Unit::CManager::EditUnit(*itr);
        if (pCaptureUnit->IsCombat()) continue;
        if (pCaptureUnit->IsDelayedDeath()) continue;

        auto & kPlayer = GameCore::Context::Globals::GetPlayer(pCaptureUnit->GetOwner());
        if (!kPlayer.IsAtWarWith(pkUnit->GetOwner())) continue;

        if (pCaptureUnit) {
            const GameCore::PlotCoord targetLocation(pCaptureUnit->GetLocation());
            if (GameCore::Combat::Manager::TryCaptureUnit(
                    pCaptureUnit, pkUnit, targetLocation, static_cast<GameCore::UnitTypes>(-1), false,
                    GameCore::Player::CityID()) ==
                GameCore::Combat::CaptureResultTypes::CAPTURE_RESULT_CAPTURED) {
                if (static_cast<int>(GameCore::Unit::Placement::IsValidLocation(
                        pCaptureUnit, pkUnit->GetLocation(), 0, nullptr, INT32_MAX, {})) == 1) {
                    GameCore::Unit::Placement::Set(pCaptureUnit, pkUnit->GetLocation(), 2, 0);
                    GameCore::Unit::Placement::CompleteMovement(pCaptureUnit);
                }
                GameCore::Context::Globals::GetGame()->GetSignals().OnCapturedUnitCoastalRaid.Dispatch(
                    pkUnit, pCaptureUnit);
            } else if (pCaptureUnit->GetFormationClass() == static_cast<GameCore::FormationClassTypes>(1)) {
                const int iDamageToDefender = pCaptureUnit->GetMaxDamage();
                GameCore::Unit::Manager::Edit().ChangeDamage(
                    pCaptureUnit, iDamageToDefender, pkUnit->GetOwner());
                GameCore::Reporting::Event::Send(
                    0x754cbd1bu,
                    pCaptureUnit->GetComponentID(), pkUnit->GetComponentID());
            }
            goto finish;
        }
        break;
    }

    {
        const bool isGoodyHut = pTargetPlot->IsGoodyHut();
        const GameCore::ImprovementTypes eImprovement = pTargetPlot->GetImprovementType();
        GameCore::BuildingTypes eBuildingToPillage = static_cast<GameCore::BuildingTypes>(-1);
        GameCore::DistrictTypes eDistrictToPillage = static_cast<GameCore::DistrictTypes>(-1);

        if (eImprovement != static_cast<GameCore::ImprovementTypes>(-1)) {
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
            if (eBuildingToPillage != static_cast<GameCore::BuildingTypes>(-1)) {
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
                    0x45b517d6u, static_cast<uint>(GameCore::YIELD_GOLD)),
                pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
        }

        const int movementCost = GameCore::Rules::Combat::Get()
                                     .GetMinimumCoastalRaidMovement(pkUnit);
        pkUnit->ChangeMovesRemaining(GameCore::FixedPoint(-movementCost));
        GameCore::Combat::Manager::AwardPlunder(pkUnit, kTargetLocation);
        (void)GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(kTargetLocation);
        GameCore::Context::Globals::GetGame()->GetSignals().OnPillage.Dispatch(
            pkUnit, eImprovement, eBuildingToPillage, eDistrictToPillage, pTargetPlot->GetIndex());
    }

finish:
    if (!pkUnit->GetCombatModifiers().GetAdvancedCoastalRaid()) pkUnit->FinishMoves();
    kCallerData.bDelete = true;
    kCallerData.bAction = true;
}

// Linux XP2 RVA 0x2dc6550
bool CoastalRaid::CanStart(const GameCore::Unit::Instance * pkUnit,
                           const GameCore::Unit::Operations::Operation & kRequest,
                           const GameCore::Map::Plot::Instance *, bool bIsExclusionTest,
                           GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit->IsCombat()) return false;
    if (!pkUnit->GetPlot()) return false;
    if (pkUnit->GetDomain() != GameCore::DomainTypes::DOMAIN_SEA) return false;

    if (!pkUnit->GetCombatModifiers().CanConductRaid()) return false;
    if (!bIsExclusionTest) {
        const int iPillageMoveCost = GameCore::Rules::Combat::Get()
                                         .GetMinimumCoastalRaidMovement(pkUnit);
        if (pkUnit->GetMovesRemaining() < pkUnit->GetMaxMoves() &&
            pkUnit->GetMovesRemaining() < iPillageMoveCost) {
            if (pkResults) {
                auto szString = Localization::Lookup(
                    "LOC_HUD_UNIT_ACTION_PILLAGE_REQUIRES_MOVEMENT");
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
            }
            return false;
        }

        const GameCore::PlotCoord kLocation(pkUnit->GetLocation());
        const GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
        GameCore::PlotCoord kTargetLocation;
        if (kRequest.pkParameters) {
            kTargetLocation = GetParameters(kRequest.pkParameters.get())->AsLocation();
        }
        auto & attackingPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
        if (!kTargetLocation.IsValid()) {
            if (pkResults) {
                using PlotResultArray = ::Types::Vector<unsigned int,
                    ::Types::LinearAlloc::DefaultInline<unsigned int, 8u, 51u, 0u>>;
                PlotResultArray aStrikePlots;
                for (int dir = 0; dir < 6; ++dir) {
                    const auto * neighborPlot = GameCore::Context::Globals::GetMap()->GetAdjacentPlot(
                        kLocation, static_cast<GameCore::DirectionTypes>(dir));
                    if (neighborPlot) {
                        if (neighborPlot->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
                            if (neighborPlot->GetOwner() != ePlayer) {
                                if (attackingPlayer.IsAtWarWith(neighborPlot->GetOwner())) {
                                    if (CanRaidPlot(pkUnit, neighborPlot))
                                        aStrikePlots.push_back(neighborPlot->GetIndex());
                                }
                            }
                        } else if (CanRaidPlot(pkUnit, neighborPlot)) {
                            aStrikePlots.push_back(neighborPlot->GetIndex());
                        }
                    }
                }
                if (aStrikePlots.size() != 0) {
                    pkResults->SetVariant(0x7341ab55u, &aStrikePlots.front(), aStrikePlots.size());
                    return aStrikePlots.size() != 0;
                }
            }
        } else {
            const auto * targetPlot = GameCore::Context::Globals::GetMap()->GetPlot(kTargetLocation);
            if (targetPlot->GetOwner() == ePlayer) return false;
            if (!targetPlot->IsAdjacent(pkUnit->GetPlot())) return false;
            return CanRaidPlot(pkUnit, targetPlot);
        }
    } else {
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dc5df0
CoastalRaid * CoastalRaid::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_UNIT_OPERATIONS("XP2_Unit_Operations_CoastalRaid.cpp"),
        42, 51, 0) CoastalRaid();
}

// Linux XP2 RVA 0x2dc5e60
UnitOperationTypes CoastalRaid::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc5e90
CoastalRaid::CoastalRaid() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP2
