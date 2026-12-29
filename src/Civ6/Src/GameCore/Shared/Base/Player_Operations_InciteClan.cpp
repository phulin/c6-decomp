#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Operations_InciteClan.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x26a5980
bool InciteClan::CanStart(bool bIsExclusionTest, ResultsType * pkResults) const {
    if (!Barbarian::Manager::Get().GetClansManager().IsActive()) return false;

    const int iPlot = m_kParameters.GetVariant(0xd893a64u);
    const auto * pkMap = Context::Globals::GetMap();
    const auto * pkPlot = pkMap->GetPlot(iPlot);
    if (!pkPlot) return false;

    auto * pkTribe = Barbarian::Manager::Edit().GetTribeByCampLocation(pkPlot->GetLocation());
    if (!pkTribe) return false;

    auto & kManager = Barbarian::Manager::Get();
    const PlayerTypes eAgainstPlayer = GetAgainstPlayer(*pkTribe);
    if (pkResults) {
        const Localization::String text = GetOperationHelpText(*pkTribe, eAgainstPlayer);
        Reporting::AddString(*pkResults, 0xa3540d8du, text);
    }

    const int iInterval = Barbarian::Manager::Get().GetClansManager().GetOperationInterval(
        *pkTribe, m_eOperationType);
    if (iInterval > 0) {
        const int iLastTurn = pkTribe->GetStats(m_ePlayer).m_iLastTurnIncited;
        if (iLastTurn >= 0) {
            const int iTurnsSinceLast = Context::Globals::GetGame()->GetCurrentGameTurn() - iLastTurn;
            if (iTurnsSinceLast < iInterval) {
                if (pkResults) {
                    Localization::String text("LOC_UNITCOMMAND_FAILURE_CLANS_RECENTLY_INCITED");
                    text << (iInterval - iTurnsSinceLast);
                    Reporting::AddString(*pkResults, 0x87150719u, text);
                }
                return bIsExclusionTest;
            }
        }
    }

    if (eAgainstPlayer != static_cast<PlayerTypes>(-1)) {
        int iGoldCost = kManager.GetClansManager().GetInciteClanGoldCost(
            pkTribe->GetTribeIndex(), m_ePlayer, eAgainstPlayer);
        if (iGoldCost < 0) return false;
        if (iGoldCost > 0) {
            const auto & kPlayer = Context::Globals::GetPlayer(m_ePlayer);
            if (kPlayer.GetTreasury().GetGoldBalance() < FixedPointT<8>(iGoldCost)) {
                if (pkResults) {
                    Localization::String text("LOC_OPERATION_FAILURE_NOT_ENOUGH_GOLD");
                    text << iGoldCost;
                    Reporting::AddString(*pkResults, 0x87150719u, text);
                }
                return bIsExclusionTest;
            }
        }
    } else {
        const auto & kAvailableTargets = pkTribe->GetAvailableInciteTargetsForPlayer(m_ePlayer);
        if (kAvailableTargets.size() == 0) {
            if (pkResults) {
                Localization::String text("LOC_OPERATION_FAILURE_HAS_NOT_MET_INCITE_TARGET");
                Reporting::AddString(*pkResults, 0x87150719u, text);
            }
            return bIsExclusionTest;
        }
    }
    return true;
}

BaseHandler * InciteClan::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Player_Operations_InciteClan.cpp"),
        265, 51, 0) InciteClan();
}

Localization::String InciteClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const {
    const Barbarian::ClansManager & clans = Barbarian::Manager::Get().GetClansManager();
    const int iInterval = clans.GetOperationInterval(kTribe, m_eOperationType);
    const int iPoints = std::abs(clans.GetOperationConversionPointChange(kTribe, m_eOperationType));
    if (eAgainstPlayer != GameCore::PlayerTypes(-1)) {
        const int iCost = clans.GetInciteClanGoldCost(kTribe.GetTribeIndex(), m_ePlayer, eAgainstPlayer);
        const auto & kPlayer = Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(eAgainstPlayer));
        Localization::String text("LOC_UNITCOMMAND_TREAT_WITH_CLAN_INCITE_HELP");
        text << iCost;
        text << iPoints;
        text << iInterval;
        text << kPlayer.GetCivilizationShortDescription();
        return text;
    } else {
        Localization::String text("LOC_UNITCOMMAND_TREAT_WITH_CLAN_INCITE_HELP_GENERIC");
        text << iPoints;
        text << iInterval;
        return text;
    }
}

// Linux XP2 RVA 0x26a5960
InciteClan::InciteClan() {
    m_eOperationType = Types::TypeHash::INCITE_CLAN;
}

// Linux XP2 RVA 0x26a5cc0
PlayerTypes InciteClan::GetAgainstPlayer(const Barbarian::Instance & kTribe) const {
    const auto *const pkOtherPlayerParam = m_kParameters.FindVariant(0xba2f6c9fu);
    if (pkOtherPlayerParam) {
        return static_cast<PlayerTypes>(static_cast<int>(*pkOtherPlayerParam));
    } else {
        InciteClanDirectives eDirective = InciteClanDirectives::NO_DIRECTIVE;
        const auto *const pkFlagParam = m_kParameters.FindVariant(0xc65a8ea6u);
        if (pkFlagParam) {
            eDirective = static_cast<InciteClanDirectives>(static_cast<int>(*pkFlagParam));
        }

        const auto & kPlayer = Context::Globals::GetPlayer(m_ePlayer);
        bool bAutoTarget = eDirective == InciteClanDirectives::AUTO_TARGET || kPlayer.IsAI();
        if (bAutoTarget) return kTribe.SelectInciteTarget(m_ePlayer);
    }
    return static_cast<PlayerTypes>(-1);
}

// Linux XP2 RVA 0x26a5d60
void InciteClan::Start() {
    const int iPlot = m_kParameters.GetVariant(0xd893a64u);
    const auto * pkPlot = Context::Globals::GetMap()->GetPlot(iPlot);
    const PlotCoord kLocation = pkPlot->GetLocation();
    auto & kManager = Barbarian::Manager::Edit();
    auto * pkTribe = kManager.GetTribeByCampLocation(kLocation);
    if (!pkTribe) return;

    const PlayerTypes eAgainstPlayer = GetAgainstPlayer(*pkTribe);
    if (eAgainstPlayer == static_cast<PlayerTypes>(-1)) return;

    pkTribe->SetRampageTarget(eAgainstPlayer);
    auto & kPlayer = Context::Globals::EditPlayer(m_ePlayer);
    const int iCost = kManager.GetClansManager().GetInciteClanGoldCost(
        pkTribe->GetTribeIndex(), m_ePlayer, eAgainstPlayer);
    kPlayer.EditTreasury().ChangeGoldBalance(FixedPointT<8>(-iCost));

    const int iConversionPoints = kManager.GetClansManager().GetOperationConversionPointChange(
        *pkTribe, m_eOperationType);
    if (iConversionPoints) pkTribe->ChangeConversionPoints(iConversionPoints);

    const int iCurrentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    auto & kProperties = pkTribe->EditDynamicProperties();
    kProperties.SetVariant(0x7aecdbb9u, iCurrentTurn);
    kProperties.SetVariant(0x7597d9a4u, static_cast<int>(kPlayer.GetID()));
    kProperties.SetVariant(0x0b1365e2u, static_cast<int>(eAgainstPlayer));
    ++pkTribe->EditStats(m_ePlayer).m_iInciteCount;
    pkTribe->EditStats(m_ePlayer).m_iLastTurnIncited = iCurrentTurn;

    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeIncited.Dispatch(
        pkTribe, m_ePlayer, eAgainstPlayer);
    Reporting::Event::Send(0xeb93226eu, kLocation,
        pkTribe->GetTribeIndex(), static_cast<int>(m_ePlayer), static_cast<int>(eAgainstPlayer));
}

// Linux XP2 RVA 0x26a5f70
bool InciteClan::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}

// Linux XP2 RVA 0x26a60e0
bool InciteClan::Write(::Serialization::OStream & saveTo) const {
    return true;
}

// Linux XP2 RVA 0x26a60f0
bool InciteClan::Read(::Serialization::IStream & loadFrom) {
    return true;
}

} // namespace GameCore::Player::Operations
