#pragma once
#include "GameCore/Player/Operations/RansomClan.hpp"
#include "c6elems.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "Types/Vector.inl"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Player::Operations {
inline BaseHandler * RansomClan::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Player_Operations_RansomClan.cpp",
        210, 51, 0) RansomClan();
}
}
namespace GameCore::Player::Operations {
inline RansomClan::RansomClan() {
    m_eOperationType = Types::TypeHash::RANSOM_CLAN;
}
}
namespace GameCore::Player::Operations {
inline bool RansomClan::CanStart(bool bIsExclusionTest, ResultsType * pkResults) const {
    if (!Barbarian::Manager::Get().GetClansManager().IsActive()) return false;

    const int iPlot = m_kParameters.GetVariant(0xd893a64u);
    const auto * pkPlot = Context::Globals::GetMap()->GetPlot(iPlot);
    if (!pkPlot) return false;

    auto * pkTribe = Barbarian::Manager::Edit().GetTribeByCampLocation(pkPlot->GetLocation());
    if (!pkTribe) return false;

    auto * pkTargetUnit = pkTribe->FindFirstRansomUnit(m_ePlayer);
    if (!pkTargetUnit) return false;

    if (pkResults) {
        const Localization::String text = GetOperationHelpText(*pkTribe);
        Reporting::AddString(*pkResults, 0xa3540d8du, text);
    }

    auto * pkPlayer = &Context::Globals::GetPlayer(m_ePlayer);
    const int iCost = Barbarian::Manager::Get().GetClansManager().GetRansomClanGoldCost(
        pkTribe->GetTribeIndex(), m_ePlayer, pkTargetUnit);
    FixedPointT<8> xGoldBalance = pkPlayer->GetTreasury().GetGoldBalance();
    if (xGoldBalance < FixedPointT<8>(iCost)) {
        Localization::String text("LOC_OPERATION_FAILURE_NOT_ENOUGH_GOLD");
        text << iCost;
        Reporting::AddString(*pkResults, 0x87150719u, text);
        return bIsExclusionTest;
    }
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool RansomClan::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool RansomClan::Write(::Serialization::OStream & saveTo) const {
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool RansomClan::Read(::Serialization::IStream & loadFrom) {
    return true;
}
}
namespace GameCore::Player::Operations {
inline Localization::String RansomClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
    Localization::String text("LOC_UNITCOMMAND_TREAT_WITH_CLAN_RANSOM_HELP");
    if (GameCore::Unit::Instance * pkUnit = kTribe.FindFirstRansomUnit(m_ePlayer)) {
        const Barbarian::ClansManager & clans = Barbarian::Manager::Get().GetClansManager();
        const int iCost = clans.GetRansomClanGoldCost(kTribe.GetTribeIndex(), m_ePlayer, pkUnit);
        const int iPoints = std::abs(clans.GetOperationConversionPointChange(kTribe, m_eOperationType));
        text << iCost;
        text << pkUnit->GetDefinition()->GetName();
        text << iPoints;
    }
    return text;
}
}
