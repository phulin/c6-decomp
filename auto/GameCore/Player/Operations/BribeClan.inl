#pragma once
#include "GameCore/Player/Operations/BribeClan.hpp"
#include "FixedPointT.inl"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Player::Operations {
inline BaseHandler * BribeClan::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Player_Operations_BribeClan.cpp",
        201, 51, 0) BribeClan();
}
}
namespace GameCore::Player::Operations {
inline BribeClan::BribeClan() {
    m_eOperationType = Types::TypeHash::BRIBE_CLAN;
}
}
namespace GameCore::Player::Operations {
inline bool BribeClan::CanStart(bool bIsExclusionTest, ResultsType * pkResults) const {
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
        int iLastTurnBribed = pkTribe->GetStats(m_ePlayer).m_iLastTurnBribed;
        if (iLastTurnBribed >= 0) {
            int iTurnsSinceLastBribe = Context::Globals::GetGame()->GetCurrentGameTurn()
                - iLastTurnBribed;
            if (iTurnsSinceLastBribe < iInterval) {
                if (pkResults) {
                    Localization::String text("LOC_UNITCOMMAND_FAILURE_CLANS_ACTIVE_BRIBE");
                    text << (iInterval - iTurnsSinceLastBribe);
                    Reporting::AddString(*pkResults, 0x87150719u, text);
                }
                return bIsExclusionTest;
            }
        }
    }

    int iGoldCost = kBarbarianManager.GetClansManager().GetBribeClanGoldCost(
        pkTribe->GetTribeIndex(), m_ePlayer);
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
}
namespace GameCore::Player::Operations {
inline void BribeClan::Start() {
    const int iPlot = m_kParameters.GetVariant(0xd893a64u);
    const auto * pkPlot = Context::Globals::GetMap()->GetPlot(iPlot);
    const PlotCoord kLocation = pkPlot->GetLocation();
    auto & kManager = Barbarian::Manager::Edit();
    auto * pkTribe = kManager.GetTribeByCampLocation(kLocation);
    if (!pkTribe) return;

    auto & kPlayer = Context::Globals::EditPlayer(m_ePlayer);
    const int iCost = kManager.GetClansManager().GetBribeClanGoldCost(pkTribe->GetTribeIndex(), m_ePlayer);
    kPlayer.EditTreasury().ChangeGoldBalance(FixedPointT<8>(-iCost));

    const int iInterval = kManager.GetClansManager().GetOperationInterval(*pkTribe, m_eOperationType);
    pkTribe->ChangePlayerBribeTurnsRemaining(m_ePlayer, iInterval);
    const int iConversionPoints = kManager.GetClansManager().GetOperationConversionPointChange(*pkTribe, m_eOperationType);
    if (iConversionPoints) pkTribe->ChangeConversionPoints(iConversionPoints);
    pkTribe->ExpelTribeUnitsFromPlayerTerritory(m_ePlayer);

    const int iCurrentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    pkTribe->EditDynamicProperties().SetVariant(0xe6087ac, iCurrentTurn);
    pkTribe->EditStats(m_ePlayer).m_iLastTurnBribed = iCurrentTurn;
    ++pkTribe->EditStats(m_ePlayer).m_iBribeCount;

    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeBribed.Dispatch(pkTribe, m_ePlayer);
    Reporting::Event::Send(0x15f5c7c2u, kLocation,
        pkTribe->GetTribeIndex(), static_cast<int>(m_ePlayer));
}
}
namespace GameCore::Player::Operations {
inline bool BribeClan::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool BribeClan::Write(::Serialization::OStream & saveTo) const {
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool BribeClan::Read(::Serialization::IStream & loadFrom) {
    return true;
}
}
namespace GameCore::Player::Operations {
inline Localization::String BribeClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
    const Barbarian::ClansManager & clans = Barbarian::Manager::Get().GetClansManager();
    const int iCost = clans.GetBribeClanGoldCost(kTribe.GetTribeIndex(), m_ePlayer);
    const int iInterval = clans.GetOperationInterval(kTribe, m_eOperationType);
    const int iPoints = std::abs(clans.GetOperationConversionPointChange(kTribe, m_eOperationType));
    Localization::String text("LOC_UNITCOMMAND_TREAT_WITH_CLAN_BRIBE_HELP");
    text << iCost;
    text << iInterval;
    text << iPoints;
    return text;
}
}
