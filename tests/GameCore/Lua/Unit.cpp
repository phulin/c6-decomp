#include "Simulation/Stats/Units.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Lua/IUnitRockBand.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Lua/IUnitManager.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Lua/ScriptUnits.hpp"
#include "GameCore/Unit/Rebase.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Fixture.hpp"

extern "C" {
lua_State* luaL_newstate();
using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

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
        throw std::runtime_error(std::string(lua_tolstring(L, -1, nullptr)) + "\n" + source);
    check(lua_gettop(L) == 0, "stack balance");
}

struct UnitWorld : Fixture, SkipTurn::Effects {
    std::vector<int> damage;
    std::vector<Simulation::Movement::Event> movement_events;
    void Send(Simulation::Movement::Event event) override { movement_events.push_back(event); }
    void DamageChanged(const Combat::MeleeUnit&, Id current, Id previous, Id maximum) override {
        check(maximum == 100 && previous == (damage.empty() ? 0 : damage.back()), "damage order");
        damage.push_back(current);
    }
    std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
    std::vector<std::pair<int, int>> charges;
    void Send(int, unsigned, SkipTurn::Event event) override {
        if (unsigned(event.type) == 0xb2176dc4) charges.emplace_back(event.first.value(), event.second.value());
    }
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
    f.grants.types = {{.hash = GameCore::Utilities::MakeHash("UNIT_TEST"), .base_moves = 2, .combat = 10}};
    f.grants.abilities = {{}, {.all_units = true, .inactive = true, .hash = GameCore::Utilities::MakeHash("ABILITY_TEST")}};
    f.grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{.revealed = true}; };
    auto& player = f.grants.State(0);
    GameCore::Unit::Manager manager{f.cities};
    GameCore::Player::Congress congress;
    std::array<Stats::UnitDefinition, 1> stats_defs{};
    GameCore::Player::Stats stats{player.treasury, congress, {}, {}, stats_defs};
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
    std::map<unsigned, GameCore::Unit::Experience> experiences;
    f.grants.experience = [&](GameCore::Unit::Instance& unit) -> GameCore::Unit::Experience& {
        auto& state = flags[unit.id];
        return experiences.try_emplace(unit.id, unit, unit.health, pool, state.ready, state.notify).first->second;
    };
    GameCore::Unit::Upgrade::Manager upgrades{manager, training, live, climate, f, f, f.grants.experience};
    GameCore::Map::River::Manager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    host.units = &manager;
    host.upgrades[0] = &upgrades;
    std::vector<GameCore::Unit::Instance*> created;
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
    SkipTurn::Context context{};
    context.map = &f.map;
    context.owner = unit.owner;
    context.unit_id = unit.id;
    GameCore::Pathfinder::ResultNodeArray cache;
    SkipTurn::MoveServices moves{player.movement, f};
    moves.ordinary.grants = &f.grants;
    moves.validate = [&](const auto&, PlotCoord at, Hash flags, PlotCoord* other, int range, auto) {
        return f.grants.IsValidLocation(unit, at, flags, other, range);
    };
    GameCore::Unit::Operations::Manager* actor = nullptr;
    SkipTurn::FormationState group{formation, unit.GetLocation(), [&](auto id) {
        return id == unit.id ? actor : nullptr;
    }};
    GameCore::Unit::Operations::Manager operations{moving, unit.operations, &cache, context, f, &group, &moves};
    actor = &operations;
    TurnUnit turn{moving, unit.health, unit.operations};
    ImprovementCapture capture{0, true, f.map, manager.GetPairings()};
    Rebase movement{capture, f.grants.occupants, f.grants.layer_zero_counts, {{turn, actor}}};
    host.rebases[0] = &movement;
    const auto initialDraws = f.gameplay.calls;
    run(L, "assert(not pcall(u.GetName, u))");
    Test::DefinitionContext definitionsContext;
    namespace def = GameCore::Definition;
    auto& repo = *(definitionsContext.context.m_pkDefinitions = std::make_unique<def::Repository>());
    check(std::string_view(unit.GetName()) == "Unknown Unit", "missing unit definition");
    auto row = std::make_unique<def::Unit>();
    row->m_Name = "LOC_UNIT_TEST";
    row->m_UnitTypeHash = f.grants.types.front().hash;
    const_cast<def::UnitCollection&>(repo.GetUnitDefinitions()).push_back(std::move(row));
    auto individual = std::make_unique<def::GreatPersonIndividual>();
    individual->m_Name = "LOC_PERSON";
    individual->m_GreatPersonIndividualTypeHash = 0xffff1234;
    const_cast<def::GreatPersonIndividualCollection&>(repo.GetGreatPersonIndividualDefinitions())
        .push_back(std::move(individual));
    auto operation = std::make_unique<def::UnitOperation>();
    operation->hash = SkipTurn::move_to_hash;
    const_cast<def::UnitOperationCollection&>(repo.GetUnitOperationDefinitions()).push_back(std::move(operation));

    moving.original_owner = 4;
    moving.ignores_zoc = true;
    moving.hidden_visibility = true;
    formation.moved_into_zoc = true;
    unit.build_charges = 2;
    unit.park_charges = 3;
    unit.disaster_charges = 4;
    unit.range = 5;
    unit.health.era = Combat::Era{0, 23};
    unit.health.embarked = true;
    moving.ranged_combat = 12;
    moving.bombard_combat = 14;
    unit.health.ranged_modifier = 1;
    unit.health.ChangeBombardStrengthModifier(2);
    f.grants.types.front().formation_class = 0xc2510aa7;
    run(L, R"(
        assert(u:GetOriginalOwner() == 4 and u:GetDomain() == 2)
        assert(u:GetName() == 'LOC_UNIT_TEST' and not u:IsHuman())
        assert(u:IgnoresZOC() and u:HasHiddenVisibility() and u:HasMovedIntoZOC())
        assert(not u:IsEmbarked() and u:GetUpgradeCost() == 0)
        assert(u:GetBuildCharges() == 2 and u:GetParkCharges() == 3 and u:GetDisasterCharges() == 4)
        assert(u:GetRange() == 5 and u:GetCombat() == 23 and u:GetCombat(false) == 23)
        assert(u:GetCombat(0) == 10 and u:GetRangedCombat() == 13 and u:GetBombardCombat() == 16)
        assert(not pcall(u.GetAntiAirCombat, u))
        assert(select('#', u:SetFortifyTurns('6')) == 0 and u:GetFortifyTurns() == 6)
        u:SetFortifyTurns(-1)
        assert(u:GetFortifyTurns() == 0 and u:GetFormationClass() == 2)
        assert(u:GetFormationID() >= 0 and u:GetFormationUnitCount() == 1)
        assert(u:GetFormationUnits()[1] == u and u:GetFormationUnitIDs()[1].id == u:GetID())
        assert(select('#', u:GetParentID()) == 0 and select('#', u:GetChildIDs()) == 0)
        assert(not u:HasPendingOperations() and u:GetOperationType() == -1)
        assert(select('#', u:GetOperationParameter(0x513d5f37)) == 0)
        assert(not u:IsHero() and u:GetHeroClassType() == -1 and not u:IsGreatPerson())
        gp = u:GetGreatPerson()
        assert(gp == u:GetGreatPerson() and gp:GetIndividualHash() == -1)
        assert(gp:GetIndividual() == -1 and gp:GetClass() == -1)
        assert(select('#', u:ChangeActionCharges('-8')) == 0 and u:GetActionCharges() == 0)
        u:ChangeActionCharges(0)
    )");
    unit.health.embarked = false;
    unit.health.era.reset();
    unit.veteran_name = "Veteran";
    unit.hero_class = 9;
    moving.embarked = true;
    unit.hidden_visibility_forfeited = true;
    const auto groupID = moving.formation;
    moving.formation.reset();
    run(L, R"(
        assert(u:GetName() == 'Veteran' and u:IsHero() and u:GetHeroClassType() == 9)
        assert(u:IsEmbarked() and not u:HasHiddenVisibility() and not u:HasMovedIntoZOC())
        assert(u:GetFormationID() == -1 and u:GetFormationUnitCount() == -1)
        assert(select('#', u:GetFormationUnits()) == 0 and select('#', u:GetFormationUnitIDs()) == 0)
    )");
    moving.formation = groupID;
    moving.embarked = false;
    formation.members.insert(formation.members.begin(), 31337);
    unit.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(0), GameCore::GreatPersonClassTypes(3), 11);
    const auto key = UnitLifetime::GetComponentID(unit);
    ComponentID parent{PlayerTypes(0), 12, ComponentID::CITY}, child{PlayerTypes(0), 14, ComponentID::UNIT};
    check(manager.GetPairings().AddChild(parent, key) && manager.GetPairings().AddChild(key, child), "pairing");
    run(L, R"(
        assert(u:IsGreatPerson() and u:GetName() == 'LOC_PERSON')
        assert(gp:GetIndividualHash() == -60876 and gp:GetIndividual() == 0)
        assert(gp:GetClass() == 3 and gp:GetActionCharges() == 11)
        local ids = u:GetFormationUnitIDs()
        assert(#ids == 2 and ids[1].id == 31337 and ids[2].player == 0 and ids[2].type == 1)
        assert(#u:GetFormationUnits() == 1 and u:GetFormationUnits()[1] == u)
        assert(u:GetParentID().id == 12 and u:GetChildIDs()[1].id == 14)
    )");
    manager.GetPairings().RemoveChild(key, child);
    manager.GetPairings().RemoveChild(parent, key);
    unit.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(99), GameCore::GreatPersonClassTypes(3), 11);
    run(L, "assert(not pcall(gp.GetIndividualHash, gp) and u:GetName() == 'Veteran')");
    unit.EditGreatPerson().Reset();
    unit.hero_class = -1;
    unit.veteran_name.clear();
    formation.members.erase(formation.members.begin());
    formation.moved_into_zoc = false;
    moving.activity = SkipTurn::awake;
    context.skip_id = 1;
    context.move_to_id = 0;
    moving.SetNeedsAttention(true);
    UnitMaintenance maintenance{turn};
    RangedOperations::Actor ranged{operations, maintenance, {f.grants.GetExperience(unit)}};
    RangedOperations::Actor* actors[]{&ranged};
    host.rangedActors = actors;
    ranged.anti_air_modifier = 5;
    unit.health.anti_air_combat = 19;
    run(L, R"(
        assert(u:GetAntiAirCombat() == 24)
        assert(u:IsReadyToMove() and u:IsReadyToAutomate() and u:IsReadyToSelect())
        assert(select('#', u:GetOperationParameter()) == 0)
    )");
    auto params = std::make_shared<GameCore::SharedParameters::SingleLocation>();
    params->target = {2, 1};
    unit.operations.queue.emplace_back(SkipTurn::Operation{0, 45, params}, 17);
    run(L, R"(
        assert(u:HasPendingOperations() and not u:IsReadyToMove())
        assert(not u:IsReadyToAutomate() and not u:IsReadyToSelect())
        assert(u:GetOperationType() == 0x580f2f68)
        assert(u:GetOperationParameter(0x513d5f37) == u:GetOperationType())
        assert(u:GetOperationParameter(0xb7da8da) == u:GetOperationType())
        assert(u:GetOperationParameter(0x7d835547) == 45 and u:GetOperationParameter(-1484526924) == 17)
        local x,y = u:GetOperationParameter(0x2e3e9c6c)
        assert(x == 2 and y == 1 and select('#', u:GetOperationParameter('BAD')) == 0)
    )");
    unit.operations.queue.front().runtime_id = 88;
    run(L, "assert(select('#', u:GetOperationParameter(0x7d835547)) == 0)");
    GameCore::Context::Globals::ms_pkCurrentContext = nullptr;
    run(L, "assert(not pcall(u.GetOperationType, u))");
    unit.operations.queue.clear();
    moving.SetNeedsAttention(false);

    const Hash religions[]{GameCore::Utilities::MakeHash("FAITH_A"), GameCore::Utilities::MakeHash("FAITH_B")};
    f.religions.religion_hashes = religions;
    run(L, R"(
        local r = u:GetReligion()
        assert(r == u:GetReligion() and not pcall(r.GetReligionType, u))
        assert(select('#', r:SetReligionType('FAITH_B')) == 0 and r:GetReligionType() == 1)
        r:SetReligionType()
        assert(r:GetReligionType() == 1)
        r:SetReligionType('BAD')
        assert(r:GetReligionType() == -1)
        r:SetReligionType(0)
        assert(r:GetReligionType() == 0)
        r:ChangeReligiousStrength('14')
        r:ChangeSpreadCharges(3)
        r:ChangeReligiousHealCharges(-2)
        r:ChangeNWDeferredCharges(7)
        assert(r:GetReligiousStrength() == 14 and r:GetSpreadCharges() == 3)
        assert(r:GetReligiousHealCharges() == -2 and r:GetNWDeferredCharges() == 7)
        assert(select('#', r:SetInitiationYield(4)) == 0)
        r:SetInitiationAmount('8')
        assert(r:GetInitiationYield() == 4 and r:GetInitiationAmount() == 8)
        r:SetEvictPercent(56)
        r:ChangeEvictPercent(-1)
        r:SetForeignSpreadModifier(-7)
        r:ChangeForeignSpreadModifier(3)
        assert(r:GetEvictPercent() == 55 and r:GetForeignSpreadModifier() == -4)
        r:SetConvertsBarbarians(0)
        r:SetNoForeignSpread(true)
        r:SetRelicUponDeath(6)
        assert(r:IsConvertsBarbarians() and r:IsNoForeignSpread() and r:IsRelicUponDeath() == 6)
        r:SetNoForeignSpread(nil)
        assert(not r:IsNoForeignSpread())
    )");
    check(moving.religion == 0 && moving.religious_strength == 14 && unit.religion.GetSpreadCharges() == 3,
          "live religion state");
    check(f.charges == std::vector<std::pair<int, int>>{{0, 7}, {3, 0}, {-2, 0}}, "charge reports");
    auto& band = unit.EditRockBand();
    band.ChangeAlbumSales(12);
    player.ChangeRockBandAlbumSalesModifier(3);
    band.ChangeLevel(2);
    band.ChangeMaxLevel(true);
    lua::IUnitRockBand::Push(L, &band);
    lua_setfield(L, lua::detail::globals, "band");
    run(L, R"(
        assert(band:GetLevel() == 3 and band:GetAlbumSales() == 15)
        assert(band:IsMaxLevel() and not band:IsMaxPromotions())
    )");
    band.parent = {};
    run(L, "assert(band:GetAlbumSales() == 12)");
    check(initialDraws == f.gameplay.calls, "unit Lua methods changed gameplay RNG");

    run(L, R"(
        assert(select('#', UnitManager.PlaceUnit(u, 2, 1)) == 0)
        assert(u:GetX() == 2 and u:GetY() == 1 and u:GetMovesRemaining() == 0)
        UnitManager.RestoreMovement(u)
        assert(select('#', UnitManager.MoveUnit(u, 2, 1)) == 0)
        assert(u:GetMovesRemaining() == 0)
    )");
    const auto& residents = f.grants.occupants.GetUnits({2, 1}, unit.layer);
    check(std::ranges::find(residents, ComponentID{PlayerTypes(0), unit.id, ComponentID::UNIT}) != residents.end(), "live occupancy");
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
    check(!manager.EditUnit({PlayerTypes(0), id, ComponentID::UNIT}) && player.units.size() == 2, "immediate kill");
}
} // namespace

int main() {
    try { exercise(); }
    catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
