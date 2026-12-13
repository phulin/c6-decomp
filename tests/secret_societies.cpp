#include "c6/secret_societies.hpp"

#include "c6/capabilities.hpp"
#include "c6/dismissal_commands.hpp"
#include "c6/envoy_orders.hpp"
#include "c6/gossip.hpp"
#include "c6/governors.hpp"
#include "c6/player_events.hpp"
#include "c6/village.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>
#include <tuple>

namespace {
using namespace c6;
using namespace c6::secret_societies;
namespace init = c6::initialization;
using Ids = std::vector<Id>;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

constexpr Id minor = 3;
constexpr PlotCoord capital{6, 5}, origin{2, 3}, elsewhere{8, 6};
constexpr auto invalid = PlotCoord::Default();

governors::Rules governor_rules() {
    governors::Rules rules;
    rules.governors.resize(2);
    rules.promotions.resize(5);
    rules.governors[0].societies = {0};
    rules.governors[0].promotions = {0, 1, 2};
    rules.governors[1].societies = {2};
    rules.governors[1].promotions = {3, 4};
    rules.promotions[0].base = rules.promotions[3].base = true;
    rules.promotions[1] = {false, {0}, {2}};
    rules.promotions[2] = {false, {1}, {2}};
    rules.promotions[4] = {false, {3}, {1}};
    return rules;
}

struct Fixture : test::ConstructionFixture {
    capabilities::Manager caps;
    diplomacy::DiplomaticRelations relations{4};
    diplomacy::PlayerDiplomacy dip[4];
    influence::PlayerInfluence influence[4];
    dismissal_commands::Player levy[4];
    influence::EnvoyOrders orders{relations};
    governors::Rules rules = governor_rules();
    identity::Player ids[3]{{.id = 0}, {.id = 1}, {.id = 2}};
    identity::Context context{};
    governors::Governors titles[3]{{ids[0], context, rules}, {ids[1], context, rules},
                                   {ids[2], context, rules}};
    Manager m;
    std::vector<Notice> notices;
    std::vector<std::tuple<Hash, Id, Id>> reports;

    Fixture() {
        game.allocation = {0, 2, 1, minor};
        for (Id i : game.allocation) {
            auto& slot = config.slots[i];
            if (i == 0) slot.SetAsHuman();
            else slot.SetAsAI();
            slot.level = i == minor ? contact::minor : init::major;
            game.players[i].id = i;
            game.players[i].ever_alive = true;
            processor.players[i].alive = processor.players[i].valid = true;
            dip[i].player = i;
            relations.players[i] = &dip[i];
            levy[i].level = influence::CivilizationLevel{i != minor, i == minor};
            const auto kind = i == minor ? influence::Kind::minor : influence::Kind::major;
            orders.players.emplace(i, influence::EnvoyPlayer{influence[i], levy[i], kind});
            if (i != minor) {
                m.governors[i] = &titles[i];
                titles[i].societies = &m;
            }
        }
        game.grants = &grants;
        game.InitializeLists();
        game.SetCurrentGameTurn(23);
        game.players[minor].capital = capital;
        game.capability_manager = &caps;
        caps.Initialize(capabilities::Rules{{capability}});
        orders.alive = game.lists.alive;
        orders.BindGame(game);
        m.parent = &game;
        m.rules = &rules;
        m.plots = &yields;
        m.relations = &relations;
        m.definitions = {Definition{0, 100}, std::nullopt, Definition{1, 0, 100},
                         Definition{-1, 0, 0, 100}, Definition{-1, 0, 0, 0, 100}};
        m.notify = [&](Notice n) { notices.push_back(n); };
        m.report = [&](Hash h, Id player, Id type) { reports.emplace_back(h, player, type); };
        m.Initialize();
    }
};

void component() {
    Fixture f;
    f.m.Uninitialize();
    auto& signals = f.game.GetSignals();
    {
        components::Context context;
        components::XP2Game registry{context, [](auto, auto) -> components::Factory {
            return [] { return std::make_unique<components::Component>(); };
        }};
        registry.RegisterComponents();
        check(registry.society_index == 23 && registry.society_hash == init::MakeHash("SecretSocietyManager") &&
              !Manager::Edit(registry) && !Manager::Get(registry), "registry before creation");
        Manager::RegisterComponent(registry, "SecretSocietyManager", [&] {
            auto manager = Manager::CreateComponent();
            check(!manager->GetParent() && manager->societies.empty() && manager->archive_id == 0x59ffff,
                  "manager defaults");
            manager->parent = &f.game;
            return manager;
        });
        registry.CreateComponents();
        auto* manager = Manager::Edit(registry);
        check(manager && Manager::Get(registry) == manager && manager->EditParent() == &f.game &&
              manager->GetParent() == &f.game && registry.factories.size() == 34, "registry identity");
        manager->Initialize();
        check(!signals.governor_appointed.Empty() && !signals.game_era_changed.Empty() &&
              !signals.find_wonder.Empty() && !signals.improvement_destroyed_by_unit.Empty() &&
              !signals.gave_influence_token.Empty() && !signals.unit_trigger_goody_hut.Empty() &&
              !signals.diplomatic_visibility_changed.Empty(), "seven subscriptions");
    }
    check(signals.governor_appointed.Empty() && signals.game_era_changed.Empty() &&
          signals.find_wonder.Empty() && signals.improvement_destroyed_by_unit.Empty() &&
          signals.gave_influence_token.Empty() && signals.unit_trigger_goody_hut.Empty() &&
          signals.diplomatic_visibility_changed.Empty(), "destruction releases handles");
}

void lifecycle() {
    Fixture f;
    auto& m = f.m;
    SecretSociety empty, typed{2};
    check(empty.type == -1 && typed.type == 2 && empty.turn == -1 && typed.turn == -1 &&
          empty.location == invalid && typed.location == invalid && typed.members.empty() &&
          typed.aware.empty(), "society defaults");
    m.CreateSociety(2, origin);
    f.game.SetCurrentGameTurn(24);
    m.CreateSociety(2, elsewhere);
    check(m.GetSociety(2) && m.GetSociety(2) == m.EditSociety(2) && m.GetSociety(2)->turn == 23 &&
          m.GetSociety(2)->location == origin && !m.GetSociety(0) && !m.EditSociety(-1), "creation");
    m.CreateSociety(-1, invalid);
    check(m.societies.size() == 2 && !m.GetSociety(-1), "sentinel is stored but unsearchable");
    m.Reset();
    auto& s = f.game.GetSignals();
    check(m.societies.empty() && !s.find_wonder.Empty(), "reset keeps subscriptions");
    m.UnsubscribeFromSignals();
    s.find_wonder.Emit(0, 1, origin);
    check(s.find_wonder.Empty() && !f.gameplay.calls, "unsubscribed");
    m.SubscribeToSignals();
    m.SubscribeToSignals();
    f.m.definitions[2]->natural_wonder = 1;
    f.gameplay.Initialize(1);
    s.find_wonder.Emit(0, 1, origin);
    check(f.gameplay.calls == 1 && m.societies.empty(), "resubscribe replaces handles");
    m.CreateSociety(0, origin);
    m.Uninitialize();
    check(m.societies.empty() && s.find_wonder.Empty() && m.GetParent() == &f.game, "teardown");
    f.game.capability_manager = nullptr;
    m.Initialize();
    check(!m.IsActive() && s.find_wonder.Empty() && !m.IsAllowedToUse(0), "disabled capability");
    m.parent = nullptr;
    m.CreateSociety(0, origin);
    m.SubscribeToSignals();
    check(m.societies.empty() && s.find_wonder.Empty(), "detached manager");
}

void allowances() {
    Fixture f;
    auto& m = f.m;
    m.DiscoverSociety(0, 0, origin);
    m.JoinSociety(0, 0);
    f.caps.engine = [](Id player, Hash type) {
        check(type == capability, "allowance key");
        return player == 0 ? 2 : 0;
    };
    f.caps.Initialize(f.config);
    check(m.IsActive() && m.IsAllowedToUse(0) && m.IsAllowedToUse(1), "multiplayer human 2 and nonhuman");
    f.config.slots[1].SetAsHuman();
    check(!m.IsAllowedToUse(1), "human denied");
    m.AttemptDiscoverSociety(1, 0, invalid, 100);
    m.DiscoverSociety(1, 0, origin);
    check(!f.gameplay.calls && !m.IsAware(1, 0), "denial before draw or award");
    f.config.game_mode = 0xe9685ee7;
    f.game.SetLocalPlayer(0);
    check(!m.IsAllowedToUse(0) && !m.IsMember(0, 0) && m.IsAware(0, 0) &&
          m.GetNumPlayersInSociety(0) == 1, "single player allowance hides membership only");
    f.game.SetLocalPlayer(-1);
    check(m.IsAllowedToUse(1) && m.IsMember(0, 0), "no local player bypasses allowance");
    f.caps.Initialize(capabilities::Rules{{99}});
    check(!m.IsActive() && !m.IsAllowedToUse(0), "missing mode");
}

void discovery() {
    Fixture f;
    auto& m = f.m;
    std::vector<Hash> order;
    f.titles[0].events.report = [&](Hash event, auto...) {
        check(m.IsAware(0, 2) && f.titles[0].GetGovernorPoints() == 1, "awareness before title");
        order.push_back(event);
    };
    m.report = [&](Hash event, Id, Id) { order.push_back(event); };
    m.notify = [&](Notice n) {
        check(n.first == (n.society == 2) && n.recipient == 0, "first-discovery flag");
        order.push_back(n.type);
    };
    f.game.GetSignals().society_discovered.Subscribe([&](Id id, Id type) {
        check(id == 0 && m.IsAware(id, type), "discovery signal state");
        order.push_back(1);
    });
    m.DiscoverSociety(minor, 2, invalid);
    m.DiscoverSociety(0, -1, invalid);
    m.DiscoverSociety(0, 2, origin);
    m.DiscoverSociety(0, 2, elsewhere);
    m.DiscoverSociety(0, 0, elsewhere);
    check(order == std::vector<Hash>{0xda3ef23d, 0xeace7288, 0xc9d2ed78, 1, 0xeace7288, 0xc9d2ed78, 1} &&
          f.titles[0].points == 1 && !f.titles[0].HasTitleBeenConsidered() &&
          m.GetSociety(2)->location == origin && m.GetSociety(2)->aware == Ids{0} &&
          m.IsAwareOfAnySociety(0) && !m.IsAwareOfAnySociety(1) && !m.IsMemberOfAnySociety(0) &&
          f.titles[0].IsAwareOfSecretSociety(2) && !f.gameplay.calls, "one title, ordered signals, no roll");
}

void chance() {
    Fixture f;
    auto& m = f.m;
    m.AttemptDiscoverSociety(0, -1, origin, 100);
    m.AttemptDiscoverSociety(minor, 0, origin, 100);
    check(!f.gameplay.calls, "invalid attempts consume nothing");
    m.AttemptDiscoverSociety(0, 0, origin, -5);
    check(f.gameplay.calls == 1 && f.gameplay.seed == 0x3039 && !m.IsAware(0, 0), "zero still rolls");
    m.AttemptDiscoverSociety(0, 0, origin, 125);
    check(f.gameplay.calls == 2 && f.gameplay.seed == 0xd3dc167e && m.IsAware(0, 0), "upper clamp");
    m.AttemptDiscoverSociety(0, 0, origin, 100);
    check(f.gameplay.calls == 3 && f.gameplay.seed == 0xa70427df && f.notices.size() == 1,
          "direct attempts roll even on repeat");

    f.yields.plots.at(f.map.GetPlotIndex(origin)).continent = 7;
    f.yields.plots.at(f.map.GetPlotIndex(elsewhere)).continent = 7;
    m.CreateSociety(2, elsewhere);
    // One of three majors aware gives 33. The other society on this continent gives 30.
    // At 80 percent, (33 + 30) * 0.8 truncates to 50.
    f.gameplay.Initialize(37);
    m.AttemptDiscoverSociety(1, 0, origin, 80);
    check(f.gameplay.calls == 1 && f.gameplay.seed == 0x81a985fa && !m.IsAware(1, 0), "roll equals 50");
    f.gameplay.Initialize(72);
    m.AttemptDiscoverSociety(1, 0, origin, 80);
    check(f.gameplay.calls == 1 && f.gameplay.seed == 0x7fc63ee1 && m.IsAware(1, 0), "roll 49");
    m.CreateSociety(3, elsewhere);
    m.CreateSociety(4, elsewhere);
    f.gameplay.Initialize(75);
    m.AttemptDiscoverSociety(2, 0, origin, 100);
    check(!m.IsAware(2, 0), "two of three aware, clamped geography, roll 26");
    f.gameplay.Initialize(1);
    m.AttemptDiscoverSociety(2, 0, origin, 100);
    check(m.IsAware(2, 0), "roll 25, geography floor");
    f.gameplay.Initialize(28);
    m.AttemptDiscoverSociety(0, 0, origin, 100);
    check(f.gameplay.calls == 1 && f.notices.size() == 3 && !f.map_rng.calls, "no repeated discovery");
    f.game.lists.ever_majors = {0, 1, 2, 4, 5, 6, 7, 8, 9};
    m.EditSociety(0)->aware = {0, 1};
    f.gameplay.Initialize(19);
    m.AttemptDiscoverSociety(2, 0, invalid, 100);
    check(m.IsAware(2, 0) && f.gameplay.seed == 0xe1b80250,
          "Q8 truncates two ninths to 56, so roll 88 beats 89");
    m.EditSociety(0)->aware = {0, 1, 4, 5, 6, 7, 8, 9};
    f.gameplay.Initialize(14);
    m.AttemptDiscoverSociety(2, 0, invalid, 100);
    check(m.IsAware(2, 0), "awareness term floors at ten, roll 59");
    f.game.lists.ever_majors.clear();
    m.EditSociety(0)->aware.pop_back();
    f.gameplay.Initialize(35);
    m.AttemptDiscoverSociety(2, 0, invalid, 100);
    check(m.IsAware(2, 0) && f.gameplay.seed == 0xfe1ce920, "invalid plot and missing count default to 50 each");
}

void membership() {
    Fixture f;
    auto& m = f.m;
    check(m.GetSocietyMembership(0) == -1 && !m.GetNumPlayersInSociety(-1) &&
          m.AreMembersOfSameSociety(0, 1) == -1 && !m.IsKnownMemberOfDifferentSociety(0, 1),
          "no membership");
    m.JoinSociety(0, 0);
    m.DiscoverSociety(0, 1, origin);
    m.JoinSociety(0, 1);
    m.DiscoverSociety(0, 0, origin);
    m.JoinSociety(1, 0);
    m.JoinSociety(minor, 0);
    m.LeaveSociety(0, 0);
    check(!m.IsMemberOfAnySociety(0) && !m.GetNumPlayersInSociety(0),
          "missing society, definition, awareness or major");
    m.DiscoverSociety(1, 0, origin);
    f.relations.SetHasMet(0, 1, 2);
    f.notices.clear();
    f.reports.clear();
    Ids joined, left;
    f.game.GetSignals().society_joined.Subscribe([&](Id player, Id type) {
        check(m.IsMember(player, type) && f.notices.back().type == 0x5edb214e, "joined after notice");
        joined.push_back(player);
    });
    f.game.GetSignals().society_left.Subscribe([&](Id player, Id type) {
        check(type == 0 && std::get<0>(f.reports.back()) == 0x6de27f3d, "left after report");
        left.push_back(player);
    });
    m.JoinSociety(0, 0);
    m.JoinSociety(0, 0);
    m.JoinSociety(1, 0);
    check(joined == Ids{0, 1} && f.notices == std::vector<Notice>{{0x5edb214e, 0, 0},
          {0x5edb214e, 1, 0}, {0x918e668a, 0, 0, 1}} &&
          f.reports.size() == 2 && std::get<0>(f.reports[0]) == 0x83d6ba74,
          "existing met member receives join notice once");
    check(m.GetSocietyMembership(0) == 0 && m.IsMemberOfAnySociety(1) &&
          m.AreMembersOfSameSociety(0, 1) == 0 && !m.IsKnownMemberOfDifferentSociety(0, 1) &&
          m.GetNumPlayersInSociety(0) == 2, "same society type zero");
    f.relations.effects.same_society = [&](Id a, Id b) { return m.AreMembersOfSameSociety(a, b); };
    f.relations.points_society = 6;
    check(f.relations.GetAlliancePointsPerTurn(0, 1, {}) == 6, "live alliance bonus");
    m.DiscoverSociety(2, 2, origin);
    m.JoinSociety(2, 2);
    m.DiscoverSociety(0, 2, elsewhere);
    m.JoinSociety(0, 2);
    check(m.GetSocietyMembership(0) == 0 && m.IsKnownMemberOfDifferentSociety(0, 2) &&
          !m.IsKnownMemberOfDifferentSociety(2, 0) && m.AreMembersOfSameSociety(0, 2) == -1,
          "exclusive membership and directional knowledge");
    m.LeaveSociety(2, 0);
    m.LeaveSociety(1, 0);
    check(m.GetSociety(0)->members == Ids{0, 1}, "leaving from the tail preserves entry");
    m.LeaveSociety(0, 0);
    check(m.GetSociety(0)->members == Ids{1, 1} && m.GetNumPlayersInSociety(0) == 2 &&
          !m.IsMember(0, 0) && m.IsAware(0, 0) && left == Ids{1, 0} &&
          f.relations.GetAlliancePointsPerTurn(0, 1, {}) == 0, "compaction without erase");
}

void eras_and_choices() {
    Fixture f;
    auto& m = f.m;
    great_people::GreatPeople people;
    score::Eras scores;
    eras::GameEras world{f.game, people, f.techs, f.culture, scores};
    people.current_era = 0;
    auto& t = f.titles[0];
    t.game_eras = &world;
    check(!t.AppointGovernor(0), "no title");
    m.DiscoverSociety(0, 0, origin);
    check(!t.AppointGovernor(1) && t.AppointGovernor(0) && t.GetSecretSociety() == 0 &&
          t.GetGovernorPointsSpent() == 1 && !t.AppointGovernor(0), "external appointment joins");
    m.DiscoverSociety(0, 2, origin);
    t.ChangeGovernorPoints(1);
    check(!t.CanEarnPromotion(0, 1) && !t.CanAppointGovernor(1), "era and membership restrictions");
    governors::Instance g(f.rules);
    g.SetOwner(1);
    g.SetType(0);
    m.OnGovernorAppointed(nullptr);
    m.OnGovernorAppointed(&g);
    check(!m.IsMember(1, 0), "unaware appointment");
    m.DiscoverSociety(1, 0, origin);
    m.OnGovernorAppointed(&g);
    m.DiscoverSociety(2, 2, elsewhere);
    g.SetOwner(2);
    g.SetType(1);
    m.OnGovernorAppointed(&g);
    check(m.IsMember(1, 0) && m.IsMember(2, 2), "appointment picks matching reference");
    m.CreateSociety(3, invalid);
    m.CreateSociety(8, invalid);
    f.notices.clear();
    m.OnGameEraChanged(2, 3);
    check(f.notices.empty(), "no late or previous-era notice");
    m.OnGameEraChanged(3, 1);
    check(f.notices == std::vector<Notice>{{0x04000066, 2, 2}}, "only matching condition");
    f.notices.clear();
    f.processor.players[1].alive = false;
    world.SetCurrentEra(2, 45);
    world.SetCurrentEra(2, 46);
    check(f.notices == std::vector<Notice>{{0x04000066, 0, 0}, {0x04000066, 1, 0},
          {0x04000066, 0, 0}, {0x04000066, 1, 0}} && t.GetGovernorPointsSpent() == 1 &&
          t.CanEarnPromotion(0, 1) && !t.CanEarnPromotion(0, 2), "promotion then member order, no auto-promotion");
    check(t.PromoteGovernor(0, 1) && t.GetGovernorPointsSpent() == 2 && !f.gameplay.calls,
          "caller selects the title");
}

void envoys() {
    Fixture f;
    auto& m = f.m;
    auto& target = f.orders.players.at(minor);
    target.received[0] = 2;
    m.OnPlayerGaveInfluenceToken(-1, minor, 1, -1, false);
    m.OnPlayerGaveInfluenceToken(0, -1, 1, -1, false);
    m.OnPlayerGaveInfluenceToken(minor, minor, 1, -1, false);
    m.OnPlayerGaveInfluenceToken(0, 2, 1, -1, false);
    m.OnPlayerGaveInfluenceToken(0, minor, 0, -1, false);
    m.OnPlayerGaveInfluenceToken(0, minor, -1, -1, false);
    m.OnPlayerGaveInfluenceToken(0, minor, 1, -1, false);
    target.virtual_tokens[0] = 1;
    m.OnPlayerGaveInfluenceToken(0, minor, 2, -1, false);
    check(!f.gameplay.calls && m.societies.empty(), "role, missing, nonpositive and mismatched totals");
    f.game.players[minor].capital.reset();
    m.OnPlayerGaveInfluenceToken(0, minor, 3, 1, true);
    m.OnPlayerGaveInfluenceToken(0, minor, 3, -1, false);
    check(f.gameplay.calls == 1 && m.GetSociety(0)->location == invalid && f.titles[0].points == 1,
          "first delta includes virtual tokens, absent capital, no reroll");
    f.game.players[minor].capital = elsewhere;
    f.game.GetSignals().society_discovered.Subscribe([&](Id player, Id type) {
        if (player == 1 && type == 0) f.game.players[minor].capital = capital;
    });
    m.definitions[2]->city_state = 100;
    m.definitions[3]->city_state = -1;
    f.relations.SetHasMet(1, minor, 0);
    const influence::Player sender{1, true, f.levy[1].level};
    auto& player = f.influence[1];
    player.tokens_to_give = 2;
    player.duplicate_first_tokens = 1;
    f.gameplay.Initialize(0);
    check(player.GiveTokenToPlayer(sender, f.orders.Target(minor, 1), f.orders) &&
          f.orders.GetTokensReceived(minor, 1) == 2 && player.tokens_to_give == 1 &&
          f.gameplay.calls == 2 && f.gameplay.seed == 0xd3dc167e && m.IsAware(1, 0) &&
          m.IsAware(1, 2) && m.GetSociety(2)->location == capital && f.titles[1].points == 1,
          "first grant dispatches in definition order before the ordinary token");
    m.definitions[3]->city_state = 100;
    f.orders.minimum = 5;
    check(player.GiveTokenToPlayer(sender, f.orders.Target(minor, 1), f.orders) &&
          !player.GiveTokenToPlayer(sender, f.orders.Target(minor, 1), f.orders) &&
          f.gameplay.calls == 2 && !m.IsAware(1, 3), "later and rejected orders skip discovery");
}

void visibility_change() {
    Fixture f;
    auto& m = f.m;
    f.relations.SetHasMet(0, 2, 1);
    f.dip[2].SetVisibilityOn(0, 3, f.relations);
    f.processor.players[2].alive = false;
    m.DiscoverSociety(0, 0, origin);
    m.JoinSociety(0, 0);
    check(m.IsAware(2, 0) && !m.IsMember(2, 0) && f.titles[2].points == 1 &&
          !m.IsAware(1, 0) && !f.gameplay.calls, "join checks ever-alive observers");
    auto* viewer = f.game.GetPlayer(1);
    auto* target = f.game.GetPlayer(0);
    f.dip[1].SetVisibilityOn(0, 4, f.relations);
    m.OnDiplomaticVisibilityChanged(viewer, target);
    f.relations.SetHasMet(1, 0, 4);
    m.OnDiplomaticVisibilityChanged(nullptr, target);
    m.OnDiplomaticVisibilityChanged(viewer, nullptr);
    f.dip[1].SetVisibilityOn(0, 2, f.relations);
    m.OnDiplomaticVisibilityChanged(viewer, target);
    check(!m.IsAware(1, 0), "no contact, null participant, insufficient visibility");
    diplomacy::Manager sessions;
    contact::Manager contacts{f.game, f.relations, sessions, 5};
    gossip::Manager history{contacts};
    f.dip[1].SetVisibilityOn(0, 3, f.relations);
    check(!m.IsAware(1, 0), "visibility write precedes gossip dispatch");
    f.dip[1].RecordVisibilityLevels(history);
    check(m.IsAware(1, 0) && f.titles[1].points == 1 && !f.gameplay.calls &&
          history.history.size() == 1, "live gossip grant without a society roll");
    m.OnDiplomaticVisibilityChanged(viewer, target);
    m.DiscoverSociety(0, 2, origin);
    m.OnDiplomaticVisibilityChanged(viewer, target);
    check(!m.IsAware(1, 2) && f.titles[1].points == 1 && !f.gameplay.calls, "awareness alone does not spread");
}

void map_signals() {
    Fixture f;
    auto& m = f.m;
    auto& unit = f.grants.State(0).units.try_emplace(10, 0, 3, 10u).first->second;
    auto& city_state = f.grants.State(minor).units.try_emplace(11, minor, 3, 11u).first->second;
    unit.operations.location = elsewhere;
    f.game.GetSignals().camp = 7;
    m.OnFindWonder(minor, 2, origin);
    m.OnFindWonder(0, -1, origin);
    m.OnImprovementDestroyedByUnit(7, nullptr);
    m.OnImprovementDestroyedByUnit(7, &city_state);
    m.OnImprovementDestroyedByUnit(6, &unit);
    m.OnUnitTriggerGoodyHut(nullptr, 5);
    m.OnUnitTriggerGoodyHut(&unit, -1);
    m.OnUnitTriggerGoodyHut(&city_state, 5);
    check(!f.gameplay.calls, "map filters old and invalid events");
    m.OnFindWonder(0, 2, origin);
    m.OnFindWonder(0, 2, elsewhere);
    m.OnImprovementDestroyedByUnit(7, &unit);
    check(m.GetSociety(2)->location == origin && m.GetSociety(3)->location == elsewhere &&
          f.gameplay.calls == 2, "wonder and camp discovery sites");
    unit.operations.location = capital;
    village::GoodyHut village{f.grants};
    village.types = {{1, -1, {{5, 1}}}};
    village.Initialize(0);
    village.ApplyGoodyHut(&unit, nullptr, 1);
    m.OnUnitTriggerGoodyHut(&unit, 5);
    check(f.gameplay.calls == 5 && f.gameplay.seed == 0x0daa96f5 && m.GetSociety(4)->location == capital &&
          f.titles[0].points == 1 && !f.map_rng.calls, "two village draws then society roll");
    auto& other = f.grants.State(1).units.try_emplace(12, 1, 3, 12u).first->second;
    m.OnUnitTriggerGoodyHut(&other, 5);
    check(f.gameplay.calls == 6 && m.IsAware(1, 4), "major village handler");
}

} // namespace

int main() {
    try {
        component();
        lifecycle();
        allowances();
        discovery();
        chance();
        membership();
        eras_and_choices();
        envoys();
        visibility_change();
        map_signals();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Game::SecretSociety
// XP2 test 0x2dce850
void test_0x2dce850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dce850";
}
// XP2 test 0x2dcf2c0
void test_0x2dcf2c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dcf2c0";
}
// XP2 test 0x2dcf4b0
void test_0x2dcf4b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dcf4b0";
}
// XP2 test 0x2dd0610
void test_0x2dd0610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd0610";
}
// XP2 test 0x2dd0940
void test_0x2dd0940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd0940";
}
// XP2 test 0x2dcbf10
void test_0x2dcbf10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dcbf10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::SecretSocietyManager
// XP2 test 0x2dcc240
void test_0x2dcc240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dcc240";
}
// XP2 test 0x2dcc690
void test_0x2dcc690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dcc690";
}
// XP2 test 0x2dccf70
void test_0x2dccf70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dccf70";
}
#endif // XP2 scaffold
