#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_PlunderTradeRoute.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "au/GameCore/Unit/Commands/XP2/PlunderTradeRoute.cpp.h"

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d939b0
void PlunderTradeRoute::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d93ac0
bool PlunderTradeRoute::CanStart(const GameCore::Unit::Instance* pkUnit,
                                 const GameCore::Unit::Commands::Command&,
                                 bool bIsExclusionTest,
                                 GameCore::Unit::Commands::ResultsType* pkResults) {
    if (pkUnit->IsDelayedDeath()) return false;
    if (pkUnit->IsHuman() &&
        pkUnit->GetActivityType() != GameCore::UnitActivityTypes::ACTIVITY_AWAKE) return false;
    if (!pkUnit->CanMove()) return false;
    if (!pkUnit->IsCombat()) return false;
    if (pkUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR) return false;
    if (pkUnit->IsEmbarked() &&
        !pkUnit->GetCombatModifiers().CanFightWhileEmbarked()) return false;

    const auto& kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* pkPlot = pkUnit->GetPlot();
    const auto* pkMap = GameCore::Context::Globals::GetMap();
    if (!pkPlot) return false;
    if (!pkMap) return false;

    const auto& kMapUnits = pkMap->GetUnits();
    const auto& kPlotTraders = kMapUnits.GetUnits(pkPlot->GetX(), pkPlot->GetY(), 1);
    if (kPlotTraders.empty()) return false;
    bool bForeignTraderExists = false;
    for (const auto& kTraderID : kPlotTraders) {
        if (kTraderID.GetOwner() != pkUnit->GetOwner()) bForeignTraderExists = true;
    }
    if (!bForeignTraderExists) return false;
    if (bIsExclusionTest) return true;

    const auto ePlotDomain = pkPlot->IsWater() ? GameCore::DomainTypes::DOMAIN_SEA
                                               : GameCore::DomainTypes::DOMAIN_LAND;
    int iValidTargets = 0;
    bool bInvalidTargetFromWarState = false;
    bool bInvalidTargetFromImmunity = false;
    for (const auto& kTraderID : kPlotTraders) {
        const auto& kTradePlayer = GameCore::Context::Globals::GetPlayer(kTraderID.GetOwner());
        auto* pkTradeUnit = kTradePlayer.GetUnits().Find(kTraderID.GetID());
        if (!pkTradeUnit) continue;
        if (pkTradeUnit->GetOwner() == pkUnit->GetOwner()) continue;

        if (kTradePlayer.GetTrade().IsAnyonePlunder()) {
            ++iValidTargets;
            continue;
        }
        if (kPlayer.IsAtWarWith(kTradePlayer.GetID())) {
            if (!pkTradeUnit->GetTrade().IsImmuneToPlunder(ePlotDomain)) {
                ++iValidTargets;
                continue;
            }
        }

        if (!kPlayer.IsAtWarWith(kTradePlayer.GetID())) bInvalidTargetFromWarState = true;
        if (pkTradeUnit->GetTrade().IsImmuneToPlunder(ePlotDomain)) {
            bInvalidTargetFromImmunity = true;
        }
    }

    if (iValidTargets > 0) return true;
    if (!pkResults) return false;
    if (bInvalidTargetFromWarState) {
        const auto text = Localization::Lookup(
            "LOC_UNITCOMMAND_PLUNDER_TRADE_ROUTE_REQUIRES_WAR_DECLARATION");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    if (bInvalidTargetFromImmunity) {
        const auto text = Localization::Lookup(
            "LOC_UNITCOMMAND_PLUNDER_TRADE_ROUTE_BLOCKED_BY_IMMUNITY");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    return false;
}

// Linux XP2 RVA 0x2d93e40
void PlunderTradeRoute::Start(GameCore::Unit::Instance* pkUnit,
                              const GameCore::Unit::Commands::Command& kCommand) {
    auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* plot = pkUnit->GetPlot();
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto* game = GameCore::Context::Globals::GetGame();
    if (!plot || !map || !game) return;

    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }

    const auto domain = plot->IsWater() ? GameCore::DomainTypes::DOMAIN_SEA
                                        : GameCore::DomainTypes::DOMAIN_LAND;
    auto& tradeManager = GameCore::Trade::Manager::Edit();
    const auto& units = map->GetUnits().GetUnits(plot->GetX(), plot->GetY(), 1);
    auto unitIt = units.begin();
    const auto unitEnd = units.end();
    for (; unitIt != unitEnd; ++unitIt) {
        auto& otherPlayer = GameCore::Context::Globals::GetPlayer(unitIt->GetOwner());
        auto* otherUnit = otherPlayer.GetUnits().Find(unitIt->GetID());
        if (!otherUnit) continue;
        if (otherUnit->GetOwner() == pkUnit->GetOwner()) continue;

        if (otherPlayer.GetTrade().IsAnyonePlunder()) {
            tradeManager.PlunderTrader(*pkUnit, *otherUnit, player.GetID());
            otherPlayer.EditUnits().DelayedDestroy(otherUnit);
            GameCore::Player::Congress::Edit(player.GetID()).ChangeDiplomaticFavor(
                otherPlayer.GetTrade().GetAnyonePlunderFavor(),
                GameCore::FavorChangeReason::PLUNDER);
        } else if (player.IsAtWarWith(otherPlayer.GetID()) &&
                   !otherUnit->GetTrade().IsImmuneToPlunder(domain)) {
            tradeManager.PlunderTrader(*pkUnit, *otherUnit, player.GetID());
            otherPlayer.EditUnits().DelayedDestroy(otherUnit);
        }
    }
    pkUnit->FinishMoves();
    BaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands::XP2
