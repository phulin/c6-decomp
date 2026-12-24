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

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d90cb0
void SpreadDissent::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d90d30
SpreadDissent* SpreadDissent::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitCommands/Unit_Commands_SpreadDissent.cpp",
        39, 51, 0) SpreadDissent();
}

// Linux XP2 RVA 0x2d90d90
SpreadDissent::SpreadDissent() {
    m_uiCommandTypeHash = Types::SPREAD_DISSENT;
}

// Linux XP2 RVA 0x2d91300
SharedParameters::InstanceRef SpreadDissent::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitCommands/Unit_Commands_SpreadDissent.cpp",
        203, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d90d70
GameCore::UnitCommandTypes SpreadDissent::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::SPREAD_DISSENT);
}

// Linux XP2 RVA 0x2d91270
bool SpreadDissent::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::SPREAD_DISSENT);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

// Linux XP2 RVA 0x2d90db0
bool SpreadDissent::CanStart(const GameCore::Unit::Instance* pkUnit, const Command&,
                             bool bIsExclusionTest, ResultsType* pkResults) {
    bool canStart = false;
    GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    GameCore::Context::Globals::GetMap();
    const auto* command = GameCore::Definitions::GetUnitCommandDefinitions().Find(GetHash());
    if (!pkUnit || !command) return canStart;

    const auto ability = static_cast<GameCore::UnitAbilityTypes>(
        GameCore::Definitions::GetUnitAbilityDefinitions().FindIndex("ABILITY_SPREAD_DISSENT"));
    if (!pkUnit->HasAbility(ability)) return canStart;
    if (pkUnit->GetActionCharges() <= 0) return canStart;
    canStart = pkUnit->CanMove();
    if (!canStart) return canStart;
    if (bIsExclusionTest) return canStart;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) {
        canStart = false;
        return canStart;
    }

    const auto* map = GameCore::Context::Globals::GetMap();
    bool found = false;
    // Linux XP2 RVA 0x2d91460
    const auto inspectPlot = [pkUnit, &found](const GameCore::Map::Plot::Instance* plot) {
        const auto* district = GameCore::City::CManager::GetDistrictAt(plot->GetLocation());
        if (district && district->IsCityCenter() && district->GetOwner() != pkUnit->GetOwner())
            found = true;
    };
    map->IterateNeighbors(location, 1, inspectPlot);

    canStart = true;
    if (!found) {
        if (pkResults) {
            Localization::String failure(
                "LOC_UNITCOMMAND_SPREAD_DISSENT_FAILURE_REQUIRES_ENEMY_CITY");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, failure);
        }
        canStart = false;
    }
    return canStart;
}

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
        GameCore::Reporting::Event::Type(0x45b517d6u), pkUnit->GetComponentID(),
        city->GetLocation(), message);
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xe23b112du), pkUnit->GetComponentID(), 0x3f4e561a);
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);

    pkUnit->ChangeActionCharges(-1);
    if (pkUnit->GetActionCharges() > 0) {
        GameCore::Unit::Placement::CompleteMovement(pkUnit->EditFormation());
        pkUnit->EditFormation()->FinishMoves();
    } else {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);
        const auto relic = pkUnit->GetReligion().IsRelicUponDeath();
        if (relic != static_cast<GameCore::RelicSource>(-1)) {
            player.EditReligion().CreateRelic(GameCore::PlotCoord(pkUnit->GetLocation()), relic);
        }
        player.EditUnits().DelayedDestroy(pkUnit);
    }
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d914d0
SpreadDissent::ClassParameters* SpreadDissent::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
