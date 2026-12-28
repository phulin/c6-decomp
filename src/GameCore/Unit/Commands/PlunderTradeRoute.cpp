#include "GameCore/Unit/Commands/PlunderTradeRoute.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/PlunderTradeRoute.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8e360
void PlunderTradeRoute::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8e3e0
PlunderTradeRoute* PlunderTradeRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PlunderTradeRoute.cpp",
        26, 51, 0) PlunderTradeRoute();
}

// Linux XP2 RVA 0x2d8e420
PlunderTradeRoute::PlunderTradeRoute() {
    m_uiCommandTypeHash = Types::PLUNDER_TRADE_ROUTE;
}

// Linux XP2 RVA 0x2d8e440
bool PlunderTradeRoute::CanStart(const GameCore::Unit::Instance* pkUnit,
                                 const Command&,
                                 bool bIsExclusionTest,
                                 ResultsType* pkResults) {
    if (pkUnit->IsDelayedDeath()) return false;
    if (pkUnit->IsHuman() &&
        pkUnit->GetActivityType() != GameCore::UnitActivityTypes::ACTIVITY_AWAKE) return false;
    if (!pkUnit->CanMove()) return false;
    if (!pkUnit->IsCombat()) return false;
    if (pkUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR) return false;
    if (pkUnit->IsEmbarked()) return false;

    const auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* const plot = pkUnit->GetPlot();
    const auto* const map = GameCore::Context::Globals::GetMap();
    if (!plot) return false;
    if (!map) return false;

    const GameCore::Map::UnitContainer& mapUnits = map->GetUnits();
    const GameCore::Map::ComponentIDFixedVector& units =
        mapUnits.GetUnits(plot->GetX(), plot->GetY(), 1);
    if (units.empty()) return false;

    {
        bool hasForeignUnit = false;
        for (const auto& unitID : units) {
            if (unitID.GetOwner() != pkUnit->GetOwner()) hasForeignUnit = true;
        }
        if (!hasForeignUnit) return false;
    }
    if (bIsExclusionTest) return true;

    const auto domain = plot->IsWater() ? GameCore::DomainTypes::DOMAIN_SEA
                                       : GameCore::DomainTypes::DOMAIN_LAND;
    int notImmuneAtWar = 0;
    bool requiresWar = false;
    bool blockedByImmunity = false;
    for (const auto& unitID : units) {
        const auto& otherPlayer = GameCore::Context::Globals::GetPlayer(unitID.GetOwner());
        auto* const otherUnit = otherPlayer.GetUnits().Find(unitID.GetID());
        if (!otherUnit) continue;
        if (otherUnit->GetOwner() == pkUnit->GetOwner()) continue;

        if (player.IsAtWarWith(otherPlayer.GetID())) {
            if (!otherUnit->GetTrade().IsImmuneToPlunder(domain)) {
                ++notImmuneAtWar;
                continue;
            }
        }

        if (!player.IsAtWarWith(otherPlayer.GetID())) requiresWar = true;
        if (otherUnit->GetTrade().IsImmuneToPlunder(domain)) blockedByImmunity = true;
    }

    if (notImmuneAtWar > 0) return true;
    if (!pkResults) return false;
    if (requiresWar) {
        const auto text = Localization::Lookup(
            "LOC_UNITCOMMAND_PLUNDER_TRADE_ROUTE_REQUIRES_WAR_DECLARATION");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    if (blockedByImmunity) {
        const auto text = Localization::Lookup(
            "LOC_UNITCOMMAND_PLUNDER_TRADE_ROUTE_BLOCKED_BY_IMMUNITY");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    return false;
}

// Linux XP2 RVA 0x2d8e780
void PlunderTradeRoute::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* plot = pkUnit->GetPlot();
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto* game = GameCore::Context::Globals::GetGame();
    if (!plot || !map || !game) return;

    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(0xb6b48d9cu,
                                         pkUnit->GetX(), pkUnit->GetY());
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
        if (!player.IsAtWarWith(otherPlayer.GetID())) continue;
        if (otherUnit->GetTrade().IsImmuneToPlunder(domain)) continue;

        tradeManager.PlunderTrader(*pkUnit, *otherUnit, player.GetID());
        otherPlayer.EditUnits().DelayedDestroy(otherUnit);
    }
    pkUnit->FinishMoves();
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d8e9a0
Request PlunderTradeRoute::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::PLUNDER_TRADE_ROUTE);
    return request;
}

} // namespace GameCore::Unit::Commands
