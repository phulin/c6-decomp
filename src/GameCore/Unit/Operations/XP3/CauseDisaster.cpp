#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/XP3/CauseDisaster.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation_XP2.inl"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/PossibleEvent.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/ResultsType.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP3/CauseDisaster.cpp.h"

namespace Localization { String Lookup(const char * key); }

namespace GameCore::Unit::Operations::XP3 {

// Linux XP2 RVA 0x2d99400
void CauseDisaster::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d99430
XP3::CauseDisaster * CauseDisaster::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_CauseDisaster.cpp",
        39, 51, 0) CauseDisaster();
}

// Linux XP2 RVA 0x2d994a0
CauseDisaster::CauseDisaster() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d994d0
bool CauseDisaster::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &,
    const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest,
    GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit || pkUnit->GetDisasterCharges() <= 0 || !pkUnit->CanMove()) return false;

    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().Find(
        static_cast<unsigned>(pkUnit->GetType()));
    if (pkUnitDefinition) {
        const auto * pkUnitXP2Definition = GameCore::Definitions::GetUnit_XP2Definitions().Find(
            pkUnitDefinition->GetTypeHash());
        if (!pkUnitXP2Definition) return false;
        bool canStart = pkUnitXP2Definition->IsCanCauseDisasters();
        if (!canStart || bIsExclusionTest) return canStart;

        const auto & player = GameCore::Player::Manager::Get().GetPlayer(pkUnit->GetOwner());
        if (pkResults && player.IsValid() &&
            !player.GetDiplomacy().IsAtWarWith(pkPlot->GetOwner()) &&
            player.GetID() != pkPlot->GetOwner() &&
            pkPlot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
            const auto text = Localization::Lookup("LOC_ACTIVATE_BLOCKER_NOT_VALID_TERRITORY_TILE");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
        }

        canStart = GameCore::Game::RandomEvents::Get().IsPossibleToTriggerEventForTile(
            pkUnit->GetOwner(), pkPlot->GetIndex());
        if (canStart > 0) return canStart;
        if (pkResults) {
            const auto text = Localization::Lookup("LOC_ACTIVATE_BLOCKER_NOT_VALID_DISASTER_TILE");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
        }
        return canStart;
    }
    return false;
}

// Linux XP2 RVA 0x2d996b0
void CauseDisaster::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node &, GameCore::Unit::Operations::StartData &) {
    if (!pkUnit || !pkUnit->GetPlot()) return;

    GameCore::Game::PossibleEventList possibleEvents =
        GameCore::Game::RandomEvents::Get().GetPossibleTriggerableEventsForTile(
            pkUnit->GetOwner(), pkUnit->GetPlot()->GetIndex());
    GameCore::Game::PossibleEvent event = ChooseEvent(possibleEvents);
    event.m_iLocationPlotIndex = pkUnit->GetPlot()->GetIndex();

    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }
    const bool bVisible =
        GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation());
    (void)bVisible;
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);

    GameCore::Game::RandomEvents::Edit().ApplyEvent(event);
    pkUnit->ChangeDisasterCharges(-1);

    auto & player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto * operation = GameCore::Definitions::GetUnitOperation_XP2Definitions().Find(
        GetOperationHash());
    if (operation) {
        GameCore::Game::Climate::Manager::Edit().SequesterCarbon(
            pkUnit->GetOwner(), -operation->GetCO2Production());
    }

    if (pkUnit->GetDisasterCharges() <= 0) {
        GameCore::Reporting::Event::Send(
            0xc1300ee7u, pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    } else {
        pkUnit->FinishMoves();
    }
}

// Linux XP2 RVA 0x2d998d0
GameCore::Game::PossibleEvent & CauseDisaster::ChooseEvent(
    GameCore::Game::PossibleEventList & kPossibleEvents) {
    return kPossibleEvents[GameCore::Game::Instance::Edit().GetRandNum(
        static_cast<GameCore::IntRange>(kPossibleEvents.size()), "Soothsayer Event Roll")];
}

// Linux XP2 RVA 0x2d99910
bool CauseDisaster::MakeRequest(GameCore::Player::UnitID kUnitID, GameCore::Unit::Operations::Request * pkRequest) {
    const auto * pkHandler = static_cast<const CauseDisaster *>(Manager::Get().GetHandlerFromHash(Types::TypeHash::CAUSE_DISASTER));
    if (pkHandler) {
        pkRequest->eOperation = pkHandler->GetType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        return true;
    }
    return false;
}

} // namespace GameCore::Unit::Operations::XP3
