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
#include "au/GameCore/Player/Operations/RansomClan.cpp.h"

namespace GameCore::AI {
extern AiEvent AI_EVENT_UNIT_CAPTURED;
}

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x26a63a0
RansomClan::RansomClan() {
    m_eOperationType = Types::TypeHash::RANSOM_CLAN;
}

// Linux XP2 RVA 0x26a63c0
bool RansomClan::CanStart(bool bIsExclusionTest, ResultsType * pkResults) const {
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

// Linux XP2 RVA 0x26a6590
void RansomClan::Start() {
    int iPlotIndex = m_kParameters.GetVariant(0xd893a64u);
    const Map::Instance * pkMap = Context::Globals::GetMap();
    const Map::Plot::Instance * const pkPlot = pkMap->GetPlot(iPlotIndex);
    const PlotCoord kLocation = pkPlot->GetLocation();
    auto & kBarbarianManager = Barbarian::Manager::Edit();
    auto * pkTribe = kBarbarianManager.GetTribeByCampLocation(kLocation);
    if (!pkTribe) return;

    auto & kPlayer = Context::Globals::EditPlayer(m_ePlayer);
    auto * pkCity = kPlayer.GetCities().FindClosest(pkPlot, true, m_ePlayer);
    if (!pkCity) return;

    auto * pkRansomUnit = pkTribe->FindFirstRansomUnit(m_ePlayer);
    if (!pkRansomUnit) return;

    const UnitTypes eRansomUnit = pkRansomUnit->GetType();
    Player::ComponentID kPreRansomUnitID(pkRansomUnit->GetComponentID());
    [[maybe_unused]] PlayerTypes ePreRansomOwner = pkRansomUnit->GetOwner();

    const int iGoldCost = kBarbarianManager.GetClansManager().GetRansomClanGoldCost(
        pkTribe->GetTribeIndex(), m_ePlayer, pkRansomUnit);
    kPlayer.EditTreasury().ChangeGoldBalance(FixedPointT<8>(-iGoldCost));

    auto * pkRecoveredUnit = Unit::Manager::Edit().InitUnit(
        &kPlayer, eRansomUnit, pkCity->GetLocation());
    if (!pkRecoveredUnit) return;

    pkRecoveredUnit->SetOriginalOwner(kPlayer.GetID());
    pkRecoveredUnit->FinishMoves();
    pkRecoveredUnit->SetProcessedTurn(true);

    {
        AI::GameModifierAnalysis treeTrigger;
        treeTrigger.UnitList.push_back(pkRecoveredUnit->GetID());
        if (pkRecoveredUnit->GetAiController() == -1)
            treeTrigger.UnitList.push_back(pkRecoveredUnit->GetID());

        Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pkRecoveredUnit, nullptr);
        kPlayer.GetSignals().OnAiUnitEvent.Dispatch(AI::AI_EVENT_UNIT_CAPTURED, &treeTrigger);
    }

    Unit::Manager::Edit().Kill(pkRansomUnit, false, static_cast<PlayerTypes>(-1));

    const int iConversionPointsChange = kBarbarianManager.GetClansManager().GetOperationConversionPointChange(
        *pkTribe, m_eOperationType);
    if (iConversionPointsChange) pkTribe->ChangeConversionPoints(iConversionPointsChange);

    ++pkTribe->EditStats(m_ePlayer).m_iRansomCount;
    int iCurrentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    pkTribe->EditStats(m_ePlayer).m_iLastTurnRansomed = iCurrentTurn;

    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeUnitRansomed.Dispatch(
        pkTribe, pkRecoveredUnit, m_ePlayer);
    Reporting::Event::Send(0xa172bfau, kLocation,
        pkTribe->GetTribeIndex(), static_cast<int>(m_ePlayer), static_cast<int>(eRansomUnit));
}

// Linux XP2 RVA 0x26a6900
bool RansomClan::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}

// Linux XP2 RVA 0x26a6a20
bool RansomClan::Write(::Serialization::OStream & saveTo) const {
    return true;
}

// Linux XP2 RVA 0x26a6a30
bool RansomClan::Read(::Serialization::IStream & loadFrom) {
    return true;
}

// Linux XP2 RVA 0x26a6a40
BaseHandler * RansomClan::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Player_Operations_RansomClan.cpp",
        210, 51, 0) RansomClan();
}

// Linux XP2 RVA 0x26a6950
Localization::String RansomClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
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

} // namespace GameCore::Player::Operations
