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

namespace {
using namespace Simulation;
using namespace Simulation::Requirements;
using Simulation::Religion::Id;

void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

Object object(Id id) { return std::make_shared<ModifierObject>(id); }

struct Fixture : Simulation::Religion::Effects {
    GameCore::Map::IInstance map{8, 8, false, false};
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
    GameEffects::Requirements::CityFollowsPantheon city{f.queries};
    check(player.Initialize(f.params(f.belief, f.receiver)) &&
          city.Initialize(f.params(f.belief, f.town)) && city.Test() == GameEffects::RequirementState::Met, "active pantheon");
    f.a.SetPantheon(7, f.world);
    f.signals.pantheon.Emit(&f.other, 9, 10);
    check(player.IsMet() && !city.IsMet(), "city ID alone matches despite foreign owner");
    f.signals.pantheon.Emit(&f.two, 9, 10);
    check(!player.IsMet() && !city.IsMet(), "player uses owner and ignores both belief parameters");
    f.a.SetPantheon(15, f.world);
    player.OnCityChangedPantheon(&f.one, 7, 15);
    city.OnCityChangedPantheon(&f.one, 7, 15);
    check(player.IsMet() && city.IsMet(), "direct pantheon invalidation");
    check(player.Initialize(f.params(f.belief, object(9))) && player.Test() == GameEffects::RequirementState::NotMet &&
          city.Initialize(f.params({}, f.town)) && city.Test() == GameEffects::RequirementState::NotMet, "missing interfaces");
}

void city_religion() {
    Fixture f;
    f.add_religion();
    GameEffects::Requirements::CityFollowsReligion by_type{f.queries}, by_founder{f.queries};
    check(by_type.Initialize(f.params(f.religion_key, f.town)) &&
          by_founder.Initialize(f.params(f.founder, f.town)), "city conditions");
    f.a.SetGainsAllFollowerBeliefs(true);
    f.first.entries.push_back({GameCore::ReligionTypes(3), 1, 50, false});
    f.signals.conversion.Emit(&f.two, -1, 3);
    check(!by_type.IsMet(), "different city ID");
    f.signals.conversion.Emit(&f.other, -1, 3);
    check(by_type.IsMet() && !by_founder.IsMet(), "minority followers apply only to religion interface");
    f.a.SetGainsAllFollowerBeliefs(false);
    check(by_type.Test() == GameEffects::RequirementState::NotMet, "without modifier require majority");
    f.first.majority = 3;
    by_founder.OnCityChangedReligion(&f.one, -1, 3);
    check(by_founder.IsMet() && by_type.Test() == GameEffects::RequirementState::Met, "player and religion match");
    f.one.faith = nullptr;
    check(by_founder.Test() == GameEffects::RequirementState::NotMet && by_type.Test() == GameEffects::RequirementState::NotMet, "missing city");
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
    f.game.religions.Edit().front().beliefs = {2, 7};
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
    CheckFreshRequirement(GameEffects::Requirements::CityFollowsPantheon(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::CityFollowsReligion(f.queries));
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

int main() {
    try {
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
