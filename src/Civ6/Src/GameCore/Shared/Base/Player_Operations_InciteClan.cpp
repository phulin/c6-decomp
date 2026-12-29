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
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Player/Operations/InciteClan.cpp.h"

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

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

BaseHandler * InciteClan::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Player_Operations_InciteClan.cpp"),
        265, 51, 0) InciteClan();
}

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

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

} // namespace GameCore::Player::Operations
