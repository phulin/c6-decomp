#include "GameCore/Player/Religion.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Database/Sqlite.hpp"
#include "DefinitionContext.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "Simulation/Religion/City.hpp"
#include "GameCore/Game/Religion.hpp"
#include "Simulation/Religion/Types.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameCore/City/Growth.hpp"
#include "RequirementFixture.hpp"
#include "GameEffects/Requirements/Religion.hpp"
#include "GameCore/Player/Processor.hpp"

#include <array>
#include <iostream>
#include <stdexcept>

extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
}

namespace {
using namespace Simulation;
using namespace Simulation::Requirements;
using Simulation::Religion::Id;

void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

Object object(Id id) { return std::make_shared<ModifierObject>(id); }

struct Fixture : Simulation::Religion::Effects {
    Simulation::Map::LiveCityMap map{8, 8, false, false};
    World::Religion world;
    GameCore::Game::Religion game{map, *this};
    ReligionSignals signals;
    GameCore::Player::Religion a{0}, b{1}, minor{62}, last{63};
    City city{3, 0};
    Simulation::Religion::CityView v1{city, a, {1, 1}}, v2{city, a, {1, 2}}, v3{city, b, {2, 3}};
    GameCore::City::Religion first{&v1}, second{&v2}, foreign{&v3};
    std::array<GameCore::City::Religion*, 3> cities{&first, &second, &foreign};
    ReligionCity one{70, &first}, two{71, &second}, other{70, &foreign};
    Object belief = object(286), religion_key = object(80), town = object(81), team = object(82);
    Object receiver = object(0), founder = object(1);
    ReligionKey key{1, 3};
    std::array<Id, 2> members{62, 1};
    ReligionQueries queries{
        signals, world, &game, 10,
        [](const Object& o) -> std::optional<Id> {
            if (!o || o->GetInstanceId() >= 64) return {};
            return o->GetInstanceId();
        },
        [&](Id id) -> const GameCore::Player::Religion* {
            for (auto* p : {&a, &b, &minor, &last}) if (p->id == id) return p;
            return nullptr;
        },
        [&](const Object& o) { return o == town ? &one : nullptr; },
        [&](const Object& o) { return o == religion_key ? std::optional{key} : std::nullopt; },
        [&](const Object& o) { return o == belief ? std::optional{15} : std::nullopt; },
        [&](const Object& o) -> std::span<const Id> {
            if (o == team) return members;
            return {};
        }
    };
    Fixture() {
        game.ever_alive_cities = cities;
        game.alive_cities = cities;
    }
    Parameters params(Object context, Object subject) {
        return {std::make_shared<GameEffects::SimpleRequirementDefinition>(), context, subject};
    }
    void add_religion(Id type = 3) { game.religions.Edit().push_back({type, 1, {2, 3}, false, 8}); }
    void CityChangedReligion(GameCore::City::Religion& row, Id old, Id current) override {
        for (auto* c : {&one, &two, &other})
            if (c->faith == &row) signals.conversion.Emit(c, old, current);
    }
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void ReportReligion(const GameCore::City::Religion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override {
        return 0;
    }
};

void pantheons() {
    Fixture f;
    f.a.SetPantheon(15, f.world);
    // pantheon-callbacks-after.json, leaf states and enclosing set states.
    struct Row { Id player, leaf, set; };
    constexpr Row recorded[]{{0, 0, 0}, {1, 1, 1}, {62, 1, 1}, {63, 1, 1}};
    for (const auto row : recorded) {
        auto leaf = std::make_shared<GameEffects::Requirements::PlayerHasPantheon>(f.queries);
        const auto subject = object(row.player);
        check(leaf->Initialize(f.params(f.belief, subject)) && leaf->Test() == row.leaf &&
              leaf->GetState() == row.leaf, "recorded pantheon leaf");
        GameEffects::RequirementSets::TestAll all;
        auto def = std::make_shared<GameEffects::SimpleRequirementSetDefinition>();
        def->members = {"player_has_pantheon"};
        check(all.Initialize({def, f.belief, subject, [&](auto&&...) { return leaf; }}) &&
              all.GetState() == row.set, "recorded pantheon set");
    }

    GameEffects::Requirements::PlayerHasPantheon player{f.queries};
    check(player.Initialize(f.params(f.belief, f.receiver)), "pantheon owner");
    f.a.SetPantheon(7, f.world);
    f.signals.pantheon.Emit(&f.other, 9, 10);
    check(player.IsMet(), "foreign city ignored");
    f.signals.pantheon.Emit(&f.two, 9, 10);
    check(!player.IsMet(), "player uses owner and ignores both belief parameters");
    f.a.SetPantheon(15, f.world);
    player.OnCityChangedPantheon(&f.one, 7, 15);
    check(player.IsMet(), "direct pantheon invalidation");
    check(player.Initialize(f.params(f.belief, object(9))) && player.Test() == GameEffects::NotMet,
          "missing player");
}

struct PantheonEvents : Simulation::Religion::PantheonEffects {
    bool CanTrain(unsigned, Id) override { return false; }
    bool CanConstruct(unsigned, Id) override { return false; }
    Id PurchaseCost(unsigned, Simulation::Religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, Simulation::Religion::FaithItem, Id) override {}
    void Notify(Id, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, Simulation::Religion::FaithReport) override {}
    void BeliefAdded(Id, Id, Id) override {}
    void CityPantheonChanged(GameCore::City::Religion&, Id, Id) override {}
    void ReportPantheon(Id, Id) override {}
    void PantheonFounded(Id, Id) override {}
};

// tests/city_faith.py passes owner data and references only. Compute fresh states
// with the stock requirement definitions and retain each leaf for the whole run.
void captured_faith(Test::ConstructionFixture& f, Modifiers::Events::Objects& objects,
                    GameEffects::RequirementSystem& system) {
    Modifiers::Objects held;
    for (int i = 0; i < 264; ++i) {
        int key;
        std::string kind;
        check(bool(std::cin >> key >> kind), "faith object");
        objects.pool.SetNextInstanceId(key);
        if (kind == "Belief") {
            int belief, founder, type;
            check(bool(std::cin >> belief >> founder >> type), "belief reference");
            held.push_back(objects.MakeObject(belief, founder, type));
        } else {
            unsigned id;
            int owner, pantheon, majority, size;
            bool all;
            check(kind == "City" && bool(std::cin >> owner >> id >> pantheon >> all >> majority >> size),
                  "city religion");
            f.processor.players.at(owner).valid = true;
            f.game.player_to_index[owner] = f.game.player_to_id[owner] = f.game.players[owner].id = owner;
            auto& player = f.grants.State(owner).religion;
            player.SetPantheon(pantheon, f.faith);
            player.SetGainsAllFollowerBeliefs(all);
            auto& city = f.cities.players[owner].cities.try_emplace(id, WorkerCityID{owner, id}, player).first->second;
            city.districts.world = &f.cities;
            city.faith.majority = majority;
            for (int j = 0; j < size; ++j) {
                int type, count;
                check(bool(std::cin >> type >> count), "city followers");
                city.faith.entries.push_back({GameCore::ReligionTypes(type), count, 0, false});
            }
            held.push_back(objects.MakeObject(&city));
        }
        check(held.back() && held.back()->GetInstanceId() == key, "object identity");
    }
    std::vector<Leaf> leaves;
    for (int i = 0; i < 4655; ++i) {
        std::string name;
        int context, subject;
        check(bool(std::cin >> name >> context >> subject), "city requirement");
        auto leaf = system.GetRequirement(objects.pool.FindObject(context), objects.pool.FindObject(subject), name);
        check(leaf && leaf->IsActive(), "stock city requirement");
        std::cout.put(char(leaf->GetState()));
        leaves.push_back(leaf);
    }
    check(system.GetAllRequirements().size() == leaves.size(), "distinct city requirements");
}

void city_religion(const char* database = nullptr) {
    using GameCore::Context::Globals;
    using GameEffects::Requirements::CityFollowsPantheon;
    using GameEffects::Requirements::CityFollowsReligion;
    struct Restore {
        GameCore::Context::Instance* context = Globals::GetContext();
        GameCore::Game::Instance* game = Globals::GetGame();
        ~Restore() {
            Globals::ms_pkCurrentContext = context;
            Globals::ms_pkCurrentGame = game;
        }
    } restore;
    Components::Context parent;
    Components::Game components{parent, {}};
    GameCore::Game::Instance active;
    auto fixture = std::make_unique<Test::ConstructionFixture>();
    auto& f = *fixture;
    sqlite3* raw = nullptr;
    if (database) check(!sqlite3_open_v2(database, &raw, 1, nullptr), "open gameplay database");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    auto catalog = std::make_unique<Test::DefinitionContext>(f.game);
    if (database) catalog->context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    active.components = f.game.components = &components;
    Globals::ms_pkCurrentGame = &active;
    Modifiers::Events::Objects objects{f.cities, f.yields, {}};
    Modifiers::EffectBindings bindings;
    bindings.objects = &objects;
    GameEffects::Instance effects{objects.pool, std::move(bindings)};
    active.effects = &effects;
    auto& system = effects.GetRequirementSystem();
    if (database) return captured_faith(f, objects, system);
    for (int id : {0, 1}) {
        f.game.player_to_index[id] = f.game.players[id].id = id;
        f.processor.players[id].valid = true;
        f.grants.State(id);
    }
    f.city.districts.world = &f.cities;
    f.city.city.population = 3;
    GameCore::City::Religion* rows[]{&f.city.faith};
    f.religions.ever_alive_cities = rows;
    f.religions.religions.Edit().push_back({3, 1, {2, 3}, false, 8});
    check(system.library.GetRequirementFactoryByType(GameCore::Utilities::MakeHash(CityFollowsPantheon::GetTypeName())) &&
          system.library.GetRequirementFactoryByType(GameCore::Utilities::MakeHash(CityFollowsReligion::GetTypeName())),
          "native city faith factories");
    auto& signals = effects.GetSignals();
    const auto city = objects.MakeObject(&f.city);
    const auto pantheon = objects.MakeObject(15, 0, 0);
    const auto belief = objects.MakeObject(7, 1, 3);
    const auto player = objects.MakeObject(&f.game.players[1]);
    const auto p = std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "REQUIRES_CITY_FOLLOWS_PANTHEON", GameCore::Utilities::MakeHash(CityFollowsPantheon::GetTypeName()));
    const auto r = std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "REQUIRES_CITY_FOLLOWS_RELIGION", GameCore::Utilities::MakeHash(CityFollowsReligion::GetTypeName()));
    system.AddRequirementDefinition(p);
    system.AddRequirementDefinition(r);
    auto local = std::dynamic_pointer_cast<CityFollowsPantheon>(system.GetRequirement(pantheon, city, p->id));
    auto by_type = std::dynamic_pointer_cast<CityFollowsReligion>(system.GetRequirement(belief, city, r->id));
    auto by_founder = std::dynamic_pointer_cast<CityFollowsReligion>(system.GetRequirement(player, city, r->id));
    check(local && by_type && by_founder && local->IsActive() && !local->IsMet() &&
          by_type->IsActive() && !by_type->IsMet() && !by_founder->IsMet() && by_type != by_founder,
          "registered city requirements activate with distinct contexts");

    auto& owner = f.grants.State(0).religion;
    std::uint32_t hashes[16]{};
    f.religions.beliefs.hashes = hashes;
    PantheonEvents events;
    f.religions.FoundPantheon(owner, 15, f.faith, events);
    check(local->IsMet() && local->Test() == GameEffects::Met, "founding dispatches pantheon");
    GameCore::City::Instance other{{1, 43}, f.grants.State(1).religion};
    owner.SetPantheon(7, f.faith);
    signals.city_changes_pantheon.Emit(&other, 15, 7);
    check(local->IsMet(), "different city ignored");
    GameCore::City::Instance same{{1, 42}, f.grants.State(1).religion};
    signals.city_changes_pantheon.Emit(&same, 9, 10);
    check(!local->IsMet(), "city ID alone matches and event values are ignored");

    owner.SetGainsAllFollowerBeliefs(true);
    f.city.faith.entries.push_back({GameCore::ReligionTypes(3), 1, 50, false});
    signals.city_changes_religion.Emit(&other, -1, 3);
    check(!by_type->IsMet(), "different city ID");
    signals.city_changes_religion.Emit(&same, -1, 3);
    check(by_type->IsMet() && !by_founder->IsMet(), "minority applies only to religion interface");
    owner.SetGainsAllFollowerBeliefs(false);
    signals.city_changes_religion.Emit(&f.city, -1, -1);
    check(!by_type->IsMet(), "ordinary followers require majority");
    f.city.faith.AddReligiousPressure(3, 25600, 1, f.religions);
    check(by_type->IsMet() && by_founder->IsMet(), "pressure updates both requirements");
    by_type->ForceState(GameEffects::NotMet);
    check(!by_type->IsMet() && by_type->Test() == GameEffects::Met, "restored cache and fresh evaluation can differ");
    signals.city_changes_religion.Emit(&f.city, 3, 3);
    check(by_type->IsMet(), "same majority event refreshes cached state");
    f.city.faith.AddReligiousPressure(2, 256000, 1, f.religions);
    check(!by_type->IsMet() && !by_founder->IsMet(), "conversion away invalidates both");
    check(local->Initialize({effects, p, {}, city}) && local->Test() == GameEffects::NotMet &&
          by_type->Initialize({effects, r, belief, {}}) && by_type->Test() == GameEffects::NotMet,
          "missing interfaces");
    local.reset();
    by_type.reset();
    by_founder.reset();
    check(signals.city_changes_pantheon.Empty() && signals.city_changes_religion.Empty(),
          "reinitialization and final release disconnect city signals");
}

void founders() {
    Fixture f;
    auto p = f.params(f.receiver, f.founder);
    GameEffects::Requirements::FoundedNoReligion context{f.queries};
    GameEffects::Requirements::PlayerFoundedNoReligion subject{f.queries};
    GameEffects::Requirements::PlayerFoundedReligionWithBelief belief{f.queries, 7};
    check(context.Initialize(p) && subject.Initialize(p) && belief.Initialize(p) &&
          subject.Test() == GameEffects::RequirementState::Met && context.Test() == GameEffects::RequirementState::Met && belief.Test() == GameEffects::RequirementState::NotMet,
          "before founding");
    f.add_religion();
    f.signals.founded.Emit(62, 11);
    check(context.GetState() == GameEffects::RequirementState::Met && subject.GetState() == GameEffects::RequirementState::NeverMet, "subject only, any founding");
    f.game.religions.Edit().push_back({0, 0, {1, 1}});
    context.OnReligionFounded(1, 3);
    subject.OnReligionFounded(1, 3);
    check(context.GetState() == GameEffects::RequirementState::NeverMet, "type zero counts as founded");
    f.game.religions.Edit().front().beliefs = {GameCore::BeliefTypes{2}, GameCore::BeliefTypes{7}};
    f.signals.belief_added.Emit(1, 3, 2);
    check(!belief.IsMet(), "unrelated belief");
    f.signals.belief_added.Emit(62, 0, 7);
    check(belief.IsMet(), "matching belief only");
    f.queries.game = nullptr;
    belief.OnBeliefAddedToReligion(1, 3, 7);
    check(!belief.IsMet(), "game missing");
    f.queries.game = &f.game;
    check(subject.Initialize(f.params({}, {})) && context.Initialize(f.params({}, {})) &&
          subject.Test() == GameEffects::RequirementState::Met && context.Test() == GameEffects::RequirementState::Met, "missing subject or context");

    Test::ConstructionFixture world;
    Modifiers::Events::Objects objects{world.cities, world.yields, {}};
    GameEffects::Instance effects{objects.pool};
    for (int id : {0, 1}) {
        world.game.player_to_index[id] = world.game.players[id].id = id;
        world.processor.players[id].valid = true;
        world.grants.State(id);
    }
    world.religions.ever_alive_cities = f.cities;
    world.religions.religions.Edit().push_back({3, 1, {2, 3}, false, 8});
    auto belief_object = objects.MakeObject(7, 1, 3);
    auto player = objects.MakeObject(&world.game.players[1]);
    using Founder = GameEffects::Requirements::PlayerIsReligionFounder;
    Test::CheckFreshRequirement(Founder{});
    Founder founder;
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "FOUNDER", GameCore::Utilities::MakeHash(Founder::GetTypeName()));
    auto& system = effects.GetRequirementSystem();
    system.AddRequirementDefinition(def);
    auto leaf = system.GetRequirement(belief_object, player, def->id);
    check(std::dynamic_pointer_cast<Founder>(leaf) && leaf->IsMet(), "registered founder requirement");
    check(founder.Initialize({effects, def, belief_object, player}) && founder.Test() == GameEffects::RequirementState::AlwaysMet,
          "native founder");
    check(f.b.IsReligionCreatedBy(3, 1, f.game) && !f.b.IsReligionCreatedBy(3, 2, f.game) &&
          !f.b.IsReligionCreatedBy(4, 1, f.game) && !f.last.IsReligionCreatedBy(3, 1, f.game),
          "type and founder must both match");
    check(founder.Initialize({effects, def, belief_object, objects.MakeObject(&world.game.players[0])}) && founder.Test() == GameEffects::RequirementState::NeverMet,
          "different owner");
    world.grants.State(0).religion.SetFounderBeliefOfMajorityReligion(true);
    f.first.majority = 3;
    check(founder.Test() == GameEffects::RequirementState::NeverMet, "half is insufficient");
    f.second.majority = 3;
    check(founder.Test() == GameEffects::RequirementState::AlwaysMet, "majority founder benefit");
    world.grants.State(0).religion.SetFounderBeliefOfMajorityReligion(false);
    check(founder.Test() == GameEffects::RequirementState::NeverMet, "founder benefit disabled");
}

void majorities() {
    Fixture f;
    f.add_religion();
    GameEffects::Requirements::PlayerFoundedOurReligion founded{f.queries};
    GameEffects::Requirements::PlayerMajorityReligionIsOwner team{f.queries};
    check(founded.Initialize(f.params(f.receiver, f.founder)) &&
          team.Initialize(f.params(f.team, f.receiver)), "majority subscriptions");
    f.first.majority = f.second.majority = 3;
    f.signals.conversion.Emit(nullptr, 2, 3);
    f.signals.conversion.Emit(&f.other, 2, 3);
    check(!team.IsMet() && !founded.IsMet(), "unrelated owner");
    f.signals.conversion.Emit(&f.one, 2, 4);
    check(team.IsMet() && !founded.IsMet(), "founder filter but unconditional team retest");
    f.signals.conversion.Emit(&f.one, 2, 3);
    check(founded.IsMet(), "matching current religion");
    f.members[1] = 0;
    team.OnCityChangedReligion(&f.one, 2, 3);
    check(!team.IsMet(), "founder outside owner team");
    f.second.majority = -1;
    founded.OnCityChangesReligion(&f.two, 3, -1);
    check(!founded.IsMet() && team.Test() == GameEffects::RequirementState::NotMet, "matching outgoing religion");
    f.game.religions.Edit().clear();
    check(founded.Test() == GameEffects::RequirementState::NotMet, "both absent do not match");
}

void reception() {
    Fixture f;
    const auto p = f.params(f.receiver, f.founder);
    GameEffects::Requirements::PlayerReligionReceived yes{f.queries};
    GameEffects::Requirements::PlayerReligionNotReceived no{f.queries, 3 * 256 + 255};
    check(yes.Initialize(p) && no.Initialize(p) && !yes.IsMet() && !no.IsMet(), "no founder");
    f.add_religion(0);
    check(yes.Test() == GameEffects::RequirementState::NotMet && no.Test() == GameEffects::RequirementState::NotMet, "pantheon ignored");
    f.game.religions.Edit().front().type = 3;
    check(no.Test() == GameEffects::RequirementState::NotMet, "delay pending");
    f.queries.turn = 11;
    check(no.Test() == GameEffects::RequirementState::Met && !no.IsMet(), "whole delay reached, no turn subscription");
    f.foreign.majority = 3;
    f.signals.conversion.Emit(&f.other, 1, 3);
    check(!no.IsMet() && !yes.IsMet(), "founder city ignored");
    f.signals.conversion.Emit(&f.one, -1, 2);
    check(no.IsMet() && !yes.IsMet(), "context city triggers retest");
    f.second.AddReligiousPressure(3, 25600, 1, f.game);
    check(!no.IsMet() && yes.IsMet() && f.a.GetReligionInMajorityOfCities(f.game) == -1,
          "single city conversion received through live signal");
    f.second.majority = -1;
    yes.OnCityChangedReligion(&f.two, 3, -1);
    no.OnCityChangedReligion(&f.two, 3, -1);
    check(no.IsMet() && !yes.IsMet(), "conversion lost");
    f.queries.turn = 7;
    GameEffects::Requirements::PlayerReligionNotReceived negative{f.queries, -1};
    check(negative.Initialize(p) && negative.Test() == GameEffects::RequirementState::Met, "negative Q8 shift");
}

void test_constructors() {
    Fixture f;
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::CityFollowsPantheon{});
    CheckFreshRequirement(GameEffects::Requirements::CityFollowsReligion{});
    CheckFreshRequirement(GameEffects::Requirements::FoundedNoReligion(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::PlayerFoundedOurReligion(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::PlayerFoundedReligionWithBelief(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasPantheon(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::PlayerMajorityReligionIsOwner(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::PlayerReligionNotReceived(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::PlayerReligionReceived(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::PlayerFoundedNoReligion(f.queries));
}

} // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 3 && std::string_view(argv[1]) == "--archive") {
            city_religion(argv[2]);
            return 0;
        }
        test_constructors();
        pantheons();
        city_religion();
        founders();
        majorities();
        reception();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
