#include "GameCore/Lua/IUnitManager.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Lua/ScriptUnits.hpp"
#include "c6/rebase.hpp"
#include "c6/rivers.hpp"
#include "map/fixture.hpp"

extern "C" {
lua_State* luaL_newstate();
void lua_close(lua_State*);
void luaL_openlibs(lua_State*);
int luaL_loadstring(lua_State*, const char*);
int lua_pcall(lua_State*, int, int, int);
}

namespace {
namespace lua = GameCore::Lua;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void run(lua_State* L, const char* source) {
    if (luaL_loadstring(L, source) || lua_pcall(L, 0, 0, 0))
        throw std::runtime_error(lua_tolstring(L, -1, nullptr));
    check(lua_gettop(L) == 0, "stack balance");
}

struct UnitWorld : Fixture, skip_turn::Effects {
    std::vector<int> damage;
    std::vector<movement::Event> movement_events;
    void Send(movement::Event event) override { movement_events.push_back(event); }
    void DamageChanged(const combat::MeleeUnit&, Id current, Id previous, Id maximum) override {
        check(maximum == 100 && previous == (damage.empty() ? 0 : damage.back()), "damage order");
        damage.push_back(current);
    }
    std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
    void Send(int, unsigned, skip_turn::Event) override {}
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(int) override {}
};

void exercise() {
    UnitWorld f;
    f.world.Initialize();
    f.game.InitializePlayerManager();
    f.game.AllocateInstance(0);
    f.game.grants = &f.grants;
    f.gameplay.Initialize(3017048674u);
    f.grants.types = {{.hash = init::MakeHash("UNIT_TEST"), .base_moves = 2, .combat = 10}};
    f.grants.abilities = {{}, {.all_units = true, .inactive = true, .hash = init::MakeHash("ABILITY_TEST")}};
    f.grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{.revealed = true}; };
    auto& player = f.grants.State(0);
    unit_lifetime::Manager manager{f.cities};
    congress::Player congress;
    std::array<stats::UnitDefinition, 1> stats_defs{};
    stats::Stats stats{player.treasury, congress, {}, {}, stats_defs};
    CityTraining live{f.grants, stats, 0, 0, {1, 1}};
    PlayerUnitProduction costs;
    UnitTraining training{{}, costs, nullptr};
    ResourceClimate climate;
    std::array<PromotionUnitType, 1> classes{{{7, 1}}};
    std::array<PromotionType, 2> definitions{{{7}, {7}}};
    PlayerPromotions pool{f.gameplay, 5, classes, definitions};
    pool.selections = {{0, 0}, {1, 1}};
    struct Flags { bool ready{}, notify{}; };
    std::map<unsigned, Flags> flags;
    std::map<unsigned, UnitExperience> experiences;
    f.grants.experience = [&](init::StartingUnit& unit) -> UnitExperience& {
        auto& state = flags[unit.id];
        return experiences.try_emplace(unit.id, unit, unit.health, pool, state.ready, state.notify).first->second;
    };
    unit_upgrade::Manager upgrades{manager, training, live, climate, f, f, f.grants.experience};
    map_turn::RiverManager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    host.units = &manager;
    host.upgrades[0] = &upgrades;
    std::vector<init::StartingUnit*> created;
    auto signal = f.game.GetSignals().unit_initialized.Subscribe([&](auto* unit, const auto* city) {
        check(!city, "unexpected city");
        created.push_back(unit);
    });
    std::unique_ptr<lua_State, decltype(&lua_close)> vm(luaL_newstate(), lua_close);
    auto* L = vm.get();
    luaL_openlibs(L);
    host.Bind(L);
    lua::IUnitManager::Register(L);
    run(L, R"(
        assert(select('#', UnitManager.InitUnit(0, '')) == 0)
        assert(select('#', UnitManager.InitUnit(0, 'MISSING')) == 0)
        u = UnitManager.InitUnit(0, 'UNIT_TEST', 1, 1)
        assert(u:GetType() == 0 and u:GetOwner() == 0 and u:GetID() >= 0)
        assert(u:GetX() == 1 and u:GetY() == 1 and u:GetTypeHash() ~= 0)
        assert(not pcall(u.SetDamage, {}, 50))
        assert(select('#', u:SetDamage('105')) == 0)
        assert(u:GetDamage() == u:GetMaxDamage() and u:IsDead() and not u:IsDelayedDeath())
        assert(select('#', u:ChangeDamage(-110)) == 0 and u:GetDamage() == 0 and not u:IsDead())
        u:SetActionCharges(7)
        assert(u:GetActionCharges() == 7)
        assert(u:ChangeExtraMoves('1', 'tail') == 'tail' and u:ChangeExtraMoves() == u)
        assert(u:GetExtraMoves() == 1 and u:GetMaxMoves() == 3)
        UnitManager.RestoreMovement(u)
        assert(u:GetMovesRemaining() == 3)
        assert(u:ChangeMovesRemaining(-0.5) and not u:ChangeMovesRemaining(0))
        assert(u:GetMovesRemaining() == 2 and u:GetMovementMovesRemaining() == 2.5)
        assert(u:GetFormationMovesRemaining() == 2.5 and u:GetFormationMaxMoves() == 3)
        assert(select('#', UnitManager.ChangeMovesRemaining(u, -1.75)) == 0)
        assert(u:GetMovementMovesRemaining() == 1.5 and u:GetAttacksRemaining() >= 0)
        UnitManager.FinishMoves(u)
        assert(u:GetMovesRemaining() == 0)
        UnitManager.RestoreMovementToFormation(u)
        assert(u:GetMovesRemaining() == 3)
    )");
    check(created.size() == 1 && created.front() == &player.units.begin()->second, "initialized roster");
    auto& unit = *created.front();
    check(f.damage == std::vector<int>{100, 0} && !f.movement_events.empty(), "unit reports");
    // The Lua placement path uses the same per-unit operation manager as ordinary movement.
    auto& moving = player.movement.units.at(unit.id);
    auto& formation = player.movement.formations.at(*moving.formation);
    skip_turn::Context context{};
    context.map = &f.map;
    context.owner = unit.owner;
    context.unit_id = unit.id;
    skip_turn::PathCache cache;
    skip_turn::MoveServices moves{player.movement, f};
    moves.ordinary.grants = &f.grants;
    moves.validate = [&](const auto&, PlotCoord at, Hash flags, PlotCoord* other, int range, auto) {
        return f.grants.IsValidLocation(unit, at, flags, other, range);
    };
    skip_turn::Manager* actor = nullptr;
    skip_turn::FormationState group{formation, unit.GetLocation(), [&](auto id) {
        return id == unit.id ? actor : nullptr;
    }};
    skip_turn::Manager operations{moving, unit.operations, &cache, context, f, &group, &moves};
    actor = &operations;
    TurnUnit turn{moving, unit.health, unit.operations};
    ImprovementCapture capture{0, true, f.map, manager.pairings};
    Rebase movement{capture, f.grants.occupants, f.grants.layer_zero_counts, {{turn, actor}}};
    host.rebases[0] = &movement;
    run(L, R"(
        assert(select('#', UnitManager.PlaceUnit(u, 2, 1)) == 0)
        assert(u:GetX() == 2 and u:GetY() == 1 and u:GetMovesRemaining() == 0)
        UnitManager.RestoreMovement(u)
        assert(select('#', UnitManager.MoveUnit(u, 2, 1)) == 0)
        assert(u:GetMovesRemaining() == 0)
    )");
    const auto residents = f.grants.occupants.GetUnits({2, 1}, unit.layer);
    check(std::ranges::find(residents, init::Occupant{0, unit.id}) != residents.end(), "live occupancy");
    std::vector<Hash> formations;
    live.formation_report = [&](Hash event, const auto&) { formations.push_back(event); };
    std::vector<bool> abilities;
    upgrades.ability_report = [&](auto&, int index, bool gained) {
        check(index == 1, "ability index");
        abilities.push_back(gained);
    };
    run(L, R"(
        u:SetMilitaryFormation(1)
        u:SetMilitaryFormation(1)
        assert(u:GetMilitaryFormation() == 1)
        a = u:GetAbility()
        assert(a == u:GetAbility() and #a:GetAbilities() == 0)
        assert(select('#', a:CanHaveAbility()) == 0 and not a:HasAbility() and a:GetAbilityCount() == 0)
        assert(not a:ChangeAbilityCount(1) and not a:ChangeAbilityCount(0, 1))
        assert(a:CanHaveAbility('ABILITY_TEST') and not a:CanHaveAbility('BAD'))
        assert(select('#', a:AddAbilityCount('ABILITY_TEST')) == 0 and a:HasAbility(1))
        assert(a:ChangeAbilityCount('ABILITY_TEST', '2') and a:GetAbilityCount('1') == 3)
        local rows = a:GetAbilities()
        assert(#rows == 1 and rows[1].Ability == 1 and rows[1].Count == 3)
        a:RemoveAbilityCount(1)
        assert(a:GetAbilityCount('ABILITY_TEST') == 2 and a:GetAbilityCount('BAD') == 0)
        assert(a:ChangeAbilityCount(1, -5) and not a:HasAbility(1))
    )");
    check(formations == std::vector<Hash>{0x577efb25} && abilities == std::vector<bool>{true, false},
          "formation and ability crossing reports");
    const auto draws = f.gameplay.calls;
    run(L, R"(
        xp = u:GetExperience()
        assert(xp == u:GetExperience() and xp:GetExperienceForNextLevel() == 15)
        xp:SetExperienceLocked(0)
        xp:ChangeExperience(10)
        assert(xp:GetExperiencePoints() == 0)
        xp:SetExperienceLocked(false)
        xp:ChangeExperience(20)
        assert(xp:GetExperiencePoints() == 15 and xp:CanPromote())
        xp:ChangeStoredPromotions(-1)
        xp:SetPromotion(0)
        assert(xp:HasPromotion(0) and not xp:HasPromotion(1))
    )");
    check(flags.at(unit.id).notify && unit.stored_promotions == -1 && unit.promotions.contains(0),
          "promotion state");
    check(pool.IsProposedPromotion(unit.id, 0) && f.gameplay.calls == draws + 2, "promotion draws");
    run(L, R"(
        assert(UnitManager.InitUnitValidAdjacentHex(0, 0, 3, 2, 1, 'tail') == 'tail')
        assert(select('#', UnitManager.InitUnitValidAdjacentHex(0, 0, 3, 2, 0)) == 0)
        assert(select('#', UnitManager.Kill(u, true)) == 0 and u:IsDelayedDeath())
    )");
    check(created.size() == 2 && created.back()->GetLocation() != PlotCoord{3, 2} &&
          player.units.size() == 3 && unit.health.delayed_death, "adjacent search and delayed kill");
    const auto id = unit.id;
    run(L, "UnitManager.Kill(u, false)");
    check(!manager.EditUnit({0, id}) && player.units.size() == 2, "immediate kill");
}
} // namespace

int main() {
    try { exercise(); }
    catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
