#include "Civ6/Src/GameCore/Shared/XP1/UnitCommands/Unit_Commands_SpreadDissent.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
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
