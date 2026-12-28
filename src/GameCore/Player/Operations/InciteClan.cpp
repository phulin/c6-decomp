#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Player/Operations/InciteClan.hpp"
#include "GameCore/Player/Operations/InciteClanDirectives.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "FixedPointT.inl"
#include "GameCore/Message/Signal.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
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
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Player_Operations_InciteClan.cpp",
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
