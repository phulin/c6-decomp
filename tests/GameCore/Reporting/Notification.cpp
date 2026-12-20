#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "GameCore/Reporting/Notification/BoostCivic.hpp"
#include "GameCore/Reporting/Notification/BoostTech.hpp"
#include "GameCore/Reporting/Notification/CivicDiscovered.hpp"
#include "GameCore/Reporting/Notification/DedicationQuest.hpp"
#include "GameCore/Reporting/Notification/EmergencyHappenings.hpp"
#include "GameCore/Reporting/Notification/PrideMomentRecorded.hpp"
#include "GameCore/Reporting/Notification/ReciprocalPlayer.hpp"
#include "GameCore/Reporting/Notification/TechDiscovered.hpp"
#include "GameCore/Reporting/Notification/Decisions.hpp"
#include "GameCore/Reporting/Notification.hpp"
#include "GameCore/Player/Techs.hpp"

#include <iostream>
#include <cstring>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {

using namespace Simulation;
using namespace Simulation::Reporting;

void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

struct Events : NotificationEffects {
    std::uint32_t added = 0;
    void Added(std::int32_t owner, const GameCore::Reporting::Notification::Instance& record) override {
        check(owner == 2 && record.owner == owner && record.id == added && !record.automatic,
              "manual addition already attached with next ID");
        ++added;
    }
    void Dismissed(std::int32_t, const GameCore::Reporting::Notification::Instance&) override {}
    void Activated(std::int32_t, const GameCore::Reporting::Notification::Instance&, bool) override {}
    void LocalBlockingChanged(std::int32_t, std::int32_t) override {}
};

constexpr Type ordinary{static_cast<DecisionType>(77), 99};

void fields() {
    GameCore::Reporting::Notification::Manager base;
    const auto empty = base.CreatePlayerNotification();
    check(empty.next_id == 0 && empty.owner == 0 && empty.records.empty(), "zeroed player list");
    GameCore::Reporting::Notification::Instance n{.type = 77};
    n.SetMessage("m");
    n.SetSummary("s");
    n.SetLocation({-9999, 88});
    n.InitializeText(nullptr);
    check(n.message == "m" && n.summary == "s" && n.location == PlotCoord{-9999, 88},
          "copy invalid coordinate and retain text on missing lookup");
    AutoDecision def{ordinary.kind, 3, false};
    def.summary = "";
    n.InitializeText(&def);
    check(n.message == "m" && n.summary.empty(), "null and empty differ");
    def.message = std::string("key\0suffix", 10);
    def.summary = "default";
    n.InitializeText(&def);
    check(n.message == "key" && n.summary == "default", "definition C strings");
    n.Initialize(77, {}, true, &def);
    check(n.message.empty() && n.summary.empty(), "automatic initialization clears and skips text");
}

void registration() {
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    struct Entry { unsigned hash; bool forwards; unsigned pool; };
    constexpr Entry entries[]{
        {0x7dc3b971, false, 0x7dc3b971},
        {0xf94c970d, true, 0xf94c970d},
        {0x223fbe46, true, 0x223fbe46},
        {0x6819cf98, false, 0x6819cf98},
        {0x276cf66c, false, 0x276cf66c},
        {0x40fb81ed, false, 0x40fb81ed},
        {0xe1d3d3ac, false, 0xe1d3d3ac},
        {0x652183a2, false, 0x652183a2},
        {0x23d49db5, false, 0x23d49db5},
        {0x9456ed4a, false, 0x9456ed4a},
        {0xa6fdd52e, false, 0xa6fdd52e},
        {0x592df4c8, false, 0x592df4c8},
        {0xb9985c59, false, 0xb9985c59},
        {0xb73826b0, true, 0xb73826b0},
        {0xeb9cfe56, false, 0xeb9cfe56},
        {0xfe4d413d, false, 0xfe4d413d},
        {0x403ba153, false, 0x403ba153},
        {0x3b627e38, true, 0x3b627e38},
        {0x5c859e1, true, 0x5c859e1},
        {0x35600c64, false, 0x35600c64},
        {0x291bf084, false, 0x291bf084},
        {0xb6bfb191, false, 0xb6bfb191},
        {0xdac0133b, false, 0xdac0133b},
        {0xb620cc6a, true, 0xb620cc6a},
        {0xe661da67, true, 0xe661da67},
        {0xb5dc4ce3, true, 0xb5dc4ce3},
        {0x2ddcd4d1, true, 0xb5dc4ce3},
        {0x72845674, true, 0xb5dc4ce3},
        {0x8c168dfc, true, 0xb5dc4ce3},
        {0x6331a2b6, false, 0x6331a2b6},
        {0x1084acd, true, 0x1084acd},
        {0x579b28d1, false, 0x579b28d1},
        {0x77af5297, false, 0x77af5297},
        {0x22508f03, false, 0x22508f03},
        {0x66b458a0, false, 0x66b458a0},
        {0xe713cfb6, false, 0xe713cfb6},
        {0x85ace716, true, 0x85ace716},
        {0xc19b649, true, 0xc19b649},
        {0x492b0432, true, 0x492b0432},
        {0x2e66c50c, true, 0x492b0432},
        {0xab7dbb2e, true, 0x492b0432},
        {0xb3eff359, true, 0x492b0432},
        {0x715a6581, true, 0x715a6581},
        {0x2ba6e111, false, 0x2ba6e111},
    };
    check(manager.creators.size() == std::size(entries) && manager.pools.size() == std::size(entries),
          "all notification hashes registered");
    PlayerDecisions player{.player = 2};
    NotificationRequest request{.automatic = false};
    request.parameters.SetInteger(0x772a31a3, 42);
    Data::TypedVariantVectorMap values;
    values.SetVariant(0x772a31a3, 42);
    request.values = &values;
    for (const auto& [hash, forwards, pool] : entries) {
        const auto kind = DecisionType(hash);
        auto n = manager.Create({kind, 0, false}, player, {}, request);
        check(n && n->type == hash && n->owner == 2 && !n->automatic &&
              n->pool == manager.pools.at(DecisionType(pool)) && n->pool != manager.base_pool,
              "per-class registration, owner and shared multi-hash pool");
        check(n->Integer(0x772a31a3) == (forwards ? 42 : 0) && n->parameters.GetSize() == unsigned(forwards),
              "creator forwards or discards the parameter container");
        n->Release();
    }
    NotificationRequest session{.automatic = false};
    session.parameters.SetInteger(0x9c594aff, 5);
    session.parameters.SetInteger(0x18383f56, 2);
    auto notice = manager.Create({DecisionType::DiplomacySession, 0, false}, player, {}, session);
    check(notice && !notice->base_only && !notice->can_user_dismiss && !notice->IsDuplicate(*notice) &&
          !notice->IsValidForPhase(player) && notice->target == ComponentID{PlayerTypes(5), 0, ComponentID::PLAYER},
          "statement fields determine the other player even without live session services");
    const auto first = manager.pools.at(DecisionType(0x223fbe46));
    GameCore::Reporting::Notification::BoostTech::Register(manager);
    auto n = manager.Create({DecisionType(0x223fbe46), 0, false}, player, {});
    check(n && n->pool == first && n->automatic && n->duplicate_check ==
          &GameCore::Reporting::Notification::BoostTech::IsDuplicate, "first registration survives duplicate insertion");
}

void sends() {
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    Events events;
    PlayerDecisions p{.player = 2, .turn = 9, .previously_active_this_turn = true};
    NotificationUpdate update{.configured_human = true};
    AutoDecision def{ordinary.kind, 3, false};
    def.message = "default";
    def.summary = "base";
    def.expires_this_turn = true;
    Recipient to{manager, p, update, events, {&def, 1}};
    auto get = [&](GameCore::Player::ComponentID id) -> const GameCore::Reporting::Notification::Instance& {
        const auto* n = manager.Find(id);
        check(n && n->added_turn == 9 && id.GetType() == 38, "attached and stamped");
        return *n;
    };
    auto plain = manager.Send(ordinary.kind, 24, to.definitions, p, update, events);
    check(get(plain).expire_delta == 1 && get(plain).message == "default", "plain creation has no player");
    check(Send(to, ordinary).IsInvalid(), "subtype ignored during duplicate check");
    check(manager.Dismiss(plain, events), "dismiss original");
    check(get(Send(to, ordinary)).expire_delta == 1, "dismissed duplicate ignored");
    ComponentID city{PlayerTypes(2), 8, ComponentID::GAME};
    const auto& a = get(Send(to, ordinary, city));
    check(a.target == city && a.expire_delta == 2 && a.summary == "base", "target and owner deadline");
    city.SetID(city.GetID() + 1);
    const auto& b = get(Send(to, ordinary, city, "town", "target"));
    check(b.target == city && b.message == "town" && b.summary == "target", "target with text");
    PlotCoord plot{3, 7};
    const auto& c = get(Send(to, ordinary, city, plot, "both", "placed"));
    check(c.target == city && c.location == plot && c.message == "both" && c.summary == "placed",
          "target and location");
    const auto& d = get(Send(to, ordinary, plot));
    check(d.target.IsInvalid() && d.location == plot && d.message == "default", "location only");
    ++plot.x;
    const auto& e = get(Send(to, ordinary, plot, "plot", "here"));
    check(e.location == plot && e.message == "plot" && e.summary == "here", "location text");

    constexpr auto key = 0x55c7a3f8;
    const auto& f = get(Send(to, ordinary, "one", "1", GameCore::Reporting::Value{key, -9}));
    check(f.duplicate_key == -9 && f.message == "one" && f.summary == "1", "one integer");
    const auto& g = get(Send(to, ordinary, "two", "2", {key, -9}, {key, 31}));
    check(g.duplicate_key == 31 && g.integers.size() == 1 && g.message == "two", "last key wins");
    const auto& h = get(Send(to, ordinary, "four", "4", {key, 31}, {0x42fc7f19, 1},
                             {0x6d9142a6, 4}, {0x8f15b501, 0}));
    check(h.allow_duplicates && h.severity == 4 && !h.can_user_dismiss && h.integers.size() == 4 &&
          h.summary == "4", "four values override before duplicate check");
    NotificationParameters params{.location = plot, .target = city, .duplicate_key = 4};
    params.message = "parameter";
    const auto& i = get(Send(to, ordinary, params));
    check(i.location == plot && i.target == city && i.message == "parameter" && i.summary == "base",
          "parameter map");
    params.duplicate_key = 8;
    const auto& j = get(Send(to, ordinary, "explicit", "final", params));
    check(j.duplicate_key == 8 && j.message == "explicit" && j.summary == "final", "explicit text last");
    const auto count = events.added;
    const auto unknown = Type{static_cast<DecisionType>(1)};
    check(Send(to, unknown, city).IsInvalid() && !manager.base_pool->available.empty(),
          "missing definition returns instance to pool");
    int calls = 0;
    update.create = [&](const AutoDecision&, const PlayerDecisions& owner) -> std::optional<GameCore::Reporting::Notification::Instance> {
        check(owner.player == (calls == 0 ? -1 : 2), "owner passed to factory");
        ++calls;
        return {};
    };
    check(Send(to, unknown).IsInvalid() && calls == 0, "plain lookup before creation");
    check(Send(to, ordinary).IsInvalid() && Send(to, ordinary, plot).IsInvalid() && calls == 2,
          "null factory");
    update.configured_human = false;
    check(Send(to, ordinary).IsInvalid() && Send(to, ordinary, city).IsInvalid() && calls == 2 &&
          events.added == count && manager.players[2].next_id == count, "rejection before creation");
}

void duplicates() {
    auto compare = [](GameCore::Reporting::Notification::Instance::DuplicateCheck predicate, std::uint32_t key, bool pair, bool reverse) {
        GameCore::Reporting::Notification::Instance a{.type = 99}, b{.type = 99};
        a.integers[key] = -5;
        check(!predicate(a, b), "first parameter differs");
        b.integers[key] = -5;
        check(predicate(a, b), "equal parameters");
        b.type = 100;
        check(!predicate(a, b), "different notification type");
        b.type = 99;
        a.location = {3, 7};
        a.allow_duplicates = true;
        a.duplicate_key = -2;
        check(predicate(a, b) == (key != 0x68081e66), "only pride calls base predicate");
        if (!pair) return;
        constexpr auto second = 0x876d1a64;
        a.integers[second] = 3;
        check(!predicate(a, b), "second player differs");
        b.integers[second] = 3;
        check(predicate(a, b), "same directed pair");
        std::swap(b.integers[key], b.integers[second]);
        check(predicate(a, b) == reverse, "reciprocity");
    };
    compare(GameCore::Reporting::Notification::BoostTech::IsDuplicate, 0x772a31a3, false, false);
    compare(GameCore::Reporting::Notification::TechDiscovered::IsDuplicate, 0x772a31a3, false, false);
    compare(GameCore::Reporting::Notification::BoostCivic::IsDuplicate, 0xe4d94f18, false, false);
    compare(GameCore::Reporting::Notification::CivicDiscovered::IsDuplicate, 0xe4d94f18, false, false);
    compare(GameCore::Reporting::Notification::PrideMomentRecorded::IsDuplicate, 0x68081e66, false, false);
    compare(GameCore::Reporting::Notification::EmergencyHappenings::IsDuplicate, 0xf06a2af2, true, false);
    compare(GameCore::Reporting::Notification::DedicationQuest::IsDuplicate, 0xf06a2af2, true, false);
    compare(GameCore::Reporting::Notification::ReciprocalPlayer::IsDuplicate, 0xf06a2af2, true, true);
}

void gameplay() {
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    Events events;
    PlayerDecisions player{.player = 2, .human = true};
    NotificationUpdate update{.configured_human = true};
    const CityDecision cities[]{{7, false, true}};
    player.cities = cities;
    constexpr auto boost = static_cast<DecisionType>(Research::BoostReport::notification);
    const AutoDecision definitions[]{{boost, 2, false}, {DecisionType::ChooseCityProduction, 4, false},
                                      {DecisionType::PlayerDefeated, 3, false}};
    Recipient to{manager, player, update, events, definitions};
    GameCore::Game::Techs game;
    game.definitions = {{25}, {50}};
    Simulation::Test::SetResearchNodes(game, {{0}, {1}});
    game.iteration = {GameCore::TechTypes{0}, GameCore::TechTypes{1}};
    game.boosts = {{0, 40}, {1, 40}};
    GameCore::Player::Techs techs{game};
    Research::ResearchEffects effects;
    effects.boost = [&](Research::BoostReport event, int id, int, int) {
        if (event == Research::BoostReport::notification)
            check(Send(to, {boost}, "", "", GameCore::Reporting::Value{0x772a31a3, id}).IsValid(), "distinct research boosts");
    };
    techs.TriggerBoost(game, 1, 5, effects);
    check(Send(to, {boost}, "new", "", GameCore::Reporting::Value{0x772a31a3, 1}).IsInvalid(), "duplicate boost");
    techs.TriggerBoost(game, 0, 5, effects);
    check(events.added == 2 && manager.players[2].records.back().Integer(0x772a31a3) == 0,
          "pooled replacement has current boost");
    const Type production{DecisionType::ChooseCityProduction};
    check(Send(to, production, ComponentID{PlayerTypes(2), 7, ComponentID::GAME}).IsValid(), "production accepted");
    player.strategic_commands = true;
    check(manager.GetEndTurnBlocking(player) == std::bit_cast<int>(0xe162694fu), "production blocks");
    player.cities = {};
    manager.DismissExpired(player, events);
    manager.Cleanup(2);
    check(manager.GetEndTurnBlocking(player) == 0 && manager.players[2].records.size() == 2,
          "missing city clears blocker only");

    // The four-value call in VictoryManager::HandlePlayerDefeat.
    const auto defeat = Send(to, {DecisionType::PlayerDefeated}, "defeat", "summary",
                             {0x8c468e3c, PlotCoord{8, 9}}, {0xf06a2af2, 3},
                             {0xa4e45887, true}, {0x2c48e22f, true});
    const auto* record = manager.Find(defeat);
    check(record && record->defeated_player == 3 && record->request_defeat_session &&
          record->location == PlotCoord{8, 9} && record->Integer(0xa4e45887) == 1,
          "defeat location, player and session parameters");
}

void decision_lifetimes() {
    using namespace GameCore::Reporting::Notification;
    auto verify = [](auto sample, std::uint32_t expected_type) {
        using T = decltype(sample);
        static_assert(std::is_base_of_v<Instance, T> && sizeof(T) == sizeof(Instance));
        sample.SetMessage("note");
        check(sample.type == expected_type && sample.count == -1, "decision notification type and count");
        T copied(sample);
        T assigned;
        assigned = copied;
        T moved(std::move(copied));
        T move_assigned;
        move_assigned = std::move(assigned);
        check(moved == sample && move_assigned == sample, "decision notification copy/move lifetimes");
    };
    verify(CityRangeAttack{}, 0xb9985c59u);
    verify(ConsiderGovernmentChange{}, 0xb6bfb191u);
    verify(FillCivicSlot{}, 0x6331a2b6u);
    verify(ForeignCityBecameFreeCity{}, 0x01084acdu);
}

} // namespace

int main() {
    ComponentID component{PlayerTypes(1), 42, ComponentID::GAME_GREATPEOPLE};
    PlotCoord location{8, 9};
    const GameCore::Reporting::Value id(9, component), plot(10, location);
    component.SetID(0);
    location = {};
    std::uint64_t bits;
    PlotCoord point;
    std::memcpy(&bits, id.GetValue().bytes.data(), sizeof(bits));
    const GameCore::Player::ComponentID owned(bits);
    std::memcpy(&point, plot.GetValue().bytes.data(), sizeof(point));
    check(id.key == 9 && &id.GetValue() == &id.value && id.value.type == 1024 &&
          owned == ComponentID{PlayerTypes(1), 42, ComponentID::GAME_GREATPEOPLE}, "owned component");
    check(plot.key == 10 && plot.value.type == 13 && point == PlotCoord{8, 9}, "owned plot");
    try {
        registration();
        fields();
        sends();
        duplicates();
        gameplay();
        decision_lifetimes();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
