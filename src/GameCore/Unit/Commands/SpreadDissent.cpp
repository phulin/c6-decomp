#include "GameCore/Unit/Commands/SpreadDissent.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitAbilityCollection.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/SpreadDissent.cpp.h"

namespace GameCore::Unit::Commands {















// Linux XP2 RVA 0x2d90f60
void SpreadDissent::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord& location = pkUnit->GetLocation();
    if (!location.IsValid()) return;

    auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto* plot = map->GetPlot(location);
    const auto cityID = plot->GetCityAttributes().GetOwningCity();
    if (!cityID.IsValid()) return;

    auto* city = GameCore::City::CManager::EditCity(cityID);
    if (!city) return;

    const int damage = pkUnit->GetCombatModifiers().GetDirectLoyaltyDamage();
    if (!damage) return;

    auto& identity = city->EditCulturalIdentity();
    const int loyaltyChange = -damage;
    identity.ChangeLoyalty(GameCore::FixedPoint(loyaltyChange));

    Localization::String message;
    {
        const auto& localizedMessage = Localization::Lookup("LOC_POST_COMBAT_LOYALTY_MINUS");
        message = localizedMessage;
    }
    message << loyaltyChange;
    GameCore::Reporting::Event::Send(
        0x45b517d6u, pkUnit->GetComponentID(),
        city->GetLocation(), message);
    GameCore::Reporting::Event::Send(
        0xe23b112du, pkUnit->GetComponentID(), 0x3f4e561a);
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);

    pkUnit->ChangeActionCharges(-1);
    if (pkUnit->GetActionCharges() > 0) {
        GameCore::Unit::Placement::CompleteMovement(pkUnit->EditFormation());
        pkUnit->EditFormation()->FinishMoves();
    } else {
        GameCore::Reporting::Event::Send(
            0xc1300ee7u, pkUnit->GetComponentID(), 0);
        const auto relic = pkUnit->GetReligion().IsRelicUponDeath();
        if (relic != static_cast<GameCore::RelicSource>(-1)) {
            player.EditReligion().CreateRelic(GameCore::PlotCoord(pkUnit->GetLocation()), relic);
        }
        player.EditUnits().DelayedDestroy(pkUnit);
    }
    BaseHandler::Start(pkUnit, kCommand);
}



} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

bool SpreadDissent::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::SPREAD_DISSENT);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

void SpreadDissent::Register() {
    Manager{}.Edit().Register(Create());
}

} // namespace GameCore::Unit::Commands
