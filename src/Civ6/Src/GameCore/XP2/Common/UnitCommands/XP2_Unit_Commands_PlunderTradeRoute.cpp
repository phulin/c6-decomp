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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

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

// Linux XP2 RVA 0x2d93a30
PlunderTradeRoute* PlunderTradeRoute::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON_UNIT_COMMANDS("XP2_Unit_Commands_PlunderTradeRoute.cpp"),
        31, 51, 0) PlunderTradeRoute();
}

// Linux XP2 RVA 0x2d93aa0
PlunderTradeRoute::PlunderTradeRoute() {
    m_uiCommandTypeHash = Types::PLUNDER_TRADE_ROUTE;
}

} // namespace GameCore::Unit::Commands::XP2
