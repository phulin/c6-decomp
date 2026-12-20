#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/XP2/RestRepair.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "ConstructionFixture.hpp"

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
void check_xp2(bool ok, const char* what) {
    if (!ok) throw std::runtime_error(what);
}

struct Xp2RestFixture : Simulation::SkipTurn::Effects {
    std::unique_ptr<Simulation::Test::ConstructionFixture> live =
        std::make_unique<Simulation::Test::ConstructionFixture>();
    Simulation::Initialization::GrantPlayer& roster = live->grants.State(0);
    GameCore::Unit::Instance& record = roster.units.try_emplace(7, 0, 0, 7u).first->second;
    Simulation::Movement::Player& player = roster.movement;
    Simulation::Movement::Unit& unit = player.units[7];
    Simulation::SkipTurn::Operations& orders = record.operations;
    Simulation::SkipTurn::Context context{};
    GameCore::Unit::Operations::Manager manager{unit, orders, nullptr, context, *this};
    Simulation::Combat::MeleeUnit& health = record.health;
    Simulation::UnitEndPlot plot{18};
    Simulation::TurnUnit turn{unit, health, orders, {}, &plot};
    Simulation::Combat::HealingContext& healing = turn.healing;
    Simulation::UnitStart activation{};
    Simulation::RestRepair::Rules rules{activation};
    GameCore::Unit::Operations::XP2::RestRepair repair{rules};
    GameCore::Unit::Operations::Node node{};

    Xp2RestFixture() {
        health.damage = 6;
        activation.roster = &roster;
        unit.domain = 2;
        unit.activity = Simulation::SkipTurn::awake;
        unit.eligible_to_heal = true;
        context.owner = 0;
        context.unit_id = 7;
        orders.location = live->city.GetLocation();
        healing.location = orders.location;
        healing.territory = Simulation::Combat::Territory::friendly;
        activation.actors.emplace(7, Simulation::UnitStartActor{turn, manager});
    }

    std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(int) override {}
    void Send(int, Simulation::Movement::Id, Simulation::SkipTurn::Event) override {}
};
} // namespace

void xp2_rest_repair_tests() {
    Xp2RestFixture f;
    using Op = GameCore::Unit::Operations::XP2::RestRepair;
    check_xp2(static_cast<int>(Op::GetOperationType(f.context)) == -1, "unregistered XP2 RestRepair type");
    const Simulation::UnitOperations::Definitions rows{
        {{Simulation::SkipTurn::skip_hash}, {static_cast<Simulation::UnitOperations::Hash>(Op::GetOperationHash())}}};
    Simulation::UnitOperations::Registry registry{rows};
    registry.Initialize();
    registry.RegisterXP2({.rest = &f.rules});
    registry.Bind(f.context);
    check_xp2(static_cast<int>(Op::GetOperationType(f.context)) == 1, "registered XP2 RestRepair type");

    std::vector<std::string> reasons;
    check_xp2(f.repair.CanStart(f.manager, f.node, f.orders.location, true, &reasons) && reasons.empty(),
              "preview bypasses territory checks");
    check_xp2(f.repair.CanStart(f.manager, f.node, f.orders.location, false, &reasons) && reasons.empty(),
              "friendly land healing succeeds");

    f.healing.strategic_resource = Simulation::Combat::HealingResource{false, 0, 0, "Iron"};
    check_xp2(!f.repair.CanStart(f.manager, f.node, f.orders.location, false, &reasons) &&
              reasons == std::vector<std::string>{"LOC_UNITOPERATIONS_CANNOT_REPAIR_RESOURCE_REQUIREDIron"},
              "missing strategic resource message");
    f.healing.strategic_resource.reset();
    reasons.clear();

    f.healing.SetNoForeignHeal(true);
    f.healing.territory = Simulation::Combat::Territory::enemy;
    check_xp2(!f.repair.CanStart(f.manager, f.node, f.orders.location, false, &reasons) &&
              reasons == std::vector<std::string>{"LOC_UNITOPERATIONS_CANNOT_REPAIR_BLOCKED_BY_POLICY"},
              "policy territory restriction message");
    f.healing.SetNoForeignHeal(false);
    reasons.clear();

    f.rules.land = {0, 0, 5};
    check_xp2(!f.repair.CanStart(f.manager, f.node, f.orders.location, false, &reasons) &&
              reasons == std::vector<std::string>{"LOC_UNITOPERATION_CANNOT_HEAL_ENEMY_TERRITORY"},
              "enemy territory failure message");
    reasons.clear();
    f.healing.territory = Simulation::Combat::Territory::neutral;
    check_xp2(!f.repair.CanStart(f.manager, f.node, f.orders.location, false, &reasons) &&
              reasons == std::vector<std::string>{"LOC_UNITOPERATION_CANNOT_HEAL_OUTSIDE_FRIENDLY_TERRITORY"},
              "neutral territory failure message");

    Simulation::UnitUpgrade::Territory diplomacy;
    GameCore::Player::Governors governors;
    auto& governor = *governors.Add();
    governor.owner = 0;
    governor.SetAssignedCityID(f.live->city.key);
    governor.ChangeExtraHeal(4);
    Simulation::Combat::HealingWorld world{f.live->yields, f.live->cities, {{0, &governors}}, {}, {}, &diplomacy};
    f.healing.world = &world;
    const auto plot_index = f.live->map.GetPlotIndex(f.orders.location);
    f.live->yields.plots.at(plot_index).owner = 0;
    f.live->yields.plots.at(plot_index).city_id = f.live->city.key.id;
    f.live->cities.plots.at(plot_index).owner = 0;
    f.live->cities.SetPurchasedByCity(f.orders.location, 0, f.live->city.key.id);
    f.rules.land = {0, 0, 0};
    check_xp2(!f.repair.CanStart(f.manager, f.node, f.orders.location, false),
              "unestablished governor does not enable repair");
    governor.established = true;
    check_xp2(f.repair.CanStart(f.manager, f.node, f.orders.location, false),
              "established governor extra heal enables repair on owned purchased city plot");
}

// XP2 test 0x2dc7f00 RestRepair::Register
// XP2 test 0x2dc7f30 RestRepair::Create
// XP2 test 0x2dc7fd0 RestRepair::RestRepair
