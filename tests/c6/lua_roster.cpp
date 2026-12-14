#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/ScriptUnits.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/initialization/promotions.hpp"
#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/production_modifiers/production_modifiers.hpp"
#include "c6/score/score.hpp"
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

void exercise() {
    Fixture f;
    f.world.Initialize();
    f.game.InitializePlayerManager();
    f.game.AllocateInstance(0);
    f.game.lists.ever_alive = {0};
    f.game.grants = &f.grants;
    f.gameplay.Initialize(3017048674u);
    f.grants.types = {{.hash = init::MakeHash("UNIT_TEST"), .base_moves = 2, .combat = 10}};
    f.grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{.revealed = true}; };
    auto& player = f.grants.State(0);
    unit_lifetime::Manager manager{f.cities};
    congress::Player congress;
    score::Player score{.id = 0};
    auto stats = stats::Stats::Construct(player, congress);
    stats.score = &score;
    player.statistics = &stats;
    CityTraining live{f.grants, stats, 0, 0, {1, 1}};
    PlayerUnitProduction costs;
    costs.entries.resize(1);
    costs.build_disabled.resize(1);
    std::array<TrainingDefinition, 1> definitions{{{.cost = 46}}};
    UnitTraining training{definitions, costs, nullptr};
    training.creation = &live;
    PlayerPromotions promotions{f.gameplay, 5, {}, {}};
    init::UnitManager units{player, training, promotions};
    player.unit_manager = &units;
    f.cities.center_district = 0;
    f.cities.workers = [](found_city::Record& c) {
        return WorkerInputs{.city = c.key, .yields = c.citizens.focus, .food_surplus_q8 = [] { return 0; }};
    };
    f.defs.districts = {{py::city_center}};
    city_transfer::World transfers{f.cities};
    f.cities.transfers = &transfers;
    map_turn::RiverManager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    host.units = &manager;
    std::unique_ptr<lua_State, decltype(&lua_close)> vm(luaL_newstate(), lua_close);
    auto* L = vm.get();
    luaL_openlibs(L);
    host.Bind(L);
    lua::IPlayer::Register(L);
    const auto draws = f.gameplay.calls;
    run(L, R"(
        p, missing = Players[0], Players[1]
        assert(select('#', missing:GetUnits()) == 0 and select('#', missing:GetCities()) == 0)
        assert(select('#', missing:GetStats()) == 0 and missing:AttachModifierByID() == -1)
        assert(p:AttachModifierByID('anything') == -1)
        u = p:GetUnits()
        assert(u == p:GetUnits() and u:GetCount() == 0)
        assert(select('#', u:Create(-1)) == 1 and u:Create(-2) == nil and u:Create(1) == nil)
        assert(not pcall(u.Create, u, 0, {}))
        first = u:Create('0', 1, 1)
        second = u:Create(0, 2)
        assert(first:GetX() == 1 and second:GetX() < 0 and u:GetCount() == 2)
        assert(u:FindID(first:GetID()) == first and u:FindID(-1) == nil)
        local iter, state, cursor = u:Members()
        assert(state == u and cursor == 0)
        assert(select('#', u:Destroy(first)) == 0)
        u:Destroy(first)
        local i, member = iter(state, cursor)
        assert(member == second and i == second:GetID() % 65536 + 1)
        assert(select('#', iter(state, i)) == 0)
        u:Destroy(second)
        assert(u:GetCount() == 0 and not pcall(u.Destroy, u, {}))
        assert(not u:IsBuildDisabled(0) and not u:IsBuildDisabled(-1))
        assert(select('#', u:SetBuildDisabled('0', 0)) == 0 and u:IsBuildDisabled(0))
        assert(not pcall(u.SetBuildDisabled, u, -1, false))
        assert(u:RecomputeCost('0') == 46 and not pcall(u.RecomputeCost, u, 1))
    )");
    check(costs.build_disabled[0] && player.units.empty() && player.movement.units.empty(), "unit roster");
    costs.entries[0].cost = 0;
    run(L, R"(
        u:SetBuildDisabled(0)
        assert(select('#', u:RecomputeAllCosts()) == 0)
        s = p:GetStats()
        assert(s == p:GetStats() and select('#', s:UpdateMaxMeleeStrengthTrained('57')) == 0)
        assert(s:GetNumMyCitiesFollowingSpecificReligion(0) == 0 and s:GetNumBeliefsInReligion() == 0)
        s:UpdateMaxMeleeStrengthTrained(20)
        s:UpdateMaxRangedStrengthTrained(23)
        s:UpdateMaxBombardStrengthTrained(19)
        for i=1,3 do
            local get = p['GetScoringScenario'..i]
            local set = p['SetScoringScenario'..i]
            local change = p['ChangeScoringScenario'..i]
            assert(get(missing) == 0 and set(missing, 'tail') == 'tail')
            assert(set(p, 2147483647) == 2147483647 and change(p, 1, 'tail') == 'tail')
            assert(get(p) == -2147483648 and change(p) == p)
            assert(set(p, tostring(i)) == tostring(i) and get(p) == i)
        end
    )");
    check(!costs.build_disabled[0] && costs.entries[0].cost == 46, "cost refresh");
    check(player.max_melee == 57 && player.max_ranged == 23 && stats.history.max_bombard == 19,
          "trained maxima");
    check(score.scenario1 == 1 && score.scenario2 == 2 && score.scenario3 == 3, "scenario scores");
    run(L, R"(
        cities = p:GetCities()
        assert(cities == p:GetCities() and cities:GetCount() == 0 and cities:GetCapitalCity() == nil)
        assert(cities:Create() == nil and not cities:IsValidFoundLocation(1))
        assert(not pcall(cities.Create, cities, {}, 0))
        assert(select('#', cities:FindClosest(99, 99)) == 0 and cities:FindClosest(1, 1) == nil)
        assert(cities:IsValidFoundLocation(0, 0))
        c = cities:Create('0', 0)
        assert(c and c == cities:GetCapitalCity() and c == cities:GetOriginalCapitalCity())
        assert(not cities:IsValidFoundLocation(1, 0) and cities:Create(1, 0) == nil)
        other = cities:Create(4, 3)
        assert(other and cities:GetCount() == 2 and cities:GetCapitalCity() == c)
        assert(cities:FindClosest(4, 3, 0) == other and cities:FindID(-1) == nil)
    )");
    auto& owner = f.cities.players.at(0);
    auto& capital = owner.Begin()->second;
    auto& other = std::next(owner.Begin())->second;
    capital.faith.SetMajorityReligion(0);
    other.faith.SetMajorityReligion(-1);
    using R = GameCore::ReligionTypes;
    check(stats.GetNumMyCitiesFollowingSpecificReligion(R(0)) == 1 &&
          stats.GetNumMyCitiesFollowingSpecificReligion(R(-1)) == 0, "only -1 is excluded");
    capital.faith.SetMajorityReligion(3);
    other.faith.SetMajorityReligion(3);
    capital.faith.entries = {{3,4}};
    other.faith.entries = {{3,1}};
    constexpr Id districts[]{0,2};
    capital.view.district_counts = districts;
    capital.view.has_wonder = true;
    auto& foreign = f.cities.players[1].cities.try_emplace(42, WorkerCityID{1,42},
        f.grants.State(1).religion).first->second;
    foreign.faith.entries = {{3,2}};
    foreign.faith.SetMajorityReligion(1);
    religion::CityReligion* cities[]{&capital.faith, &other.faith, &foreign.faith};
    f.religions.ever_alive_cities = cities;
    f.religions.religions.Edit().push_back({.type=3, .founder=0, .beliefs={4,7}});
    run(L, R"(
        assert(s:GetNumMyCitiesFollowingSpecificReligion('3') == 2 and s:GetNumBeliefsInReligion() == 2)
        assert(s:GetNumCitiesFollowingReligion() == 2 and s:GetNumFollowers() == 5)
        assert(s:GetNumForeignCitiesFollowingReligion() == 0 and s:GetNumForeignFollowers() == 2)
        assert(s:GetNumDistrictsFollowingReligion('1') == 2 and s:GetNumCitiesFollowingReligionWithWonder() == 1)
    )");
    foreign.faith.SetMajorityReligion(3);
    f.religions.religions.Edit()[0].beliefs.push_back(9);
    run(L, R"(
        assert(s:GetNumMyCitiesFollowingSpecificReligion(3) == 2 and s:GetNumBeliefsInReligion() == 3)
        assert(s:GetNumCitiesFollowingReligion() == 3 and s:GetNumForeignCitiesFollowingReligion() == 1)
    )");
    f.religions.ever_alive_cities = {};
    run(L, R"(
        assert(select('#', cities:Destroy(other)) == 0 and not pcall(cities.Destroy, cities, {}))
        cities:Destroy(other)
        assert(s:GetNumMyCitiesFollowingSpecificReligion(3) == 1)
        local count = 0
        for i, v in cities:Members() do
            assert(i == v:GetID() % 65536 + 1 and v == c and cities:FindID(i - 1) == v)
            count = count + 1
        end
        assert(count == 1 and cities:GetCount() == 1)
    )");
    check(f.cities.players.at(0).Size() == 1 && f.game.players[0].city_order.size() == 1, "city roster");
    namespace mod = c6::modifiers;
    mod::events::Objects objects{f.cities, f.yields, {}};
    mod::ModifierSystem modifiers;
    f.game.game_effects = &modifiers;
    host.objects = &objects;
    modifiers.SetNextModifierId(53);
    auto definition = std::make_shared<mod::SimpleModifierDefinition>();
    definition->id = "unit_disabled";
    definition->type = 20;
    definition->owner_limit = 1;
    auto collection = std::make_shared<mod::CollectionFactory>();
    collection->type = 21;
    collection->create = [](const mod::Object& primary) {
        auto list = std::make_shared<mod::Owner>();
        list->Initialize(primary);
        return list;
    };
    auto effect = std::make_shared<mod::EffectFactory>();
    effect->type = 22;
    effect->create = [&](const mod::Definition&, const mod::Object& primary) {
        check(primary && primary == f.game.players[0].GetModifierObject(), "live player modifier owner");
        mod::Effect change;
        const production_modifiers::PlayerUnitBuildDisabled disabled{0};
        change.apply = [disabled, &costs](const mod::Object&, int) { return disabled.Apply(costs); };
        change.remove = [disabled, &costs](const mod::Object&, int) { return disabled.Remove(costs); };
        return change;
    };
    modifiers.GetLibrary().Register(20, std::make_shared<mod::DynamicModifierFactory>(
        mod::Resolve{}, collection, effect));
    modifiers.AddModifierDefinition(definition);
    run(L, R"(
        assert(p:AttachModifierByID('missing') == -1)
        assert(p:AttachModifierByID('unit_disabled') == 53 and u:IsBuildDisabled(0))
        assert(p:AttachModifierByID('unit_disabled') == -1)
    )");
    modifiers.ClearModifier(53);
    check(f.gameplay.calls == draws, "gameplay RNG unchanged");
}
} // namespace

int main() {
    try { exercise(); }
    catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
