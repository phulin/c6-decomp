#include "GameCore/Player/Operations/RansomClan.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "Types/Vector.inl"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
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
    const int iPlot = m_kParameters.GetVariant(0xd893a64u);
    const auto & kPlot = *Context::Globals::GetMap()->GetPlot(iPlot);
    const PlotCoord kLocation = kPlot.GetLocation();
    auto & kManager = Barbarian::Manager::Edit();
    auto * pkTribe = kManager.GetTribeByCampLocation(kLocation);
    if (!pkTribe) return;

    auto & kPlayer = Context::Globals::EditPlayer(m_ePlayer);
    auto * pkCity = kPlayer.GetCities().FindClosest(&kPlot, true, m_ePlayer);
    if (!pkCity) return;

    auto * pkTargetUnit = pkTribe->FindFirstRansomUnit(m_ePlayer);
    if (!pkTargetUnit) return;
    auto & kTargetUnit = *pkTargetUnit;

    const UnitTypes eUnitType = kTargetUnit.GetType();
    static_cast<void>(Player::ComponentID(kTargetUnit.GetComponentID()));
    static_cast<void>(kTargetUnit.GetOwner());

    const int iCost = kManager.GetClansManager().GetRansomClanGoldCost(
        pkTribe->GetTribeIndex(), m_ePlayer, &kTargetUnit);
    kPlayer.EditTreasury().ChangeGoldBalance(FixedPointT<8>(-iCost));

    auto * pkUnit = Unit::Manager::Edit().InitUnit(&kPlayer, eUnitType, pkCity->GetLocation());
    if (!pkUnit) return;

    pkUnit->SetOriginalOwner(kPlayer.GetID());
    pkUnit->FinishMoves();
    pkUnit->SetProcessedTurn(true);

    {
        AI::GameModifierAnalysis kAnalysis;
        kAnalysis.UnitList.push_back(pkUnit->GetID());
        if (pkUnit->GetAiController() == -1) kAnalysis.UnitList.push_back(pkUnit->GetID());

        Game::Signals & kSignals = Context::Globals::GetGame()->GetSignals();
        kSignals.OnUnitInitialized.Dispatch(pkUnit, nullptr);
        kPlayer.GetSignals().OnAiUnitEvent.Dispatch(AI::AI_EVENT_UNIT_CAPTURED, &kAnalysis);
    }

    Unit::Manager::Edit().Kill(&kTargetUnit, false, static_cast<PlayerTypes>(-1));

    const int iConversionPointChange = kManager.GetClansManager().GetOperationConversionPointChange(
        *pkTribe, m_eOperationType);
    if (iConversionPointChange) pkTribe->ChangeConversionPoints(iConversionPointChange);

    ++pkTribe->EditStats(m_ePlayer).m_iRansomCount;
    pkTribe->EditStats(m_ePlayer).m_iLastTurnRansomed =
        Context::Globals::GetGame()->GetCurrentGameTurn();

    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeUnitRansomed.Dispatch(
        pkTribe, pkUnit, m_ePlayer);
    Reporting::Event::Send(Reporting::Event::Type(0xa172bfau), kLocation,
        pkTribe->GetTribeIndex(), static_cast<int>(m_ePlayer), static_cast<int>(eUnitType));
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

} // namespace GameCore::Player::Operations
