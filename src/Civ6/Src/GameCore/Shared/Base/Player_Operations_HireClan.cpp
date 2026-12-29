#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Operations_HireClan.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x26a50a0
void HireClan::Start() {
    const int iPlot = m_kParameters.GetVariant(0xd893a64u);
    const auto * pkPlot = Context::Globals::GetMap()->GetPlot(iPlot);
    const PlotCoord kOperationLocation = pkPlot->GetLocation();
    auto & kManager = Barbarian::Manager::Edit();
    auto * pkTribe = kManager.GetTribeByCampLocation(kOperationLocation);
    if (!pkTribe) return;
    const auto eUnitType = kManager.GetClansManager().SelectBestTribeHireUnit(*pkTribe);
    if (eUnitType == static_cast<UnitTypes>(-1)) return;

    const auto * pkUnitDefinition = Definitions::GetUnitDefinitions().At(
        static_cast<uint32_t>(eUnitType));
    if (!pkUnitDefinition) return;

    auto & kPlayer = Context::Globals::EditPlayer(m_ePlayer);
    Unit::InitializationParameters kParameters;
    kParameters.m_eUnitTypeHash = pkUnitDefinition->GetTypeHash();
    auto * pkUnit = kPlayer.EditUnits().Create(kParameters);
    if (!pkUnit) return;

    const auto * pkSpawnPlot = FindSpawnPlot(*pkTribe, pkUnit);
    PlotCoord kSpawnLocation;
    if (Unit::Placement::IsValidLocation(pkUnit, pkSpawnPlot->GetLocation(), 16,
            &kSpawnLocation, 0x7fffffff, {})) {
        Unit::Placement::Set(pkUnit, kSpawnLocation, 1, 0);
    }

    Unit::Manager::Edit().RestoreMovement(pkUnit->EditFormation());

    const int iCost = kManager.GetClansManager().GetHireClanGoldCost(
        pkTribe->GetTribeIndex(), m_ePlayer, eUnitType);
    if (iCost > 0) {
        kPlayer.EditTreasury().ChangeGoldBalance(FixedPointT<8>(-iCost));
    }

    const int iConversionPointChange = kManager.GetClansManager().GetOperationConversionPointChange(
        *pkTribe, m_eOperationType);
    if (iConversionPointChange) pkTribe->ChangeConversionPoints(iConversionPointChange);

    const int iCurrentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    pkTribe->EditDynamicProperties().SetVariant(0x5e92bc93u, iCurrentTurn);
    pkTribe->EditStats(m_ePlayer).m_iHireCount += 1;
    pkTribe->EditStats(m_ePlayer).m_iLastTurnHired = iCurrentTurn;
    pkTribe->EditStats(m_ePlayer).AddHiredUnit(eUnitType);

    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeHired.Dispatch(
        pkTribe, m_ePlayer, eUnitType);
    Reporting::Event::Send(0xca77a9e6u, kOperationLocation,
        pkTribe->GetTribeIndex(), static_cast<int>(m_ePlayer));
}

BaseHandler * HireClan::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Player_Operations_HireClan.cpp"),
        305, 51, 0) HireClan();
}

// Linux XP2 RVA 0x26a4dc0
HireClan::HireClan() {
    m_eOperationType = Types::TypeHash::HIRE_CLAN;
}

// Linux XP2 RVA 0x26a4de0
bool HireClan::CanStart(bool bIsExclusionTest, ResultsType * pkResults) const {
    if (!Barbarian::Manager::Get().GetClansManager().IsActive()) return false;

    int iPlotIndex = m_kParameters.GetVariant(0xd893a64u);
    const Map::Instance * pkMap = Context::Globals::GetMap();
    const Map::Plot::Instance * const pkPlot = pkMap->GetPlot(iPlotIndex);
    if (!pkPlot) return false;

    auto * pkTribe = Barbarian::Manager::Edit().GetTribeByCampLocation(pkPlot->GetLocation());
    if (!pkTribe) return false;

    if (pkResults) {
        const Localization::String text = GetOperationHelpText(*pkTribe);
        Reporting::AddString(*pkResults, 0xa3540d8du, text);
    }

    const Definition::BarbarianTribe * const pkTribeInfo =
        Definitions::GetBarbarianTribeDefinitions().At(
            static_cast<uint32_t>(pkTribe->GetTribeType()));
    if (!pkTribeInfo) return false;

    auto & kBarbarianManager = Barbarian::Manager::Edit();
    int iInterval = Barbarian::Manager::Get().GetClansManager().GetOperationInterval(
        *pkTribe, m_eOperationType);
    if (iInterval > 0) {
        int iLastTurnHired = pkTribe->GetStats(m_ePlayer).m_iLastTurnHired;
        if (iLastTurnHired >= 0) {
            int iTurnsSinceLastHire = Context::Globals::GetGame()->GetCurrentGameTurn()
                - iLastTurnHired;
            if (iTurnsSinceLastHire < iInterval) {
                if (pkResults) {
                    Localization::String text("LOC_UNITCOMMAND_FAILURE_CLANS_RECENTLY_HIRED");
                    text << (iInterval - iTurnsSinceLastHire);
                    Reporting::AddString(*pkResults, 0x87150719u, text);
                }
                return bIsExclusionTest;
            }
        }
    }

    const UnitTypes eUnitToHire = kBarbarianManager.GetClansManager().SelectBestTribeHireUnit(
        *pkTribe);
    if (eUnitToHire == static_cast<UnitTypes>(-1)) return false;

    int iGoldCost = kBarbarianManager.GetClansManager().GetHireClanGoldCost(
        pkTribe->GetTribeIndex(), m_ePlayer, eUnitToHire);
    if (iGoldCost < 0) return false;
    if (iGoldCost == 0) return true;

    const auto & kPlayer = Context::Globals::GetPlayer(m_ePlayer);
    if (kPlayer.GetTreasury().GetGoldBalance() < FixedPointT<8>(iGoldCost)) {
        if (pkResults) {
            Localization::String text("LOC_OPERATION_FAILURE_NOT_ENOUGH_GOLD");
            text << iGoldCost;
            Reporting::AddString(*pkResults, 0x87150719u, text);
        }
        return bIsExclusionTest;
    }
    return true;
}

// Linux XP2 RVA 0x26a5390
const Map::Plot::Instance * HireClan::FindSpawnPlot(
    const Barbarian::Instance & kTribe, Unit::Instance * pkUnit) const {
    const auto * pkContextMap = Context::Globals::GetMap();
    const auto * pkCampPlot = pkContextMap->GetPlot(kTribe.GetCampLocation());
    if (!pkCampPlot) return nullptr;

    auto * pkCity = Context::Globals::GetPlayer(m_ePlayer).GetCities().FindClosest(
        pkCampPlot, true, m_ePlayer);
    const auto eCampImprovement = Context::Globals::GetMap()->GetImprovementBuilder()
        .GetBarbarianCampImprovement();
    const auto & kMap = Map::Get();
    const auto * pkBestPlot = kMap.GetPlot(pkCity->GetLocation());
    int iBestDistance = 0x7fffffff;

    for (int i = 0; i < City::CityHexspace::GetNumPlots(); ++i) {
        const auto * pkCandidate = City::CityHexspace::GetPlotFromCityIndex(pkCity, i);
        if (!pkCandidate) continue;
        if (pkCandidate->GetOwner() != m_ePlayer) continue;
        if (pkCandidate->GetUnitCount() > 0) continue;
        if (pkCandidate->IsImpassable()) continue;
        if (pkCandidate->IsMountain()) continue;
        if (pkCandidate->GetImprovementType() == eCampImprovement) continue;
        if (pkUnit && !Unit::Placement::IsValidLocation(
                pkUnit, pkCandidate->GetLocation(), 0, nullptr, 0x7fffffff, {})) continue;

        const int iDistance = kMap.GetPlotDistance(
            pkCandidate->GetLocation(), kTribe.GetCampLocation());
        if (iDistance < iBestDistance) {
            iBestDistance = iDistance;
            pkBestPlot = pkCandidate;
        }
    }
    return pkBestPlot;
}

// Linux XP2 RVA 0x26a55d0
bool HireClan::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}

// Linux XP2 RVA 0x26a5620
Localization::String HireClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
    const Barbarian::ClansManager & clans = Barbarian::Manager::Get().GetClansManager();
    const GameCore::UnitTypes eUnit = clans.SelectBestTribeHireUnit(kTribe);
    const int iCost = clans.GetHireClanGoldCost(kTribe.GetTribeIndex(), m_ePlayer, eUnit);
    const int iInterval = clans.GetOperationInterval(kTribe, m_eOperationType);
    const int iPoints = clans.GetOperationConversionPointChange(kTribe, m_eOperationType);
    Localization::String text("LOC_UNITCOMMAND_TREAT_WITH_CLAN_HIRE_HELP");
    text << iCost;
    text << std::abs(iPoints);
    text << iInterval;
    if (eUnit != GameCore::UnitTypes(-1)) {
        if (const auto * pkDefinition = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit))) {
            text << pkDefinition->GetName();
            if (const Map::Plot::Instance * pkPlot = FindSpawnPlot(kTribe, nullptr)) {
                if (const City::Instance * pkCity = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity()))
                    text << pkCity->GetName();
            }
        }
    }
    return text;
}

// Linux XP2 RVA 0x26a5780
bool HireClan::Write(::Serialization::OStream & saveTo) const {
    return true;
}

// Linux XP2 RVA 0x26a5790
bool HireClan::Read(::Serialization::IStream & loadFrom) {
    return true;
}

} // namespace GameCore::Player::Operations
