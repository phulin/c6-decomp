#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_CauseDisaster.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.parts/UnitOperation_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP3/CauseDisaster.cpp.h"

namespace Localization { String Lookup(const char * key); }

namespace GameCore::Unit::Operations::XP3 {

// Linux XP2 RVA 0x2d99400
void CauseDisaster::Register() {
    Manager::Edit().Register(Create());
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
