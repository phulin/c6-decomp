#include "GameComponentFixture.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/PlayerManager.hpp"
#include "GameCore/Congress/ResolutionPlayerTarget.hpp"
#include "GameCore/Congress/ResolutionReligionTarget.hpp"
#include "GameCore/Congress/ResolutionResourceTarget.hpp"
#include "GameCore/Congress/ResolutionUnitPromotionTarget.hpp"
#include "GameCore/Congress/ResolutionDistrictTarget.hpp"
#include "GameCore/Congress/ResolutionPolicyTarget.hpp"
#include "GameCore/Congress/ResolutionGovernmentTarget.hpp"
#include "GameCore/Congress/ResolutionProjectTarget.hpp"
#include "GameCore/Congress/ResolutionGreatWorkObjectTarget.hpp"
#include "GameCore/Congress/ResolutionGreatPersonClassTarget.hpp"
#include "GameCore/Congress/ResolutionMinorCivBonusTarget.hpp"
#include "GameCore/Congress/ResolutionGovernorTarget.hpp"
#include "GameCore/Congress/ResolutionYieldTarget.hpp"
#include "GameCore/Congress/ResolutionBuildingTarget.hpp"
#include "GameCore/Congress/ResolutionFeatureTarget.hpp"
#include "GameCore/Congress/ResolutionUnitOperationTarget.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Stats.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

void test_ai_congress_choices();

namespace {
using namespace Simulation::Congress;
using Simulation::World::Congress;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

GameCore::Congress::Manager fixture() {
    GameCore::Congress::Manager m;
    m.alive_majors = {0, 1, 2};
    for (auto id : m.alive_majors) m.players[id].id = id;
    m.current_turn = 121;
    return m;
}

void test_registered_congress() {
    namespace cc = Simulation::Components;
    auto instance = GameCore::Congress::Manager::CreateComponent();
    auto& session = *instance;
    check(!session.accumulate_start_votes && !session.established_turns &&
          session.last_regular == -1 && session.last_special == -1 && session.archive_id == 0x55ffff &&
          session.history.empty() && session.discussions.empty() && session.resolutions.empty() &&
          session.resolutions_for_injection.empty() && !session.GetParent(), "initial congress state");

    cc::Context context;
    GameCore::XP2::Game::Instance game(context, {});
    check(!GameCore::Congress::Manager::Get(game), "missing game slot");
    game.congress_index = 1;
    game.AddComponent(std::make_unique<Simulation::Test::GameComponent>(), "Other");
    game.AddComponent(std::move(instance), "WorldCongress");
    check(GameCore::Congress::Manager::Get(game) == &session, "live world congress");

    auto& roster = game.CreatePlayerManager();
    check(roster.congress_index == 2, "XP2 Congress registration order");
    GameCore::Player::Congress::Register(roster, "Congress", [&] { return new PlayerBinding(session); });
    check(roster.entries.size() == 3 && roster.congress_index == 2, "registration replaces same slot");
    auto& owner = roster.roster[3];
    check(!GameCore::Player::Congress::Get(roster, 3) && !GameCore::Player::Congress::Edit(roster, &owner), "missing player slot");
    for (const auto& row : roster.entries) owner.AddComponent(row.m_kCreator());
    owner.EditComponentByIndex(roster.congress_index)->InitializePlayer(3);
    auto& ballot = session.players.at(3);
    check(GameCore::Player::Congress::Get(roster, &owner) == &ballot && GameCore::Player::Congress::Edit(roster, 3) == &ballot &&
          ballot.id == 3, "registered player shares the ballot");
    check(GameCore::Player::Congress::Get(roster, owner) == &ballot && GameCore::Player::Congress::Edit(roster, owner) == &ballot,
          "reference overloads resolve the registered owner");
    GameCore::Player::Congress::Edit(roster, &owner)->favor = 17;
    check(GameCore::Player::Congress::Get(roster, 3)->favor == 17 && ballot.favor == 17, "favor updates reach both views");
    owner.EditComponentByIndex(roster.congress_index)->Uninitialize();
    check(!GameCore::Player::Congress::Get(roster, 3) && !GameCore::Player::Congress::Get(roster, owner) && !GameCore::Player::Congress::Edit(roster, owner),
          "unbound player slot");
}

void test_definition_access() {
    GameCore::Congress::Manager session;
    check(!session.size() && !session.At(0), "empty resolution collection");
    session.definitions = {{0, 0xf0213344}, {1, 7}};
    auto& row = session.definitions.front();
    check(session.GetCount() == 2 && session.size() == 2 && session.At(0) == &row &&
          session.At(1) == &session.definitions.back() && !session.At(2) && !session.At(UINT32_MAX),
          "unsigned resolution index and count");
    check(!row.GetEarliestEra() && !row.GetLatestEra() && !row.GetValidationLua() &&
          !row.IsInjectionOnly(), "absent optional resolution properties");
    row.type = "RES_TEST";
    row.injection = true;
    row.earliest_name = "ERA_A";
    row.latest_name = "ERA_B";
    row.earliest_hash = 0x80000002;
    row.latest_hash = 0x90000001;
    row.validator = "";
    row.effects.push_back({1, "MOD"});
    check(row.GetTypeHash() == 0xf0213344 && row.GetTypeName() == row.type.c_str() &&
          row.GetResolutionType() == row.GetTypeName() && row.IsInjectionOnly(), "resolution identity");
    check(row.GetEarliestEra() == row.earliest_name->c_str() && row.GetEarliestEraHash() == 0x80000002 &&
          row.GetLatestEra() == row.latest_name->c_str() && row.GetLatestEraHash() == 0x90000001 &&
          row.GetValidationLua() && !*row.GetValidationLua() && &row.GetEffects() == &row.effects,
          "borrowed names, present empty validator, raw era hashes and effects");
    session.alive_majors = {3};
    Int calls = 0;
    session.validate_targets = [&](const GameCore::Definition::Resolution& definition, Int id, const auto& choices) {
        check(&definition == &row && id == 3, "validate the owning row for this voter");
        ++calls;
        return choices;
    };
    GameCore::Congress::Resolution ballot(0);
    ballot.FindResolutionOptions(session, row);
    row.validator.reset();
    ballot.FindResolutionOptions(session, row);
    check(calls == 1, "only a missing validator skips processor dispatch");
}

void test_ballot_construction() {
    GameCore::Congress::Resolution r(9, TargetKind::building);
    r.winner = 4;
    r.options[63] = 3;
    r.votes[1] = 14;
    GameCore::Congress::Resolution copied(r);
    check(copied.type == 9 && copied.winner == 4 && copied.options == r.options &&
          copied.votes == r.votes && copied.target == r.target && r.target.use_count() == 2,
          "resolution copy retains the target");
    copied.votes[1] = 0;
    GameCore::Congress::Resolution moved(std::move(copied));
    check(!copied.target && moved.target == r.target && r.target.use_count() == 2 &&
          moved.type == 9 && moved.winner == 4 && moved.options[63] == 3 && moved.votes[1] == 0 &&
          r.votes[1] == 14, "resolution move transfers ownership and preserves independent votes");
    GameCore::Congress::Resolution blank;
    GameCore::Congress::Resolution inactive(blank);
    check(!inactive.target && inactive.type == -1, "copy without a target");

    GameCore::Congress::Discussion d(2, 7, 19, {3, 6}, 11, 1);
    d.votes[63] = -4;
    GameCore::Congress::Discussion duplicate(d);
    check(duplicate.choices == d.choices && duplicate.votes == d.votes &&
          duplicate.proposer == 7 && duplicate.type == 19 && duplicate.target == 2 &&
          duplicate.applied_turn == 11 && duplicate.passed == 1, "discussion copy includes policy");
    duplicate.choices[0] = 8;
    const auto* storage = duplicate.choices.data();
    GameCore::Congress::Discussion transferred(std::move(duplicate));
    check(transferred.choices.data() == storage && transferred.choices.front() == 8 &&
          transferred.votes[63] == -4 && transferred.proposer == 7 && transferred.type == 19 &&
          transferred.target == 2 && transferred.applied_turn == 11 && transferred.passed == 1 &&
          d.choices.front() == 3, "discussion move transfers independent choices");
}

void test_emergency_construction() {
    GameCore::Emergency::Instance original;
    check(!original.GetNumGoals() && original.members.empty() && original.examined.empty() &&
          original.data.empty() && original.strings.empty(), "empty emergency containers");
    original.target = 5;
    original.type = 9;
    original.start = 12;
    original.end = 14;
    original.failed = true;
    original.members = {7};
    original.examined = {true, false};
    original.goals = {false, true, true};
    original.scores[7] = 100;
    original.strings = {"test"};
    original.data_type = 12;
    original.data = {77};
    GameCore::Emergency::Instance copy(original);
    original.members.clear();
    original.goals.clear();
    original.strings.front().clear();
    original.data.clear();
    original.examined.clear();
    original.scores.fill(0);
    check(copy.GetNumGoals() == 3 && !copy.goals.front() && copy.examined.front() &&
          copy.members.front() == 7 && copy.scores[7] == 100 && copy.data_type == 12 &&
          copy.data.front() == 77 && copy.strings.front() == "test" && copy.target == 5 &&
          copy.type == 9 && copy.start == 12 && copy.end == 14 && copy.failed, "emergency value copy");
}

void test_manager_lifecycle() {
    Congress world;
    auto m = fixture();
    m.last_regular = 88;
    m.last_special = 90;
    m.definitions = {{0, 0x9001}, {1, 0x9002}};
    m.resolutions.emplace_back(0);
    m.discussions.emplace_back();
    m.resolutions_for_injection.emplace_back(1);
    m.history.try_emplace(4, 4);
    m.Initialize(static_cast<GameCore::Game::IInstance*>(nullptr));
    check(!m.GetParent() && m.history.contains(4) && !m.discussions.empty(), "null parent skips setup");
    m.Initialize(&world);
    check(!m.GetParent() && !m.EditParent() && world.manager == &m &&
          m.resolutions.empty() && m.discussions.empty() && m.resolutions_for_injection.empty(),
          "setup connects the scheduler and clears ballots");
    check(m.history.size() == 2 && m.FindOldResolution(0x9001)->type == -1 &&
          !m.FindOldResolution(1)->target && !m.FindOldResolution(4), "history reset per definition");
    world.elapsed = 51;
    m.players.at(0).favor = 17;
    m.resolutions.emplace_back(1);
    m.discussions.emplace_back(2, 0);
    m.history.at(0).Copy(m.resolutions.front());
    m.Uninitialize();
    check(!world.manager && !m.GetParent() && m.FindOldResolution(0)->type == 1,
          "detach preserves ballot state");
    m.Reset();
    check(world.manager == &m && m.resolutions.empty() && m.discussions.empty() &&
          m.FindOldResolution(0)->type == -1 && m.GetLastSpecialCongressTurn() == 90 &&
          m.GetLastCongressTurn() == 88 && world.elapsed == 51 && m.players.at(0).favor == 17,
          "reset reattaches while preserving counters and player state");
    m.Uninitialize();
}

void test_policy() {
    GameCore::Congress::Policy base;
    check(base.GetTarget() == -1 && base.GetPolicyType() == -1 && !base.IsVotingAllowed(Congress::regular) &&
          base.HasPlayerInteractedWith(5, Congress::regular) && base.passed == -1 && base.applied_turn == -1 &&
          base.votes == Slots{}, "base policy defaults");
    GameCore::Congress::Discussion empty;
    check(empty.GetDiscussionType() == -1 && empty.GetRequestingPlayer() == -1 &&
          !empty.IsDiscussionAvailable(-1), "empty discussion");
    GameCore::Congress::Manager m;
    m.discussion_definitions = {{0, 0x8111}, {1, 0xf0008888}};
    auto& row = m.discussions.emplace_back(2, 4);
    const GameCore::Congress::Policy& policy = row;
    check(row.GetRequestingPlayer() == 4 && row.GetDiscussionType() == -1 &&
          policy.GetTarget() == 2 && policy.GetPolicyType() == 1 && policy.IsVotingAllowed(Congress::special),
          "discussion overrides policy methods");
    row.type = 1;
    const std::vector<Int> choices{0, 0x8111, 67, 0, static_cast<Int>(0xf0008888)};
    row.choices = choices;
    m.FilterDiscussionOptions();
    check(row.choices == choices && row.GetDiscussionType() == 1 && row.IsDiscussionAvailable(67) &&
          !row.IsDiscussionAvailable(1), "raw choices retain duplicates and invalid values");
    auto detached = row;
    check(!m.EditPolicy(base) && !m.EditPolicy(detached) && m.EditPolicy(policy) == &row &&
          !m.SubmitVotes(4, base, 1), "editing requires both a discussion and ballot identity");
}

void test_activation() {
    Congress world;
    world.segments = {{{Congress::special, 1}}, {false, true}};
    auto m = fixture();
    GameCore::Diplomacy::Manager people;
    GameCore::Emergency::Manager events(m, people);
    m.Initialize(&world);
    m.rules.minimum_special_interval = 3;
    m.last_special = 116;
    m.players[1].met = {0};
    m.players[2].met = {0};
    m.discussion_definitions = {{0, 0x89999999, 4}, {1, 0x81234567, -1}};
    events.definitions[4].hostile = true;
    for (Int target : {1, 2}) {
        auto& e = m.emergencies[{target, 4}];
        e.members = {0};
        e.start = 122 - target;
    }
    GameCore::Congress::Discussion row(1, 0, 0);
    auto* e = m.EditDiscussionToEmergency(row);
    check(e && m.DiscussionToEmergency(static_cast<Int>(0x89999999), 1) == e &&
          !m.DiscussionToEmergency(1, 1) && !m.DiscussionToEmergency(-1, 2) &&
          !m.EditDiscussionToEmergency(GameCore::Congress::Discussion(1, 0)), "discussion definition and emergency identity");
    std::vector<Hash> trace;
    m.report = [&](Int player, Hash event) { check(!player, "event recipient"); trace.push_back(event); };
    m.notify = [&](Int player, Hash kind) { check(!player, "notice recipient"); trace.push_back(kind); };
    const auto run = [&](std::vector<Hash> expected) {
        trace.clear();
        m.OnPlayerTurnStarted(0, world);
        check(trace == expected, "Congress activation event and notification order");
    };
    run({0x54e4377b, 0x363b8805, 0x54e4377b, 0x363b8805});
    m.discussions.push_back(row);
    run({0x54e4377b, 0x363b8805});
    m.current_turn = 122;
    run({});
    m.last_special = 119;
    run({});
    m.last_special = 118;
    run({0x54e4377b, 0xe3fdab07});
    world.segments.disabled[1] = false;
    run({0xfdc05d8b, 0x35600c64});
    m.segment = Congress::special;
    run({0x7179594d, 0x43b572fb, 0x3b627e38});
    m.segment = Congress::regular;
    world.segments.disabled[1] = true;
    run({0xdabc2341, 0x3b627e38});
    m.segment = Congress::resolution;
    m.last_special = 121;
    run({0x34b2426d});
    check(m.discussions.size() == 1 && !m.players.at(0).wants_meeting &&
          m.players.at(0).last_considered == -1, "notification leaves choices external");
    m.Uninitialize();
}

void test_emergency_index() {
    auto m = fixture();
    GameCore::Diplomacy::Manager people;
    GameCore::Emergency::Manager manager(m, people);
    manager.definitions[1].hash = 0x87776666;
    manager.definitions[2].hash = 1;
    check(manager.FindEmergencyIndex(1) == 1 && manager.FindEmergencyIndex(0x87776666) == 1 &&
          manager.FindEmergencyIndex(99) == -1, "definition index before hash");
}

struct VotingStats {
    GameCore::Player::Treasury treasury;
    GameCore::Player::Stats stats;
    explicit VotingStats(GameCore::Player::Congress& player)
        : treasury(player.id), stats{treasury, player} {
        player.statistics = &stats;
    }
    ~VotingStats() { stats.congress.statistics = nullptr; }
    int points() const { return stats.GetDiplomaticVictoryPoints().Value().raw; }
};

void test_player() {
    auto m = fixture();
    auto& p = m.players.at(1);
    int notifications = 0;
    p.notify_points = [&](Int id, Int delta) {
        check(id == 1 && delta == (notifications == 0 ? 3 : -4), "points delta");
        check(p.reported_points == (notifications == 0 ? 0 : 3), "report before write");
        ++notifications;
    };
    VotingStats voter(p);
    auto& points = voter.stats.ChangeDiplomaticVictoryPoints();
    points = ::TrackedValue(true, FixedPointT<8>(5));
    points.SetMaxValue(FixedPointT<8>::FromRaw(1023));
    p.DoTurn();
    p.DoTurn();
    points = ::TrackedValue(true, FixedPointT<8>::FromRaw(-1));
    p.DoTurn();
    check(notifications == 2 && p.reported_points == -1, "fractional victory points");

    std::vector<Int> events;
    p.favor_changed = [&](Int id, Int amount, Int reason) {
        check(id == 1 && reason == -1 && p.favor_earned == 11, "award ordering");
        events.push_back(amount);
    };
    p.ChangeDiplomaticFavor(11, -1);
    p.StoreDiplomaticFavorEnteringCongress();
    p.ChangeDiplomaticFavor(-14, -1);
    p.ChangeDiplomaticFavor(0, -1);
    check(p.entering_favor == 11 && p.favor == 0 && events == std::vector<Int>{11,-14,0},
          "report requested favor even for overdraw and zero");
    p.favor_changed = {};
    p.favor = std::numeric_limits<Int>::max();
    p.ChangeDiplomaticFavor(1, 0);
    check(!p.favor && p.favor_earned == 12, "favor wraps before clamp");
    p.favor = 7;
    m.players[3].favor = 40;
    m.StoreFavorEnteringCongress();
    check(p.entering_favor == 7 && m.players[3].entering_favor == 0, "major snapshots");

    p.ChangeResolutionEffectRefundPercent(6, 1, 70);
    p.ChangeResolutionEffectRefundPercent(6, 1, 20);
    p.ChangeResolutionEffectRefundPercent(6, 2, -10);
    check(p.refunds.size() == 2 && p.GetResolutionEffectRefundPercent(6, 1) == 90 &&
          p.GetResolutionEffectRefundPercent(6, 2) == 0, "effect refund keys and lower bound");
    p.refunds.push_back({GameCore::ResolutionTypes{6}, 1, 30});
    check(p.GetResolutionEffectRefundPercent(6, 1) == 100, "sum before cap");
}

void test_player_archive() {
    using Player = GameCore::Player::Congress;
    struct Trace final : Simulation::ArchiveSync {
        std::array<std::string_view, 18> names{};
        unsigned count = 0, released = 0, fail_at = UINT32_MAX;
        bool ordered = true, detached = false;
        void Register(FAutoArchive&, const FAutoArchive::Variable& field) override {
            if (count == fail_at) throw std::runtime_error("registration failed");
            names.at(count++) = field.name;
        }
        void Release(FAutoArchive&, const FAutoArchive::Variable& field) noexcept override {
            ordered &= released < count && field.name == names[count - 1 - released];
            ++released;
        }
        void Detach(FAutoArchive& archive) noexcept override { detached = archive.variables.empty(); }
    } trace;
    GameCore::Player::Instance owner;
    owner.id = 12;
    owner.ever_alive = true;
    {
        Player p(&trace);
        auto& archive = p.m_syncArchive;
        const std::array<const void*, 18> addresses{
            &p.favor, &p.favor_earned, &p.entering_favor, &p.extra_favor, &p.suzerain_multiplier,
            &p.alliance_multiplier, &p.bonus_percent, &p.influence_favor, &p.route_favor, &p.slot_favor,
            &p.trade_route_modifier, &p.emergency_target, &p.emergency_member, &p.great_person_favor,
            &p.bid_cost_modifier, &p.refunds, &p.wants_meeting, &p.reported_points};
        check(archive.owner == &p && &archive.m_classInstance == &p && p.m_pPlayer.IsNULL() &&
              archive.header.m_typeName == "Player::Congress" && archive.variables.size() == addresses.size() &&
              trace.count == addresses.size() && trace.names[16] == "m_bWantsCongresstoMeet",
              "Congress owns all 18 registrations");
        for (unsigned i = 0; i < addresses.size(); ++i)
            check(archive.variables[i].value == addresses[i] &&
                  archive.variables[i].dirty == ((i >= 6 && i <= 10) || i == 15),
                  "constructor resets just the tables and refunds");
        p.ChangeDiplomaticFavor(7, -1);
        p.ChangeResolutionEffectRefundPercent(2, 1, 25);
        p.Initialize(owner);
        check(p.m_pPlayer.get() == &owner && archive.GetID() == 0x54000c && p.favor == 7 &&
              archive.variables[0].dirty && p.refunds.empty(), "parent, participant ID and selective reset");
        p.Uninitialize();
        check(archive.GetID() == UINT32_MAX && p.m_pPlayer.get() == &owner, "only sync ID is invalidated");
    }
    check(trace.ordered && trace.released == 18 && trace.detached, "reverse release before detach");
    Trace failed;
    failed.fail_at = 16;
    try {
        Player partial(&failed);
    } catch (const std::runtime_error&) {
        check(failed.ordered && failed.released == 16 && failed.detached, "release completed fields on unwind");
    }
    check(failed.count == 16 && failed.detached, "registration failure stops construction");
    Simulation::Components::PlayerManager roster;
    Player::Register(roster, "Congress", Player::Create);
    auto& slot = roster.roster[0];
    slot.AddComponent(roster.entries.at(0).m_kCreator());
    auto* player = Player::Edit(roster, slot);
    check(player && Player::Get(roster, 0) == player && !player->favor, "factory supplies the owned player component");
    slot.Clear();
}

void test_lifecycle() {
    GameCore::Player::Congress p;
    p.Initialize(7, true, 3, 2);
    check(p.id == 7 && p.archive_id == 0x540007 && p.slot_favor.size() == 2 &&
          p.bonus_percent.size() == 3 && p.route_favor.size() == 3 &&
          p.influence_favor.size() == 3 && p.trade_route_modifier.size() == 3, "Congress archive and sizes");
    p.ChangeDiplomaticFavor(14, -1);
    p.StoreDiplomaticFavorEnteringCongress();
    p.ChangeDiplomaticFavor(-5, -1);
    p.ChangeExtraFavorPerTurn(6);
    p.SetLastTurnConsideredCongress(19);
    p.SetCongressCompletedTurn(23);
    std::vector<bool> meetings;
    p.report = [&](Hash event) {
        check(event == 0x23aceece, "meeting report type");
        meetings.push_back(p.wants_meeting);
    };
    p.ChangeWantsCongressToMeet(true);
    p.ChangeWantsCongressToMeet(true);
    p.ChangeWantsCongressToMeet(false);
    check(meetings == std::vector<bool>{true, true, false}, "report after every write");

    const auto bonus = GameCore::MinorCivBonusTypes(1);
    p.ChangeSendInfluenceTokenFavorByBonusType(bonus, 3);
    p.ChangeSendTradeRouteFavorByBonusType(bonus, 4);
    p.ChangeSendTradeRouteByBonusTypeModifier(1, 17);
    p.ChangeResolutionEffectRefundPercent(9, 1, 3);
    p.ChangeSuzerainFavorByBonusType(0, 2);
    p.ChangeFavorFromGovernmentSlots(4, 0);
    p.ResetTables(2, 1);
    check(p.refunds.empty() && p.bonus_percent.size() == 2 && !p.GetSuzerainFavorByBonusType(0) &&
          p.slot_favor.size() == 1 && !p.GetFavorFromGovernmentSlots(0) &&
          std::ranges::equal(p.trade_route_modifier, std::vector<Int>(2)) &&
          p.influence_favor.size() == 2 && !p.GetSendInfluenceTokenFavorByBonusType(bonus) &&
          p.route_favor.size() == 2 && !p.GetSendTradeRouteFavorByBonusType(bonus), "reset indexed tables");
    check(p.favor == 9 && p.favor_earned == 14 && p.GetDiplomaticFavorEnteringCongress() == 14 &&
          p.GetExtraFavorPerTurn() == 6 && p.GetLastTurnConsideredCongress() == 19 &&
          p.GetCongressCompletedTurn() == 23, "balances, modifiers and turns survive reset");
    p.Uninitialize();
    check(p.archive_id == UINT32_MAX && p.id == 7 && p.favor == 9, "only archive ID cleared");
    p.Initialize(4, false, 0, 0);
    check(p.id == 4 && p.archive_id == UINT32_MAX && p.slot_favor.empty(), "nonparticipant reset");
}

void test_rates() {
    auto m = fixture();
    auto& p = m.players.at(0);
    m.rules.baseline = 2;
    p.extra_favor = 1;
    m.rules.suzerain = 3;
    p.suzerain_multiplier = 25;
    p.ChangeSuzerainFavorByBonusType(2, 25);
    m.alive_influence = {{0,2}, {0,-1}, {2,2}};
    check(m.CalculateSuzerainFavor(0) == 7, "truncate each minor separately");

    m.rules.grievances_start = 10;
    m.rules.grievances = {5, -4, 1};
    p.grievances_from[0] = 800;
    m.players[1].grievances_from[0] = 17;
    m.players[2].grievances_from[0] = 5;
    check(m.CalculateGrievancesFavor(0) == -2 && m.CalculateGrievancesFavor(2) == 1,
          "incoming grievances exclude self and truncate toward zero");
    m.rules.co2 = {7, -3, 0};
    m.average_last_co2 = 60;
    p.this_co2 = 195;
    p.last_co2 = 100;
    check(m.CalculateCO2Favor(0) == -3 && m.CalculateCO2Favor(2) == 0, "climate caps");
    p.this_co2 = 170;
    check(m.CalculateCO2Favor(0) == -1, "climate delta");
    p.cities = {{true,0,true}, {true,1,true}, {false,2,true}, {true,5,false}};
    m.rules.owned_capital = -5;
    check(m.CalculateOriginalCapitalFavor(0) == -5, "only other majors' original capitals");

    p.tourism = 3;
    p.policies = 2;
    p.buildings = 4;
    p.government = 1;
    p.government_favor = 2;
    p.slot_counts = {{1, 4}, {2, 2}};
    p.ChangeFavorFromGovernmentSlots(-1, 1);
    p.ChangeFavorFromGovernmentSlots(3, 2);
    p.trade = 1;
    p.alliances = 4;
    p.delegation = 5;
    p.embassy = 2;
    const auto result = p.GetDiplomaticFavorPerTurn(m, true);
    const std::vector<Int> values{2,1,7,3,2,4,-1,-2,-5,8,1,4,5,2};
    check(result.value_q8 == 31 * 256 && result.steps_q8.size() == values.size(), "favor Q8");
    for (std::size_t i = 0; i < values.size(); ++i) {
        check(result.steps_q8[i] == std::pair{static_cast<Source>(i), values[i]*256}, "source order");
    }
    p.anarchy = true;
    const auto compact = p.GetDiplomaticFavorPerTurn(m, false);
    check(compact.value_q8 == 23*256 && compact.steps_q8.empty(), "anarchy removes slots");
    p.anarchy = false;
    p.government_favor = -6;
    check(p.GetDiplomaticFavorPerTurn(m, true).steps_q8.size() == 13, "nonpositive government");
    p.government_favor = 5;
    p.government = -1;
    check(p.GetDiplomaticFavorPerTurn(m, true).value_q8 == 23*256, "no government");

    Simulation::ResourceClimate resources;
    GameCore::Game::Climate::Manager climate{resources};
    m.climate = &climate;
    climate.EditValues().average_last_co2 = 60;
    climate.EditValues().this_co2[0] = 179;
    climate.EditValues().last_co2[0] = 100;
    check(m.CalculateCO2Favor(0) == -2, "live climate overrides supplied values");
    Simulation::Policies::Rules definitions;
    Simulation::Policies::PlayerPolicies policies(definitions);
    p.current_policies = &policies;
    policies.slots = {{0, 0}, {1, 1}};
    policies.SetFavorPerTurnFromPolicy(GameCore::PolicyTypes(0), 5);
    policies.SetFavorPerTurnFromPolicy(GameCore::PolicyTypes(1), -1);
    const auto live = p.GetDiplomaticFavorPerTurn(m, true);
    check(live.value_q8 == 24 * 256 && live.steps_q8.at(4) == std::pair{Source::policies, 4 * 256} &&
          live.steps_q8.at(6) == std::pair{Source::co2, -2 * 256}, "live policies and climate");
    policies.slots.clear();
    climate.EditValues().last_co2[0] = 120;
    check(p.GetDiplomaticFavorPerTurn(m, false).value_q8 == 22 * 256, "sources re-evaluated each time");
}

void test_costs() {
    Rules r;
    check(r.GetFavorCostOfVotes(-3) == 30 && r.GetFavorCostOfVotes(0) == 0 &&
          r.GetFavorCostOfVotes(1) == 0 && r.GetFavorCostOfVotes(2) == 10, "vote cost");
    check(r.GetMaxVoteswithFavor(-10) == 1 && r.GetMaxVoteswithFavor(0) == 1 &&
          r.GetMaxVoteswithFavor(29) == 2 && r.GetMaxVoteswithFavor(30) == 3, "vote limits");
    r.economic = Simulation::Economic{50};
    check(r.GetFavorCostOfVotes(3) == 12 && r.GetMaxVoteswithFavor(12) == 3,
          "scale five before multiplication");
}

using GameCore::PlayerTypes;
using GameCore::Congress::ResolutionTarget;

std::vector<Int> choices(const GameCore::Congress::Resolution& r, Int id) {
    std::vector<Int> result;
    r.GetResolutionTargets(id, r.definition_kind, result);
    return result;
}

ResolutionTarget::Indices chosen(const ResolutionTarget& target) {
    ResolutionTarget::Indices result;
    target.GetChosenTargetIndices(result);
    return result;
}

template<class Target>
void test_target_lifetime(TargetKind kind, std::set<const void*>& empty_lists) {
    using GameCore::Congress::Resolution;
    using T = typename Target::Value;
    static_assert(sizeof(ResolutionTarget) == 8 && sizeof(Target) == 0x710);
    auto m = fixture();
    m.target_definitions[kind] = {{501,"A"}, {502,"B"}};
    std::weak_ptr<ResolutionTarget> saved;
    {
        Resolution r(7, kind);
        auto& t = *r.target;
        saved = r.target;
        check(dynamic_cast<Target*>(&t) && !t.GetFinalTargetIndex() && chosen(t) == ResolutionTarget::Indices{},
              "value initialized concrete target");
        Resolution wrong(8, kind == TargetKind::player ? TargetKind::religion : TargetKind::player);
        const auto& empty = wrong.target->GetPossibleResolutionTargetsFor(PlayerTypes{1}, T{});
        check(empty.empty() && empty_lists.insert(&empty).second &&
              &wrong.target->GetPossibleResolutionTargetsFor(PlayerTypes{-1}, T{}) == &empty,
              "one stable empty vector for each mismatched overload");
        const Hash values[]{1,0,1};
        for (Int i = 0; i < 64; ++i) {
            const auto p = static_cast<PlayerTypes>(i);
            const auto& list = t.GetPossibleResolutionTargetsFor(p, T{});
            check(list.empty() && !list.capacity(), "empty typed vector");
            t.SetPossibleResolutionTargetsByHashFor(m, p, values);
            t.SubmitTarget(m, p, static_cast<T>(i));
            check(list.size() == 3 && list[0] == T{1} && list[1] == T{} && list[2] == T{1},
                  "typed option reference survives growth");
        }
        const auto submitted = chosen(t);
        for (Hash i = 0; i < 64; ++i) check(submitted[i] == i, "independent typed choices");
        r.options[63] = r.winner = 2;
        r.votes[1] = 9;
        std::weak_ptr<ResolutionTarget> displaced = wrong.target;
        wrong = r;
        check(displaced.expired() && wrong.target == r.target && saved.use_count() == 2 &&
              wrong.type == 7 && wrong.winner == 2 && wrong.options == r.options && wrong.votes == r.votes,
              "copy assignment replaces target and copies ballot");
        r.InitializeTarget();
        displaced = r.target;
        check(!saved.expired() && chosen(*r.target)[63] == 0 && chosen(*wrong.target)[63] == 63,
              "reinitialization leaves archived choices live");
        r = std::move(wrong);
        check(displaced.expired() && !wrong.target && saved.lock() == r.target &&
              r.votes[1] == 9 && r.options[63] == 2 && r.winner == 2 && choices(r, 63) == std::vector<Int>{1,0,1},
              "move assignment transfers populated target and releases prior owner");
    }
    check(saved.expired(), "last resolution releases concrete target");
}

void test_target_lifetimes() {
    std::set<const void*> empty_lists;
    test_target_lifetime<GameCore::Congress::ResolutionPlayerTarget>(TargetKind::player, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionReligionTarget>(TargetKind::religion, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionResourceTarget>(TargetKind::resource, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionUnitPromotionTarget>(TargetKind::promotion_class, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionDistrictTarget>(TargetKind::district, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionPolicyTarget>(TargetKind::policy, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionGovernmentTarget>(TargetKind::government, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionProjectTarget>(TargetKind::project, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionGreatWorkObjectTarget>(TargetKind::great_work_object, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionGreatPersonClassTarget>(TargetKind::great_person_class, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionMinorCivBonusTarget>(TargetKind::minor_civ_bonus, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionGovernorTarget>(TargetKind::governor, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionYieldTarget>(TargetKind::yield, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionBuildingTarget>(TargetKind::building, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionFeatureTarget>(TargetKind::feature, empty_lists);
    test_target_lifetime<GameCore::Congress::ResolutionUnitOperationTarget>(TargetKind::unit_operation, empty_lists);
}

void test_resolution() {
    auto m = fixture();
    GameCore::Congress::Resolution r(2);
    check(r.GetSelectedOption() == -1 && r.GetSelectedOption(63) == -1 &&
          r.GetSelectedOption(-1) == -1 && r.winner == -1 && r.type == 2 && r.target,
          "initial resolution");
    check(!r.IsVotingAllowed(Congress::special) && r.IsVotingAllowed(Congress::regular), "segment");
    check(!r.SetPlayerVotes(-1, 3) && !r.SetPlayerVotes(64, 2) &&
          r.GetPlayerVotes(64) == 0 && r.SetPlayerVotes(63, -6) && !r.GetPlayerVotes(63),
          "resolution vote bounds");
    r.options[0] = 2;
    r.Reset(true);
    check(r.GetTotalVotes() == -64 && r.options[0] == 2, "inactive reset leaves options");
    r.Reset(false);
    r.SetPlayerVotes(0, 5);
    GameCore::Congress::Resolution copy;
    copy.Copy(r);
    r.SetPlayerVotes(0, 1);
    check(copy.GetTotalVotes() == 5 && copy.target == r.target, "independent votes, shared target");

    auto& t = *r.target;
    m.alive_majors = {2,0};
    t.FindResolutionOptions(m);
    m.alive_majors = {0,1,2};
    t.SetPlayerChoiceToDefault(PlayerTypes{0});
    t.SetFinalTarget(2);
    check(choices(r, 0) == std::vector<Int>{2,0} && static_cast<Int>(chosen(t)[2]) == -1 &&
          r.DidPlayerChooseWinningTarget(0) && !r.DidPlayerChooseWinningTarget(-1), "target order");
    GameCore::Definition::Resolution d{2,102};
    d.validator = "validate";
    m.validate_targets = [](const auto& def, Int player, const std::vector<Hash>& possible)
        -> std::optional<std::vector<Hash>> {
        check(def.id == 2 && possible == std::vector<Hash>{0,1,2}, "validator input");
        if (player == 0) return std::nullopt;
        if (player == 1) return std::vector<Hash>{2,1};
        return std::vector<Hash>{};
    };
    r.FindResolutionOptions(m, d);
    check(choices(r, 0).size() == 3 && choices(r, 1).front() == 2 && choices(r, 2).empty(),
          "per-player scripted validation");
    m.resolutions.push_back(r);
    m.definitions.push_back({2,102});
    m.FindResolutionOptions();
    check(choices(r, 2).size() == 3, "rebuild options");
}

struct TargetCase { Hash kind; std::string_view key; };
constexpr TargetCase kinds[] = {
    {0x971e421c, "PlayerType"}, {0x2999974a, "ReligionType"},
    {0x855d97a5, "ResourceType"}, {0x3fb57bdb, "UnitPromotionClass"},
    {0x080d3734, "DistrictType"}, {0xff7a3d6f, "PolicyType"},
    {0x5f149060, "GovernmentType"}, {0xef09d10b, "ProjectType"},
    {0x9ecbb9d8, "GreatWorkObjectType"}, {0xa0ac91ec, "GreatPersonClassType"},
    {0x12739664, "MinorCivBonusType"}, {0xa886d6d0, "GovernorType"},
    {0xb1ee7844, "YieldType"}, {0xd8a30267, "BuildingType"},
    {0xdf6d7483, "FeatureType"}, {0x9bccf485, "OperationType"},
};

void test_targets() {
    auto m = fixture();
    m.alive_majors = {2, 0, 1};
    m.religions = {2, 1};
    GameCore::Congress::Resolution empty;
    check(empty.GetResolutionType() == -1 && empty.GetWinningPlayer() == -1 &&
          !empty.GetResolutionTypeString() && empty.GetTargetTypeString(m).empty() &&
          empty.GetSelectedOption(63) == -1 && empty.GetTotalVotes() == 0, "empty resolution");
    empty.InitializeTarget();
    check(!empty.target && !GameCore::Congress::Resolution(-1, TargetKind::government).target &&
          !GameCore::Congress::Resolution(3, static_cast<TargetKind>(0)).target, "no inferred target for missing kind");
    empty.InitializeTarget(TargetKind::government);
    auto saved = empty.target;
    empty.InitializeTarget(static_cast<TargetKind>(0x12345678));
    check(saved && saved == empty.target, "unrecognized explicit hash leaves existing target");

    for (auto [hash, key] : kinds) {
        const auto kind = static_cast<TargetKind>(hash);
        const bool player = kind == TargetKind::player;
        const bool religion = kind == TargetKind::religion;
        m.target_definitions[kind] = {{501, "A"}, {502, "B"}, {0xf1234567, "C"}};
        GameCore::Congress::Resolution r(3, kind);
        check(r.target && r.GetResolutionTypeString() == key && r.GetResolutionType() == 3 &&
              r.GetWinningPlayer() == -1 && r.IsBiddingAllowed(Congress::special) &&
              !r.IsBiddingAllowed(Congress::regular), "typed constructor and bidding");
        auto previous = r.target;
        r.InitializeTarget();
        check(r.target && r.GetResolutionTypeString() == key && r.target != previous, "definition kind fallback");
        auto& t = *r.target;
        check(t.GetResolutionTypeString() == key && r.GetResolutionTypeString() == key &&
              t.GetFinalTargetIndex() == 0 && static_cast<Int>(chosen(t)[1]) == 0, "zeroed concrete target and key");
        const Hash prior[]{1};
        t.SetPossibleResolutionTargetsByHashFor(m, PlayerTypes{63}, prior);
        t.SetPossibleResolutionTargetsByHashFor(m, PlayerTypes{2}, prior);
        r.SubmitTargetAndOption(m, 63, kind, 17, 1);
        t.FindResolutionOptions(m);
        const auto expected = player ? m.alive_majors : religion ? m.religions : std::vector<Int>{0,1,2};
        check(choices(r, 2) == expected && choices(r, 0) == expected &&
              choices(r, 63) == std::vector<Int>{1} && static_cast<Int>(chosen(t)[63]) == 17 && static_cast<Int>(chosen(t)[2]) == -1,
              "live options rebuilt without touching other slots");
        if (player) {
            const Hash raw_ids[]{2,0,1,99};
            t.SetPossibleResolutionTargetsByHashFor(m, PlayerTypes{2}, raw_ids);
        } else {
            m.target_definitions[kind].pop_back();
        }
        std::vector<Hash> hashes{555};
        t.GetPossibleResolutionTargetHashesFor(m, PlayerTypes{2}, hashes);
        const auto exported = player ? std::vector<Hash>{2,0,1,99} :
            religion ? std::vector<Hash>{502} : std::vector<Hash>{501,502};
        if (!player) m.target_definitions[kind].push_back({0xf1234567, "C"});
        check(hashes == exported, "hash export resets output and skips invalid definition indices");
        const Hash returned[] = {0xf1234567, 88, 0, 502, 502};
        t.SetPossibleResolutionTargetsByHashFor(m, PlayerTypes{2}, returned);
        const std::vector<Int> raw{static_cast<Int>(0xf1234567), 88, 0, 502, 502};
        check(choices(r, 2) == (player ? raw : std::vector<Int>{2,0,1,1}) &&
              choices(r, 1) == expected, "ordered lookup, duplicate preservation, raw player IDs");
        t.SetPlayerChoiceToDefault(PlayerTypes{2});
        check(static_cast<Int>(chosen(t)[2]) == choices(r, 2)[0], "default uses the first validated value");
        r.SubmitTargetAndOption(m, 2, kind, 1, 1);
        t.SetFinalTarget(1);
        ResolutionTarget::Indices indices;
        indices.fill(123);
        check(t.GetChosenTargetIndices(indices, &m) == (player ? 64 : 3) && indices == chosen(t) &&
              indices[0] == UINT32_MAX && indices[2] == 1 && t.GetFinalTargetIndex() == 1 &&
              r.DidPlayerChooseWinningTarget(2), "copy all voters and return collection capacity");
        check(t.GetTargetTypeString(m) == (player ? "1" : "B") &&
              r.GetTargetTypeString(m) == (player ? "1" : "B"), "modifier target type");
        t.SetFinalTarget(0xf1234567);
        if (!player) check(t.GetTargetTypeString(m) == "C", "final hash lookup");
        t.SetFinalTarget(0xffffffff);
        check(t.GetTargetTypeString(m) == (player ? "-1" : ""), "missing modifier target");
    }
}

void test_target_strings() {
    using GameCore::ResolutionTypes;
    const auto ballot = static_cast<ResolutionTypes>(0x80000303u);
    for (const auto& entry : kinds) {
        const auto kind = static_cast<TargetKind>(entry.kind);
        const bool player = kind == TargetKind::player;
        const bool religion = kind == TargetKind::religion;
        const bool operation = kind == TargetKind::unit_operation;
        auto m = fixture();
        m.definitions = {{3, 0x80000303u}};
        m.resolutions.emplace_back(4, kind);
        m.resolutions.emplace_back(3, kind);
        m.resolutions.emplace_back(3, kind);
        auto& r = m.resolutions[1];
        auto& target = *r.target;
        auto& rows = m.target_definitions[kind];
        rows = {{501, "TYPE_A", "Name A", "Action A"}, {502, "TYPE_B", "Name B", "Action B"},
                {503, "TYPE_C", "Name C", "Action C"}};
        m.civilization_names = {{PlayerTypes{1}, "CIV_B"}, {PlayerTypes{0}, "CIV_A"}};
        m.religions = {1, 0};
        m.religion_names[GameCore::ReligionTypes{1}] = "Custom B";
        target.FindResolutionOptions(m);
        const Hash ids[]{1, 2, 0, 1, UINT32_MAX};
        target.SetPossibleResolutionTargetsByHashFor(m, PlayerTypes{2}, ids);
        if (!religion) rows.pop_back(); // Make option 2 stale.

        ResolutionTarget::Options<String::Basic> out;
        out.emplace_back("stale");
        m.GetPossibleResolutionTargets(PlayerTypes{2}, ballot, out);
        const char* a = operation ? "Action A" : "Name A";
        const char* b = operation ? "Action B" : religion ? "Custom B" : "Name B";
        if (player) {
            check(out.size() == 5 && out[0] == "CIV_B" && out[1] == "Unknown Civ" &&
                  out[2] == "CIV_A" && out[3] == "CIV_B" && out[4] == "Unknown Civ",
                  "player targets use civilization names and preserve missing players");
        } else {
            const bool named = religion || kind == TargetKind::resource;
            check(out.size() == 3 && out[0] == (named ? b : "TYPE_B") &&
                  out[1] == (named ? a : "TYPE_A") && out[2] == out[0],
                  "first ballot match, ordinary target strings in order");
        }
        m.GetPossibleResolutionTargetsForUI(PlayerTypes{2}, ballot, out);
        if (player)
            check(out.size() == 5 && out[0] == "1" && out[1] == "2" && out[2] == "0" &&
                  out[3] == "1" && out[4] == "4294967295", "player options use unsigned decimal");
        else
            check(out.size() == 3 && out[0] == b && out[1] == a && out[2] == b,
                  "display strings skip stale or unfounded entries");
        m.GetPossibleResolutionTargetsForUI(PlayerTypes{2}, ResolutionTypes{99}, out);
        check(out[0] == (player ? "1" : b), "missing ballot preserves strings");
        target.GetPossibleResolutionTargetStrings(m, PlayerTypes{63}, out);
        check(out.size() == 0, "empty option list clears output");

        target.SetFinalTarget(1);
        check(target.GetTargetStringForUI(m) == (player ? "1" : b), "final target by index");
        target.SetFinalTarget(502);
        check(target.GetTargetStringForUI(m) == (player ? "502" : religion ? "" : b),
              "only definition-backed final names accept hashes");
        target.SetFinalTarget(UINT32_MAX);
        check(target.GetTargetStringForUI(m) == (player ? "-1" : ""), "missing final target");

        r.SubmitTargetAndOption(m, 0, kind, 502, 1);
        r.SubmitTargetAndOption(m, 1, kind, 2, 1);
        r.SubmitTargetAndOption(m, 63, kind, player ? -2 : 1, 1);
        ResolutionTarget::Names names;
        names.fill("stale");
        target.GetChosenTargetNames(m, names);
        check(names[0] == (player ? "502" : "") && names[1] == (player ? "2" : "") &&
              names[2] == "" && names[63] == (player ? "4294967294" : b),
              "chosen slots use indices, clear misses and skip the -1 sentinel");
        for (int i = 3; i < 63; ++i)
            check(names[i] == (player ? "0" : a), "inactive zero-valued slots are also written");
    }
}

void test_resolution_lookup() {
    auto m = fixture();
    m.definitions = {{7, 1}, {1, 0xfa321234}, {6, 0x7ff}, {2, 0x800}};
    auto& d = m.definitions[1];
    d.kind = TargetKind::building;
    check(d.GetCollectionIndex() == 1 && d.GetTargetKindHash() == 0xd8a30267 &&
          m.FindResolutionDefinition(1) == &d && m.FindResolutionDefinition(d.hash) == &d &&
          !m.FindResolutionDefinition(5000), "definition uses collection index before hash");
    check(GetResolutionTypeIndex(m.definitions, 1) == 1 &&
          GetResolutionTypeIndex(m.definitions, d.hash) == 1 &&
          m.GetResolutionIndex(static_cast<Int>(d.hash)) == 1 &&
          m.GetResolutionIndex(7) == 7 && m.GetResolutionIndex(0x800) == 2 &&
          m.GetResolutionIndex(0x7ff) == -1 && m.GetResolutionIndex(0x801) == -1 &&
          m.FindResolutionDefinition(0x7ff) == &m.definitions[2],
          "GetIndex tests the hash threshold while direct definition lookup does not");
    m.resolutions.emplace_back(6);
    m.history.try_emplace(6, 6);
    auto& r = m.resolutions.back();
    m.segment = Congress::regular;
    check(r.MatchesType(6) && !r.MatchesType(0x7ff) && !m.FindResolution(0x7ff) &&
          !m.FindOldResolution(0x7ff) && !m.GetResolutionTypeString(0x7ff) &&
          !m.SubmitResolutionVotes(1, 0x7ff, 1) && !r.votes[1] &&
          m.SubmitResolutionVotes(1, 6, 1) && r.votes[1] == 1,
          "current lookup, archived lookup and votes share index conversion");
}

void test_decisions() {
    constexpr Hash hash = 0x81234567;
    constexpr Int by_hash = static_cast<Int>(hash);
    auto m = fixture();
    m.definitions = {{5, hash}, {6, 3006}};
    for (const auto& c : kinds) {
        const auto kind = static_cast<TargetKind>(c.kind);
        const bool promotion = kind == TargetKind::promotion_class;
        m.definitions.front().kind = kind;
        auto& defs = m.target_definitions[kind];
        defs = {{0x98765432, "A"}, {0x12000, "B"}};
        if (kind != TargetKind::player) {
            check(GetTargetTypeHash(defs, 0) == defs[0].hash && GetTargetTypeHash(defs, 1) == defs[1].hash &&
                  GetTargetTypeHash(defs, 2) == UINT32_MAX && GetTargetTypeHash(defs, 0x800) == 0x800 &&
                  m.GetTargetHash(kind, 0) == defs[0].hash && m.GetTargetHash(kind, 0x7ff) == UINT32_MAX &&
                  m.GetTargetHash(kind, by_hash) == hash, "typed hash conversion and pass-through");
        }

        m.resolutions.clear();
        m.resolutions.emplace_back(6, kind == TargetKind::player ? TargetKind::religion : TargetKind::player);
        m.resolutions.emplace_back(5, kind);
        m.resolutions.emplace_back(5, kind);
        auto& wrong = m.resolutions[0];
        auto& other = *wrong.target;
        m.religions = {0};
        m.target_definitions[TargetKind::religion] = {{501, "A"}};
        other.FindResolutionOptions(m);
        const auto saved = chosen(other);
        const auto prior = choices(wrong, 1);
        wrong.SubmitTargetAndOption(m, 64, kind, by_hash, 1);
        check(chosen(other) == saved, "wrong-kind method skips invalid player");
        std::vector<Int> out{43};
        wrong.GetResolutionTargets(1, kind, out);
        check(out.empty() && !m.SubmitResolutionDecisionFromUi(1, 6, kind, 0, 12) &&
              wrong.options[1] == -1 && m.SubmitResolutionDecision(1, 6, kind, 1, 12) &&
              wrong.options[1] == 12 && chosen(other) == saved && choices(wrong, 1) == prior,
              "wrong-kind position rejected, direct decision writes just the option");
        wrong.SubmitTargetAndOption(m, 64, kind, 1, 33);
        check(wrong.options[1] == 12 && chosen(other) == saved, "option bounds independent of dispatch");

        auto& r = m.resolutions[1];
        auto& t = *r.target;
        defs.resize(10);
        const Hash list[]{9, 4, 9, 0};
        t.SetPossibleResolutionTargetsByHashFor(m, PlayerTypes{63}, list);
        r.SubmitTargetAndOption(m, 63, kind, -1, 0);
        out = {42};
        m.GetPossibleResolutionTargets(63, 99, kind, out);
        r.GetResolutionTargets(-1, kind, out);
        r.GetResolutionTargets(64, kind, out);
        check(out == std::vector<Int>{42}, "invalid player and missing resolution preserve output");
        check(r.MatchesType(5) && !wrong.MatchesType(5), "resolution type predicate");
        r.GetResolutionTargets(63, kind, out);
        check(out == std::vector<Int>{9, 4, 9, 0}, "resolution copies the matching vector");
        out[0] = 0;
        m.GetPossibleResolutionTargets(63, by_hash, kind, out);
        check(out == std::vector<Int>{9, 4, 9, 0}, "manager resolves the first match and copies in order");
        r.SubmitTargetAndOption(m, 63, kind, 88, -13);
        check(static_cast<Int>(chosen(t)[63]) == 88 && r.options[63] == -13 && r.options[0] == -1,
              "direct typed write has no option or availability filter");
        check(!m.SubmitResolutionDecisionFromUi(63, 5, kind, -1, 1) &&
              !m.SubmitResolutionDecisionFromUi(63, 5, kind, 4, 1) &&
              !m.SubmitResolutionDecisionFromUi(-1, 5, kind, 0, 1) &&
              !m.SubmitResolutionDecisionFromUi(63, 99, kind, 0, 1) &&
              !m.SubmitResolutionDecision(63, 99, kind, 1, 1) &&
              static_cast<Int>(chosen(t)[63]) == 88 && r.options[63] == -13, "rejections preserve choice");
        check(m.SubmitResolutionDecision(63, by_hash, kind, 400, 3) &&
              static_cast<Int>(chosen(t)[63]) == 400 && r.options[63] == 3 &&
              m.SubmitResolutionDecision(63, 5, kind, by_hash, 4) == promotion &&
              static_cast<Int>(chosen(t)[63]) == (promotion ? by_hash : 400) && r.options[63] == (promotion ? 4 : 3),
              "direct submissions use the supplied value and promotion class is unsigned");
        check(m.SubmitResolutionDecisionFromUi(63, by_hash, kind, 1, 2) &&
              static_cast<Int>(chosen(t)[63]) == 4 && r.options[63] == 2 && m.resolutions.back().options[63] == -1 &&
              m.SubmitResolutionDecisionFromUi(63, 5, kind, 3, 0) && static_cast<Int>(chosen(t)[63]) == 0 &&
              r.options[63] == 0 && !r.GetTotalVotes(), "list position is checked independently of value");
        r.target.reset();
        out = {13};
        r.GetResolutionTargets(63, kind, out);
        check(out == std::vector<Int>{13} && !m.SubmitResolutionDecisionFromUi(63, 5, kind, 0, 7) &&
              m.SubmitResolutionDecision(63, 5, kind, 1, 8) && r.options[63] == 8,
              "absent target leaves output intact and permits a direct option");
    }
}

void test_target_session() {
    auto m = fixture();
    GameCore::Random rng;
    m.segment = Congress::regular;
    m.definitions = {{7, 3107}, {8, 3108, true}};
    auto& d = m.definitions.front();
    d.kind = TargetKind::building;
    d.validator = "custom";
    d.type = "RES_A";
    d.effects = {{1, "selected"}, {2, "rejected"}, {1, "second"}};
    m.definitions.back().kind = TargetKind::religion;
    m.religions = {2};
    m.target_definitions[TargetKind::religion] = {{301,"R0"}, {302,"R1"}, {303,"R2"}};
    auto& buildings = m.target_definitions[TargetKind::building];
    for (Hash i = 0; i < 80; ++i) buildings.push_back({1000 + i, "B" + std::to_string(i)});
    std::vector<Int> validators;
    m.validate_targets = [&](const auto& def, Int player, const std::vector<Hash>& choices)
        -> std::optional<std::vector<Hash>> {
        check(def.type == "RES_A" && def.validator == "custom" && choices.size() == 80 &&
              choices.front() == 1000 && choices.back() == 1079, "named validator and hash arguments");
        validators.push_back(player);
        if (player == 1) return std::nullopt;
        return std::vector<Hash>{1079, 4000, 1078};
    };
    m.OnNewPhaseStarted(-1, rng);
    check(validators == m.alive_majors && rng.calls == 2 && m.resolutions.size() == 2 &&
          choices(m.resolutions[0], 0) == std::vector<Int>{79,78} &&
          choices(m.resolutions[0], 1).size() == 80 &&
          choices(m.resolutions[1], 1) == m.religions, "ordinary and injected target dispatch");
    auto& r = m.resolutions[0];
    check(m.SubmitResolutionDecisionFromUi(1, 3107, TargetKind::building, 78, 1),
          "explicit decision from filtered list");
    m.players[1].favor = 100;
    check(m.SubmitResolutionVotes(1, 3107, 2) && m.players[1].favor == 90, "vote by hash");
    std::vector<std::string> effects;
    m.destroy_congress_object = [&] {
        check(r.winner == -1, "previous effects removed before results");
        effects.push_back("remove");
    };
    m.RemoveEffects();
    check(effects == std::vector<std::string>{"remove"}, "destroy Congress modifier object");
    effects.clear();
    m.attach_modifier = [&](const auto& name, std::string_view key, const auto& value, bool flag) {
        check(flag && key == "BuildingType" && value == "B78" && r.target->GetFinalTargetIndex() == 78,
              "large collection, favor tie break, typed modifier argument");
        effects.push_back(name);
    };
    VotingStats a(m.players[0]), b(m.players[1]);
    m.OnPhaseEnded();
    check(effects == std::vector<std::string>{"remove","selected","second"} &&
          r.GetWinningPlayer() == 0 && chosen(*r.target)[0] == 79 &&
          b.points() == 512 && a.points() == 256 &&
          m.resolutions[1].target->GetFinalTargetIndex() == 2 && rng.calls == 2,
          "victory points, defaults and winner without extra draws");
    check(m.FindResolution(3107) == &r && m.FindResolution(8) == &m.resolutions[1] &&
          !m.FindResolution(99) && !m.FindOldResolution(7) &&
          std::string_view(m.GetResolutionTypeString(3108)) == "ReligionType" &&
          !m.GetResolutionTypeString(999), "current lookup, type string and empty archive");
    auto shared = r.target;
    m.validate_resolutions = [](const auto&) { return std::vector<Hash>{8, 999}; };
    m.OnNewPhaseStarted(0, rng);
    check(!m.FindResolution(7) && m.FindResolution(3108) && m.FindOldResolution(3107) &&
          m.FindOldResolution(7)->target == shared && !m.FindOldResolution(999) && rng.calls == 3,
          "archive target sharing and processor index lookup");
}

void test_session_queries() {
    auto m = fixture();
    m.resolutions.emplace_back(2);
    m.discussion_definitions = {{3,103,9}, {4,104,10}};
    m.discussions = {{0,1,3,{},8}, {1,1,4,{},9}, {2,0,3,{},10}};
    m.emergencies[{0,9}] = {0,9,8,15};
    m.emergencies[{1,10}] = {1,10,9,12,true};
    std::vector<const GameCore::Congress::Discussion*> items{nullptr};
    std::vector<Int> ids{44};
    m.GetItemsFromLastSession(items, ids);
    check(items.empty() && ids.empty() && m.GetLastCongressTurn() == -1, "no session");
    m.last_regular = 9;
    m.GetItemsFromLastSession(items, ids);
    check(m.GetLastCongressTurn() == 9 && ids == std::vector<Int>{2} &&
          items == std::vector<const GameCore::Congress::Discussion*>{&m.discussions[1], &m.discussions[2]} &&
          items[0]->IsNew(10) && !items[1]->IsNew(10), "regular threshold and prior-turn test");
    m.last_special = 10;
    m.GetItemsFromLastSession(items, ids);
    check(ids.empty() && items == std::vector<const GameCore::Congress::Discussion*>{&m.discussions[2]}, "special threshold");
    m.last_regular = 10;
    m.GetItemsFromLastSession(items, ids);
    check(items.empty() && ids.empty(), "same-turn tie reports neither");
    for (Hash segment : {Congress::regular, Congress::special, Congress::resolution}) {
        m.segment = segment;
        items.push_back(nullptr);
        check(!m.GetActiveDiscussions(items) && items.empty(), "active discussions gated");
    }
    m.segment = 0;
    check(m.GetActiveDiscussions(items) && items == std::vector<const GameCore::Congress::Discussion*>{&m.discussions[0]},
          "only discussions with active emergencies");
}

void test_stock_targets() {
    // Resolutions and the first option-one modifier for each in the XP2
    // gameplay database. Supply a single eligible target and one voter.
    struct Row {
        const char *resolution, *kind, *validator, *modifier, *key, *value;
    };
    constexpr Row rows[] = {
        {"WC_RES_DIPLOVICTORY", "PLAYER", "WC_Validate_DiploVictory",
         "APPLY_INCREASED_DIPLO_VP_TO_PLAYER", "PlayerType", "2"},
        {"WC_RES_LUXURY", "RESOURCE", "WC_Validate_LuxuryBan",
         "NO_CAP_LUXURY_RESOURCE", "ResourceType", "RESOURCE_COFFEE"},
        {"WC_RES_TRADE_TREATY", "PLAYER", "WC_Validate_TradeTreaty",
         "APPLY_TARGET_FREE_TRADE_ROUTE", "PlayerType", "2"},
        {"WC_RES_WORLD_RELIGION", "RELIGION", "WC_Validate_RegliousBan",
         "WC_RES_RELIGIOUS_UNITS_STRENGTH", "ReligionType", "RELIGION_BUDDHISM"},
        {"WC_RES_MERCENARY_COMPANIES", "YIELD", "WC_Validate_YieldBan",
         "WC_RES_UNIT_PRODUCTION_YIELD_DEBUFF", "YieldType", "YIELD_GOLD"},
        {"WC_RES_ARMS_CONTROL", "PLAYER", "WC_Validate_ArmsControlTreaty",
         "WC_RES_MEET_WMD_TARGET", "PlayerType", "2"},
        {"WC_RES_HERITAGE_ORG", "GREATWORKOBJECT", "WC_Validate_GreatWorkObjects",
         "ADD_TOURISM_FROM_GREAT_WORK_OBJECT", "GreatWorkObjectType", "GREATWORKOBJECT_SCULPTURE"},
        {"WC_RES_WORLD_IDEOLOGY", "GOVERNMENT", "WC_Validate_WorldIdeology",
         "GOVT_ADD_WILDCARD_SLOT", "GovernmentType", "GOVERNMENT_DEMOCRACY"},
        {"WC_RES_URBAN_DEVELOPMENT", "DISTRICT", "WC_Validate_UrbanDevelopment",
         "INCREASE_DISTRICT_BUILDING_PRODUCTION", "DistrictType", "DISTRICT_CAMPUS"},
        {"WC_RES_BORDER_CONTROL", "PLAYER", "WC_Validate_BorderControl",
         "APPLY_ALL_DISTRICTS_CULTURE_BOMB_TO_PLAYER", "PlayerType", "2"},
        {"WC_RES_PUBLIC_WORKS", "PROJECT", "WC_Validate_PublicWorks",
         "INCREASE_PROJECT_PRODUCTION", "ProjectType", "PROJECT_LAUNCH_MOON_LANDING"},
        {"WC_RES_PATRONAGE", "GREATPERSONCLASS", "WC_Validate_Patronage",
         "INCREASE_GREAT_PERSON_POINTS", "GreatPersonClassType", "GREAT_PERSON_CLASS_ARTIST"},
        {"WC_RES_GLOBAL_ENERGY_TREATY", "BUILDING", "WC_Validate_PowerBuilding",
         "WC_RES_BUILDING_PRODUCTION_BAN", "BuildingType", "BUILDING_POWER_PLANT"},
        {"WC_RES_SOVEREIGNTY", "MINORCIVBONUS", nullptr,
         "WC_RES_MODIFY_CITY_STATE_TRADE_YIELD", "MinorCivBonusType", "MINOR_CIV_BONUS_SCIENTIFIC"},
        {"WC_RES_MIGRATION_TREATY", "PLAYER", "WC_Validate_MigrationTreaty",
         "APPLY_GROWTH_BONUS_TO_PLAYER", "PlayerType", "2"},
        {"WC_RES_DEFORESTATION_TREATY", "FEATURE", "WC_Validate_DeforestationFeature",
         "WC_RES_DEFORESTATION_BAN", "FeatureType", "FEATURE_FOREST"},
        {"WC_RES_PUBLIC_RELATIONS", "PLAYER", "WC_Validate_MigrationTreaty",
         "APPLY_PLAYER_GRIEVANCES_BUFF", "PlayerType", "2"},
        {"WC_RES_ESPIONAGE_PACT", "UNITOPERATION", "WC_Validate_ESPIONAGE_PACT",
         "WC_RES_OPERATION_CHANCE_BUFF", "OperationType", "UNITOPERATION_SPY_SIPHON_FUNDS"},
        {"WC_RES_MILITARY_ADVISORY", "UNITPROMOTIONCLASS", "WC_Validate_MILITARY_ADVISORY",
         "APPLY_RES_UNIT_COMBAT_BUFF", "UnitPromotionClass", "PROMOTION_CLASS_MELEE"},
    };
    for (const auto& row : rows) {
        auto m = fixture();
        m.segment = Congress::regular;
        m.alive_majors = {2};
        auto& d = m.definitions.emplace_back();
        d.id = 0;
        d.SetResolutionType(row.resolution);
        d.SetTargetKind(row.kind);
        d.SetValidationLua(row.validator);
        d.effects = {{1, row.modifier}};
        const auto hash = GameCore::Utilities::MakeHash(row.value);
        if (d.kind != TargetKind::player) m.target_definitions[d.kind] = {{hash, row.value}};
        m.religions = {0};
        auto& stock = m.stock_validation.emplace();
        stock.resources[hash] = {true, 1, 0, 1};
        stock.wildcard_governments.insert(hash);
        stock.space_projects.insert(hash);
        stock.offensive_spy_probabilities[hash] = 1;
        auto& r = m.resolutions.emplace_back(d.id, d.kind);
        m.FindResolutionOptions();
        check(m.SubmitResolutionDecisionFromUi(2, d.id, d.kind, 0, 1) &&
              m.SubmitResolutionVotes(2, d.id, 1), row.resolution);
        int attached = 0;
        m.attach_modifier = [&](const auto& modifier, std::string_view key, const auto& value, bool flag) {
            check(flag && modifier == row.modifier && key == row.key && value == row.value, row.resolution);
            ++attached;
        };
        VotingStats voter(m.players.at(2));
        m.OnPhaseEnded();
        check(attached == 1 && r.DidPlayerChooseWinningTarget(2) &&
              voter.points() == 256, row.resolution);
    }
}

void test_stock_validation() {
    auto m = fixture();
    auto& stock = m.stock_validation.emplace();
    auto& rows = m.target_definitions;
    rows[TargetKind::resource] = {{401,"A"}, {402,"B"}, {403,"C"}, {404,"D"}};
    stock.resources = {{401,{true,0,0,1}}, {402,{true,0,1,0}},
                       {403,{false,1,1,1,4}}, {404,{true,1,0,0}}};
    stock.consumption_resources = {403,403,401,405};
    m.definitions = {{0,101}, {1,102}, {2,103}, {3,104}};
    m.definitions[0].type = "WC_RES_DIPLOVICTORY";
    m.definitions[1].type = "WC_RES_LUXURY";
    m.definitions[2].type = "WC_RES_WORLD_RELIGION";
    m.definitions[3].type = "WC_RES_TRADE_TREATY";
    m.definitions[3].validator = "WC_Validate_TradeTreaty";
    m.players[0].met = {2};
    m.players[2].met = {0};
    m.segment = Congress::regular;
    GameCore::Random rng;
    m.OnNewPhaseStarted(-1, rng);
    check(m.resolutions.size() == 1 && rng.calls == 1 && m.FindResolution(3) &&
          choices(*m.FindResolution(3), 0) == std::vector<Int>{0,2} &&
          choices(*m.FindResolution(3), 1) == std::vector<Int>{1},
          "stock resolution admission and individual contact checks");
    m.religions = {1};
    stock.resources[402].map_count = 1;
    stock.diplomatic_victory = true;
    const std::vector<Hash> all{104,102,101,103};
    check(stock.CanUseResolutions(m, all) == all, "live religion, victory and sea luxury");
    GameCore::Definition::Resolution d{4,105};
    auto validate = [&](const char* validator, Int player = 0) {
        d.validator = validator;
        return stock.Validate(m, d, player, {801,802});
    };
    auto expect = [&](const char* validator, const std::vector<Hash>& wanted) {
        check(validate(validator) == wanted, validator);
    };
    expect("WC_Validate_LuxuryBan", {402});
    stock.resources[402].map_count = 0;
    stock.resources[404].map_count = 2;
    expect("WC_Validate_LuxuryBan", {402});
    expect("WC_Validate_PowerResourceBan", {403,403});
    for (auto name : {"WC_Validate_BorderControl", "WC_Validate_MigrationTreaty",
                      "WC_Validate_ArmsControlTreaty", "WC_Validate_DiploVictory"})
        expect(name, {0,2});
    expect("WC_Validate_GreatWorkObjects", {801,802});
    check(!validate("unknown"), "unbound processor fails");
    rows[TargetKind::district] = {{601,"DISTRICT_CAMPUS"}, {602,"DISTRICT_CITY_CENTER"},
                                  {603,"DISTRICT_TEST"}, {604,"DISTRICT_GOVERNMENT"}};
    stock.district_tech_era[601] = 2;
    stock.district_civic_era[604] = 3;
    m.chronology = 1;
    expect("WC_Validate_UrbanDevelopment", {602});
    m.chronology = 2;
    expect("WC_Validate_UrbanDevelopment", {601,602});
    m.chronology = 3;
    expect("WC_Validate_UrbanDevelopment", {601,602,604});
    const std::vector<TargetDefinition> trio{{501,"A"}, {502,"B"}, {503,"C"}};
    for (auto kind : {TargetKind::great_person_class, TargetKind::project, TargetKind::governor,
                      TargetKind::government, TargetKind::policy, TargetKind::unit_operation})
        rows[kind] = trio;
    expect("WC_Validate_Patronage", {801,802});
    stock.available_class = [](Int i) { return i == 2; };
    expect("WC_Validate_Patronage", {503});
    stock.available_class = [](Int i) { return i == 0; };
    expect("WC_Validate_Patronage", {501});
    stock.space_projects = {501};
    stock.wmd_projects = {503};
    expect("WC_Validate_PublicWorks", {501,503});
    stock.trait_governors = {502};
    expect("WC_ValidateGovernanceDoctrine", {501,503});
    stock.wildcard_governments = {502};
    expect("WC_Validate_WorldIdeology", {502});
    stock.offensive_spy_probabilities = {{501,0},{503,2}};
    expect("WC_Validate_ESPIONAGE_PACT", {503});
    stock.unlocked = [](Int player, Hash hash) { return !player && hash < 503; };
    stock.obsolete = [](Int, Hash hash) { return hash == 501; };
    expect("WC_Validate_PolicyTreaty", {502});
    check(validate("WC_Validate_PolicyTreaty", 1)->empty(), "policy availability is per player");
    rows[TargetKind::promotion_class] = {{700,"PROMOTION_CLASS_MELEE"}, {701,"OTHER"}};
    rows[TargetKind::yield] = {{702,"YIELD_GOLD"}, {703,"YIELD_FOOD"}, {704,"YIELD_FAITH"}};
    rows[TargetKind::feature] = {{705,"FEATURE_MARSH"}, {706,"OTHER"}};
    rows[TargetKind::building] = {{707,"OTHER"}, {708,"BUILDING_POWER_PLANT"}};
    expect("WC_Validate_MILITARY_ADVISORY", {700});
    expect("WC_Validate_YieldBan", {702,704});
    expect("WC_Validate_DeforestationFeature", {705});
    expect("WC_Validate_PowerBuilding", {708});
}

void test_submission() {
    auto m = fixture();
    m.definitions = {{2,3102}};
    auto& r = m.resolutions.emplace_back(2);
    auto& p = m.players.at(1);
    p.favor = 70;
    std::vector<Int> events;
    p.favor_changed = [&](Int, Int amount, Int reason) {
        events.push_back(reason);
        events.push_back(amount);
    };
    check(!m.SubmitResolutionVotes(1, 2, 3) && p.favor == 70 && events.empty(), "wrong phase");
    m.segment = Congress::regular;
    check(!m.SubmitResolutionVotes(-1, 2, 3) && !m.SubmitResolutionVotes(1, 3, 3), "unknown votes");
    check(m.SubmitResolutionVotes(1, 3102, -2) && !r.votes[1] && p.favor == 60,
          "negative resolution charged and clamped");
    check(m.SubmitResolutionVotes(1, 2, 5) && r.votes[1] == 4 && !p.favor, "favor cap");
    check(m.SubmitResolutionVotes(1, 2, 0) && !r.votes[1] &&
          events == std::vector<Int>{1,-10,1,-60,1,0}, "overwrite without refund");

    auto& d = m.discussions.emplace_back();
    auto detached = d;
    check(!m.SubmitVotes(1, detached, 1) && !d.SetPlayerVotes(64, 4) &&
          !d.GetPlayerVotes(-1), "discussion identity and bounds");
    check(d.IsVotingAllowed(Congress::regular) && !d.IsVotingAllowed(Congress::resolution) &&
          !d.HasPlayerInteractedWith(0, Congress::regular) && d.HasPlayerInteractedWith(0, 0),
          "interaction outside segment");
    m.segment = Congress::special;
    p.favor = 12;
    check(m.SubmitVotes(1, d, -5) && p.favor == 2 && d.GetPlayerVotes(1) == -2 &&
          d.HasPlayerInteractedWith(1, m.segment) && events[6] == 2, "signed discussion");
    check(d.SetPlayerVotes(63, -3) && d.GetPlayerVotes(63) == -3, "signed vote storage");
    m.has_player_manager = false;
    check(!m.SubmitVotes(1, d, 0) && d.votes[1] == -2, "reject detached player manager");
}

void test_winner() {
    auto m = fixture();
    GameCore::Congress::Resolution r(8);
    auto& t = *r.target;
    t.FindResolutionOptions(m);
    const Hash only[]{2};
    t.SetPossibleResolutionTargetsByHashFor(m, PlayerTypes{1}, only);
    const auto submit = [&](Int player, Int choice) {
        t.SubmitTarget(m, static_cast<PlayerTypes>(player), static_cast<PlayerTypes>(choice));
    };
    check(r.CalculateWinningPlayer(m) == 0 && r.votes[1] == 1 && r.options[1] == 1 &&
          static_cast<Int>(chosen(t)[1]) == 2 && t.GetFinalTargetIndex() == 0, "zero votes take first available target");
    r.votes[0] = 2;
    r.votes[1] = 2;
    r.votes[2] = 2;
    submit(0, 1);
    submit(1, 2);
    submit(2, 0);
    m.players[0].favor = 20;
    m.players[1].favor = 1;
    m.players[2].favor = 30;
    check(r.CalculateWinningPlayer(m) == 0 && t.GetFinalTargetIndex() == 2, "favor fraction breaks tie");
    r.votes[0] = r.votes[1] = r.votes[2] = 1;
    check(r.CalculateWinningPlayer(m) == 0 && t.GetFinalTargetIndex() == 2, "least balance breaks free tie");
    r.votes[0] = 2;
    r.votes[1] = 1;
    r.votes[2] = 3;
    submit(0, 1);
    submit(1, 1);
    m.players[0].favor = m.players[1].favor = 0;
    m.players[2].favor = 30;
    check(r.CalculateWinningPlayer(m) == 0 && t.GetFinalTargetIndex() == 0,
          "running costs make both shares one half, larger spend wins");
    r.votes[0] = r.votes[1] = r.votes[2] = 1;
    submit(1, 2);
    m.players[0].favor = 20;
    m.players[1].favor = 1;
    r.options[0] = r.options[1] = r.options[2] = 2;
    check(r.CalculateWinningPlayer(m) == 0 && t.GetFinalTargetIndex() == 0, "second option uses first supporters");
    r.options[2] = 1;
    r.votes[2] = 2;
    check(r.CalculateWinningPlayer(m) == 2 && t.GetFinalTargetIndex() == 0, "higher target peak wins equal side totals");
    submit(0, 2);
    submit(1, 2);
    check(r.CalculateWinningPlayer(m) == 0 && t.GetFinalTargetIndex() == 2, "lower voter slot wins equal peak");

    r.votes[0] = 3;
    r.votes[1] = 3;
    r.votes[2] = 3;
    submit(1, 1);
    m.definitions = {{8,108}};
    m.definitions.front().effects = {{1,"first"}, {2,"second"}};
    m.players[0].ChangeResolutionEffectRefundPercent(8, 2, 25);
    GameCore::Player::Treasury gold(0);
    GameCore::Player::Stats stats{gold, m.players.at(0)};
    m.players.at(0).statistics = &stats;
    Int signals = 0;
    stats.diplomatic_changed = [&](Int id, Int delta, bool resolution) {
        check(id == 0 && delta == 1 && !resolution &&
              stats.GetDiplomaticVictoryPoints().Value().raw == 256 * (signals + 1),
              "voting point signal sees the new total");
        ++signals;
    };
    m.RefundVotes(r);
    check(m.players[0].favor == 27 && stats.GetDiplomaticVictoryPoints().Value().raw == 256 &&
          m.players[1].favor == 16 && m.players[2].favor == 60,
          "winning effect, wrong target and wrong option refunds");
    check(signals == 1 && stats.GetDiplomaticVictoryPoints().Steps().size() == 1 &&
          std::get<2>(stats.GetDiplomaticVictoryPoints().Steps().front()) ==
              GameCore::Utilities::MakeHash("LOC_DVP_TOOLTIP_AGREEING_RESOLUTIONS"), "voting point source");
    m.definitions = {{8,108}};
    m.definitions.front().effects = {{2, "first"}, {1, "skip"}, {2, "last"}};
    std::vector<std::string> applied;
    m.attach_modifier = [&](const auto& id, std::string_view key, const auto& value, bool flag) {
        check(key == "PlayerType" && value == "2" && flag, "modifier target");
        applied.push_back(id);
    };
    m.ApplyResolution(r);
    check(applied == std::vector<std::string>{"first","last"}, "selected effect order");
    m.RefundVotes(r);
    check(stats.GetDiplomaticVictoryPoints().Value().raw == 512 &&
          signals == 2, "repeated vote points use the live Stats receiver");
    m.players.at(0).statistics = nullptr;
    m.RefundVotes(r);
    check(stats.GetDiplomaticVictoryPoints().Value().raw == 512 &&
          signals == 2, "detached player has no independent point balance");
}

void test_sessions() {
    auto m = fixture();
    Congress world;
    world.turns_between_sessions = 30;
    world.elapsed = 19;
    check(m.GetTurnsUntilNextNormalSession(world) == 11, "before first session");
    m.last_regular = 110;
    check(m.GetTurnsUntilNextNormalSession(world) == 19, "since last session");
    m.last_regular = 121;
    check(!m.GetTurnsUntilNextNormalSession(world), "during session");
    m.last_special = 119;
    m.rules.minimum_special_interval = 2;
    world.initial_era = 2;
    world.era = 2;
    check(!m.CanCallSpecialSession(world), "strict special interval");
    m.last_special = 121;
    check(m.CanCallSpecialSession(world), "same-turn exception");
    world.era = 1;
    check(!m.CanCallSpecialSession(world), "era gate");
    world.era = 2;
    m.last_special = 118;

    m.discussion_definitions = {{3, 103, 9}};
    m.rules.emergency_cost = 10;
    m.players[0].favor = 4;
    check(!m.SubmitDiscussionDecision(0, 2, 999, world) && m.players[0].favor == 4,
          "reject unknown discussion");
    check(m.SubmitDiscussionDecision(0, 2, 103, world) && m.players[0].favor == 0,
          "charge at most available favor");
    check(m.FindDiscussion(0, 2) == &m.discussions.front() && !m.FindDiscussion(2, 0),
          "proposer and target order");
    check(!m.GetWorldCongressHasDiscussions(), "missing emergency");
    auto& e = m.emergencies[{2,9}];
    e = {2,9,100,-1,false,false,{0,2},12};
    e.hostile = true;
    check(m.DiscussionToEmergency(m.discussions.front()) == &e &&
          m.GetWorldCongressHasDiscussions(), "pending discussion");
    e.expired = true;
    check(!m.GetWorldCongressHasDiscussions(), "expired discussion");
    e.expired = false;
    m.SubmitDiscussionDecision(1, 2, 3, world);

    GameCore::Random rng;
    m.segment = Congress::special;
    std::vector<Signal> signals;
    m.signal = [&](Signal signal, Int) { signals.push_back(signal); };
    m.prepare_emergency = [&](Int target, Int type) {
        check(target == 2 && type == 9 && m.discussions.size() == 1 &&
              m.discussions[0].proposer == 0, "special dedup before preparation");
        m.players[0].favor = 12;
    };
    m.OnNewPhaseStarted(-1, rng);
    check(m.IsInSession() && m.last_special == 121 && rng.calls == 0 &&
          m.players[0].entering_favor == 12 &&
          signals == std::vector<Signal>{Signal::special_start,Signal::special_event,
                                         Signal::special_ready}, "special callback order");

    std::vector<Hash> reasons{123};
    std::vector<const GameCore::Congress::Discussion*> ballot;
    check(m.GetDiscussionsToVoteOn(ballot, reasons, 0) && ballot.size() == 1 &&
          reasons == std::vector<Hash>{123, 0x132c85afu}, "unmet restriction and reason append");
    m.players[0].met.insert(2);
    m.players[1].met.insert(2);
    m.GetDiscussionsToVoteOn(ballot, reasons, 0);
    m.GetDiscussionsToVoteOn(ballot, reasons, 1);
    m.GetDiscussionsToVoteOn(ballot, reasons, 2);
    e.hostile = false;
    m.GetDiscussionsToVoteOn(ballot, reasons, 2);
    check(reasons == std::vector<Hash>{123,0x132c85afu,0x16032d43u,0x3b9d34a2u,
                                       0xe828215bu,0x40aeebb6u}, "special restrictions");
    std::vector<GameCore::Congress::Discussion*> apply;
    m.GetDiscussionsToApplyThisTurn(apply);
    check(apply.size() == 1 && apply[0] == ballot[0], "pending emergency");
    auto& d = m.discussions[0];
    d.votes[0] = 3;
    d.votes[1] = -2;
    std::vector<Int> rejected;
    m.reject_emergency = [&](Int id, Int, Int) { rejected.push_back(id); };
    m.OnPhaseEnded();
    check(d.passed == 1 && d.applied_turn == 121 && e.start == 121 && e.end == 134 &&
          rejected.size() == 63 && rejected.front() == 1 && rejected.back() == 63 &&
          m.players[1].favor == 10, "pass, reject nonpositive voters and refund");
    m.GetDiscussionsToApplyThisTurn(apply);
    check(apply.empty(), "active emergency excluded");
    d.votes[0] = -2;
    d.votes[1] = 3;
    m.ApplyDiscussion(d);
    check(!d.passed && e.complete && e.end == 121, "majority without member support fails");
    m.RefundVotes(d);
    check(m.players[1].favor == 40 && m.players[0].favor == 12, "failed side refund");
}

void test_regular() {
    GameCore::Random rng;
    rng.seed = 11;
    std::vector<Int> pool{2,16,7,8};
    check(RemoveAtRandom(pool, rng) == 8 && pool == std::vector<Int>{2,16,7} &&
          rng.calls == 1 && rng.seed == 3548745448u, "random removal");
    rng.seed = 11;
    rng.calls = 0;

    auto m = fixture();
    m.alive_majors = {0,1};
    m.players[0].favor = 20;
    m.segment = Congress::regular;
    m.definitions = {{2,102}, {16,116}, {7,107}, {8,108}, {9,109,false,4}, {10,110,false,{},2}};
    m.chronology = 3;
    m.validate_resolutions = [](const std::vector<Hash>& candidates) {
        check(candidates == std::vector<Hash>{102,116,107,108}, "era-filtered script input");
        return candidates;
    };
    m.resolutions.emplace_back(8).votes[0] = 10;
    std::vector<std::pair<Signal,Int>> order;
    m.signal = [&](Signal signal, Int arg) {
        if (signal == Signal::regular_start)
            check(m.last_regular == 121 && m.resolutions.at(0).type == 8, "start before archive");
        if (signal == Signal::resolved) check(m.resolutions[1].winner == 0, "all winners before apply");
        order.emplace_back(signal,arg);
    };
    m.has_player_manager = false;
    m.OnNewPhaseStarted(-1, rng);
    check(rng.calls == 0 && order.empty(), "no manager");
    m.has_player_manager = true;
    m.OnNewPhaseStarted(-1, rng);
    check(m.history.at(8).votes[0] == 10 && m.players[0].entering_favor == 20 &&
          rng.calls == 3 && rng.seed == 745227174u, "archive, skip first repeat, snapshot");
    std::vector<Int> ballot{88};
    check(m.GetResolutionsToVoteOn(ballot, 0) && ballot == std::vector<Int>{2,16},
          "turn 121 recorded ballot fields with synthetic inputs");
    for (const auto& r : m.resolutions) {
        check(!r.votes[0] && !r.votes[1] && r.options[0] == -1 && r.options[1] == -1 &&
              r.winner == -1 && r.target, "pending ballot");
    }
    check(!m.GetResolutionsToDecideOn(ballot, 0) && ballot.empty(), "wrong decision segment");
    VotingStats first(m.players[0]), second(m.players[1]);
    m.OnPhaseEnded();
    check(order == std::vector<std::pair<Signal,Int>>{{Signal::regular_start,-1},
          {Signal::regular_ready,-1},{Signal::remove_effects,-1},{Signal::resolved,2},
          {Signal::apply_resolution,2},{Signal::resolved,16},{Signal::apply_resolution,16}},
          "phase end signal order");
    check(first.points() == 512 && second.points() == 512 &&
          rng.calls == 3, "zero fallback and award for each matching target");
    m.segment = Congress::resolution;
    check(m.GetResolutionsToDecideOn(ballot, 0) && ballot == std::vector<Int>{2,16} &&
          !m.GetActiveResolutions(ballot) && ballot.empty(), "decision segment");
    m.segment = 0;
    m.OnNewPhaseStarted(static_cast<Int>(Congress::regular), rng);
    m.OnPhaseEnded();
    check(order.size() == 10 && order[7].first == Signal::closed &&
          order[9] == std::pair{Signal::notify_results,1}, "closing notification order");
    check(m.GetActiveResolutions(ballot) && ballot == std::vector<Int>{2,16} &&
          !m.GetResolutionsToVoteOn(ballot, 0) && ballot.empty(), "normal phase");

    m.signal = {};
    m.segment = Congress::regular;
    m.definitions = {{9,109,true,4}};
    m.validate_resolutions = {};
    m.OnNewPhaseStarted(0, rng);
    check(rng.calls == 4 && m.resolutions.at(0).type == 9, "failed processor keeps all bits");
    m.validate_resolutions = [](const auto&) { return std::vector<Hash>{}; };
    m.OnNewPhaseStarted(0, rng);
    check(rng.calls == 4 && m.GetResolutionsToVoteOn(ballot, 0) && ballot.empty(),
          "successful empty script result");
    m.definitions = {{2,102}, {16,116}, {7,107}, {8,108}};
    m.validate_resolutions = {};
    m.resolutions.emplace_back(2);
    rng.seed = 11;
    m.OnNewPhaseStarted(0, rng);
    check(rng.calls == 7 && m.GetResolutionsToVoteOn(ballot, 0) &&
          ballot == std::vector<Int>{8,2}, "only first draw is compared with prior resolutions");
    m.definitions = {{2,102}};
    m.definitions.front().kind = static_cast<TargetKind>(111);
    m.OnNewPhaseStarted(0, rng);
    check(!m.resolutions.at(0).target && rng.calls == 8, "unknown target survives an unvalidated draw");
}

void test_injections() {
    auto m = fixture();
    GameCore::Random rng;
    m.discussion_definitions = {{3,103,9},{4,104,10}};
    m.emergencies[{-1,9}] = {-1,9,10,-1,false,false,{0,1,2},5};
    m.emergencies[{1,10}] = {1,10,10,-1,false,false,{0},5};
    m.FindDiscussionInjections(rng);
    check(rng.calls == 1 && m.discussions.at(0).type == 103 &&
          m.discussions[0].choices == std::vector<Int>{103}, "untargeted discussion hash");
    m.discussions.push_back({1,0,4});
    m.discussions.push_back({1,2,4,{},12,0});
    m.segment = Congress::regular;
    m.OnNewPhaseStarted(0, rng);
    check(m.discussions.size() == 2 && m.discussions[0].target == 1 &&
          m.discussions[1].target == -1 && rng.calls == 2, "regular carry over and injection");
    std::vector<const GameCore::Congress::Discussion*> ballot;
    std::vector<Hash> reasons;
    check(m.GetDiscussionsToVoteOn(ballot, reasons, 0) && ballot.size() == 1 &&
          ballot[0] == &m.discussions[1] && reasons[0] == 0x16032d43u, "regular discussion ballot");
    m.discussions[1].votes[1] = 2;
    m.OnPhaseEnded();
    check(m.discussions[1].votes[0] == -1 && m.discussions[1].votes[2] == -1 &&
          !m.discussions[1].passed && m.discussions[0].passed == -1, "member default and tied rejection");
}

void test_resolution_target_strings_and_special_members() {
    struct MockTarget final : GameCore::Congress::ResolutionTarget {
        mutable const Options<String::Basic>* received = nullptr;
        std::vector<std::string> targets;
        std::vector<std::string> ui_targets;
        const char* GetResolutionTypeString() const override { return "MOCK"; }
        std::string GetTargetTypeString(const GameCore::Congress::Manager&) const override { return "MOCK"; }
        String::Basic GetTargetStringForUI(const GameCore::Congress::Manager&) const override { return String::Basic("MOCK"); }
        void FindResolutionOptions(const GameCore::Congress::Manager&) override {}
        void GetPossibleResolutionTargetStrings(const GameCore::Congress::Manager&, GameCore::PlayerTypes player, Options<String::Basic>& out) const override {
            received = &out;
            out.clear();
            for (const auto& name : targets) out.emplace_back(name.c_str());
            out.emplace_back(("P" + std::to_string(static_cast<int>(player))).c_str());
        }
        void GetPossibleResolutionTargetStringsForUI(const GameCore::Congress::Manager&, GameCore::PlayerTypes player, Options<String::Basic>& out) const override {
            received = &out;
            out.clear();
            for (const auto& name : ui_targets) out.emplace_back(name.c_str());
            out.emplace_back(("UI" + std::to_string(static_cast<int>(player))).c_str());
        }
        void SetFinalTarget(std::uint32_t) override {}
        void SetPlayerChoiceToDefault(GameCore::PlayerTypes) override {}
        void GetPossibleResolutionTargetHashesFor(const GameCore::Congress::Manager&, GameCore::PlayerTypes, std::vector<std::uint32_t>&) override {}
        void SetPossibleResolutionTargetsByHashFor(const GameCore::Congress::Manager&, GameCore::PlayerTypes, std::span<const std::uint32_t>) override {}
        void GetChosenTargetNames(const GameCore::Congress::Manager&, Names&) const override {}
        int GetChosenTargetIndices(Indices&, const GameCore::Congress::Manager*) const override { return 0; }
        std::uint32_t GetFinalTargetIndex() const override { return 0; }
        Serialization::OStream& Write(Serialization::OStream& s) const override { return s; }
        Serialization::IStream& Read(Serialization::IStream& s) override { return s; }
    };

    auto m = fixture();
    m.definitions = {{3, 0x80000303}};
    auto& r = m.resolutions.emplace_back(3);
    auto mock = std::make_shared<MockTarget>();
    mock->targets = {"ALPHA", "BETA"};
    mock->ui_targets = {"Alpha Name", "Beta Name"};


    ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>> out;
    out.emplace_back("STALE");
    r.target.reset();
    r.GetResolutionTargets<String::Basic>(m, GameCore::PlayerTypes{0}, out);
    r.GetResolutionTargetsForUI(m, GameCore::PlayerTypes{0}, out);
    check(out.size() == 1 && std::string(out[0].c_str()) == "STALE", "null resolution target preserves output");
    r.target = mock;
    r.GetResolutionTargets<String::Basic>(m, GameCore::PlayerTypes{-1}, out);
    r.GetResolutionTargets<String::Basic>(m, GameCore::PlayerTypes{64}, out);
    check(out.size() == 1 && std::string(out[0].c_str()) == "STALE", "invalid player preserves resolution target output");

    r.GetResolutionTargets<String::Basic>(m, GameCore::PlayerTypes{2}, out);
    check(out.size() == 3 && std::string(out[0].c_str()) == "ALPHA" &&
          std::string(out[1].c_str()) == "BETA" && std::string(out[2].c_str()) == "P2",
          "Resolution::GetResolutionTargets<String::Basic>");

    decltype(out) ui_out;
    ui_out.emplace_back("KEEP");
    r.GetResolutionTargetsForUI(m, GameCore::PlayerTypes{64}, ui_out);
    check(ui_out.size() == 1 && std::string(ui_out[0].c_str()) == "KEEP", "invalid player preserves UI target strings");
    r.GetResolutionTargetsForUI(m, GameCore::PlayerTypes{1}, ui_out);
    check(ui_out.size() == 3 && std::string(ui_out[0].c_str()) == "Alpha Name" &&
          std::string(ui_out[2].c_str()) == "UI1", "Resolution::GetResolutionTargetsForUI");

    out.clear();
    m.GetPossibleResolutionTargets<String::Basic>(GameCore::PlayerTypes{5}, static_cast<GameCore::ResolutionTypes>(0x80000303u), out);
    check(mock->received == &out && out.size() == 3 && std::string(out[2].c_str()) == "P5", "Manager::GetPossibleResolutionTargets<String::Basic>");
    mock->received = nullptr;
    m.GetPossibleResolutionTargetsForUI<String::Basic>(GameCore::PlayerTypes{5}, GameCore::ResolutionTypes{3}, out);
    check(mock->received == &out && out.size() == 3 && std::string(out[0].c_str()) == "Alpha Name" && std::string(out[2].c_str()) == "UI5",
          "Manager::GetPossibleResolutionTargetsForUI<String::Basic>");
    m.GetPossibleResolutionTargets<String::Basic>(GameCore::PlayerTypes{5}, GameCore::ResolutionTypes{99}, out);
    check(out.size() == 3, "missing resolution preserves output");

    // Verify defaulted/RAII special members for Policy, Discussion, Definition::Resolution, Emergency::Instance.
    GameCore::Congress::Policy p1;
    p1.target = 11;
    p1.applied_turn = 22;
    p1.passed = 1;
    p1.votes[4] = 9;
    GameCore::Congress::Policy p2(p1);
    GameCore::Congress::Policy p3(std::move(p2));
    check(p3.target == 11 && p3.applied_turn == 22 && p3.passed == 1 && p3.votes[4] == 9,
          "Policy copy and move construction");

    {
        GameCore::Congress::Discussion d(3, 4, 5, {7, 8});
        check(d.choices.size() == 2, "Discussion construction before RAII destruction");
    }

    {
        auto owned = std::make_unique<GameCore::Definition::Resolution>();
        auto& def = *owned;
        check(def.effects.empty() && !def.validator && def.type.empty(), "empty resolution definition");
        def.SetName("Test Resolution");
        def.SetResolutionType("RES_MOCK");
        check(def.GetResolutionTypeHash() != 0 && !def.IsInjectionOnly(), "Definition::Resolution RAII");
    }

    GameCore::Emergency::Instance e1(2, 5, 10, 20, true, false, {1, 2}, 10);
    e1.scores[1] = 42;
    e1.strings = {"goal"};
    GameCore::Emergency::Instance e2;
    e2.members = {99};
    e2 = e1;
    e1.members.clear();
    e1.strings.clear();
    check(e2.target == 2 && e2.type == 5 && e2.start == 10 && e2.end == 20 && e2.complete &&
          e2.members == std::vector<Int>{1, 2} && e2.scores[1] == 42 && e2.strings == std::vector<std::string>{"goal"},
          "Emergency::Instance copy assignment");
}
} // namespace

int main() {
    try {
        test_registered_congress();
        test_definition_access();
        test_ballot_construction();
        test_emergency_construction();
        test_manager_lifecycle();
        test_policy();
        test_activation();
        test_emergency_index();
        test_player();
        test_player_archive();
        test_lifecycle();
        test_rates();
        test_costs();
        test_resolution();
        test_target_lifetimes();
        test_targets();
        test_target_strings();
        test_resolution_lookup();
        test_decisions();
        test_stock_targets();
        test_stock_validation();
        test_target_session();
        test_session_queries();
        test_submission();
        test_winner();
        test_sessions();
        test_regular();
        test_injections();
        test_resolution_target_strings_and_special_members();
        test_ai_congress_choices();
    } catch (const std::exception& e) {
        std::cerr << "congress: " << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2c4e4d0 Discussion::LogVotes
// XP2 test 0x2c4fec0 Discussion::LogOptionsChosen

// XP2 test 0x2c56780 Resolution::LogVotes
// XP2 test 0x2c56820 Resolution::LogBids
// XP2 test 0x2c568c0 Resolution::LogOptionsChosen

// XP2 test 0x272ecf0 Instance::GetStatus

// XP2 test 0x2a66f70 Congress::toString
// XP2 test 0x280cdc0 Resolution::GetTargetStringForUI
// XP2 test 0x2c58460 Resolution::GetChosenTargetsForUI
