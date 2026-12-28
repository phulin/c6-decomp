#pragma once
#include "GameCore/Player/Operations/InciteClan.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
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
namespace GameCore::Player::Operations {
inline BaseHandler * InciteClan::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Player_Operations_InciteClan.cpp",
        265, 51, 0) InciteClan();
}
}
namespace GameCore::Player::Operations {
inline PlayerTypes InciteClan::GetAgainstPlayer(const Barbarian::Instance & kTribe) const {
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
}
namespace GameCore::Player::Operations {
inline InciteClan::InciteClan() {
    m_eOperationType = Types::TypeHash::INCITE_CLAN;
}
}
namespace GameCore::Player::Operations {
inline bool InciteClan::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool InciteClan::Write(::Serialization::OStream & saveTo) const {
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool InciteClan::Read(::Serialization::IStream & loadFrom) {
    return true;
}
}
namespace GameCore::Player::Operations {
inline void InciteClan::Start() {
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
}
namespace GameCore::Player::Operations {
inline Localization::String InciteClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const {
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
}
