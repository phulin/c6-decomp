#include "GameCore/Player/Religion/ArchiveValues.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "Simulation/Religion/City.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "Simulation/Movement/Unit.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Reporting/Notification/DecisionExpiry.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <iostream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using namespace Simulation::Decisions;
using enum DecisionType;
using Hash = std::uint32_t;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Events final : NotificationEffects {
    std::vector<Hash> dismissed, sessions;
    void Added(int, const GameCore::Reporting::Notification::Instance&) override {}
    void Activated(int, const GameCore::Reporting::Notification::Instance&, bool) override { throw std::logic_error("unexpected activation"); }
    void Dismissed(int, const GameCore::Reporting::Notification::Instance& n) override {
        check(n.dismissed, "dismissal order");
        dismissed.push_back(n.type);
    }
    void LocalBlockingChanged(int, int) override {}
    void RequestSession(int from, Hash statement) override {
        check(from == 7 && dismissed.empty(), "defeat session before dismissal");
        sessions.push_back(statement);
    }
};

struct Fixture {
    DecisionSources sources;
    PlayerDecisions p{.player = 0, .turn = 12, .human = true, .strategic_commands = true,
                      .tactical_commands = true, .sources = &sources};
    GameCore::XP2::Reporting::Notification::Manager manager;
    Fixture() { manager.Initialize(nullptr); }
    NotificationUpdate update{.configured_human = true};
    Events events;

    GameCore::Reporting::Notification::Instance make(DecisionType type, Hash severity = 1, NotificationParameters parameters = {}) {
        auto record = manager.Create({type, severity, false}, p, update, {false, parameters});
        check(record && !record->base_only, "registered notice");
        return std::move(*record);
    }
    GameCore::Player::ComponentID send(GameCore::Reporting::Notification::Instance n) {
        return manager.Send(std::move(n), true, p, update, events);
    }
};

void initialization_and_phases() {
    Fixture f;
    struct Row { DecisionType kind; Hash type, blocker; char phase; };
    constexpr Row cases[]{
        {AcknowledgeEmergency, 0x7dc3b971, 0x7014723a, 's'},
        {ChooseArtifactPlayer, 0x6819cf98, 0xf1ff2b17, 't'},
        {ChooseBelief, 0x276cf66c, 0x09bf97d5, 's'},
        {ChooseDragnetPriority, 0x652183a2, 0x7a1a0383, 's'},
        {ChooseEscapeRoute, 0x23d49db5, 0x52971241, 's'},
        {ChoosePantheon, 0x9456ed4a, 0x9be487a6, 's'},
        {ChooseReligion, 0xa6fdd52e, 0xa94fbfc2, 's'},
        {ClaimGreatPerson, 0xeb9cfe56, 0xc44c30ae, 's'},
        {CommemorationAvailable, 0x403ba153, 0x31782ea7, 't'},
        {CongressInSession, 0x3b627e38, 0xb8251565, 'a'},
        {CongressResults, 0x05c859e1, 0xf7c224a5, 'a'},
        {ConsiderCongress, 0x35600c64, 0x672ed501, 's'},
        {ConsiderDisloyalCity, 0x291bf084, 0xdb118dc0, 't'},
        {ForeignCityBecameFreeCity, 0x01084acd, 0x00000000, 'a'},
        {GiveInfluenceToken, 0x579b28d1, 0xf7228303, 's'},
        {GovernorAppointment, 0x77af5297, 0x37acd856, 's'},
        {GovernorIdleNotification, 0x22508f03, 0x2e8dba23, 's'},
        {GovernorOpportunity, 0x66b458a0, 0x4a1de3c5, 's'},
        {GovernorPromotionNotification, 0xe713cfb6, 0x764af0dc, 's'},
        {PlayerDefeated, 0x85ace716, 0x00000000, 's'},
        {DecisionType::PromoteUnit, 0x2ba6e111, 0x00000000, 't'},
    };
    for (const auto& [kind, type, blocker, phase] : cases) {
        const auto n = f.make(kind, 3, {.expire_delta = 5});
        const bool dismissible = !blocker || kind == ConsiderCongress || kind == GovernorIdleNotification;
        check(n.type == type && Hash(n.blocking) == blocker && n.can_user_dismiss == dismissible &&
              n.check_expiry_on_add == (blocker != 0), "subclass fields");
        check(n.expire_delta == (kind == CongressResults || kind == ForeignCityBecameFreeCity ? 5 : 0),
              "base deadline override");
        for (int flags = 0; flags != 4; ++flags) {
            f.p.strategic_commands = flags & 1;
            f.p.tactical_commands = flags & 2;
            check(n.IsValidForPhase(f.p) == (phase == 'a' || (phase == 's' ? flags & 1 : flags & 2)),
                  "phase predicate");
        }
    }
}

struct Faith final : Simulation::Religion::Effects {
    void GiveFreeTokenToPlayer(int, int) override {}
    void CityChangedReligion(GameCore::City::Religion&, int, int) override {}
    void ReportReligion(const GameCore::City::Religion&, int) override {}
    void PlayerSignal(int, int, int) override {}
    void SetHasCityConvertedBy(int, int, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(int, int) const override { return false; }
    int TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, int, bool) const override {
        return 0;
    }
};

void religion_choices() {
    Fixture f;
    Simulation::Map::LiveCityMap map{8, 6, true, false};
    Faith effects;
    GameCore::Game::Religion game{map, effects};
    GameCore::Player::Religion owner{0};
    World::Religion world;
    f.sources.religions = &game;
    f.sources.religion = &owner;
    f.sources.faith = &world;
    world.pantheon_player = 0;
    world.players[0].faith_q8 = 25 * 256 - 1;
    check(ChoosePantheonExpired(f.p) && !f.send(f.make(ChoosePantheon)).IsValid(), "faith below cost");
    ++world.players[0].faith_q8;
    check(!ChoosePantheonExpired(f.p) && f.send(f.make(ChoosePantheon)).IsValid(), "faith at cost");
    owner.SetPantheon(6, world);
    check(ChoosePantheonExpired(f.p) && ChooseReligionExpired(f.p), "pantheon chosen, no earned beliefs");
    owner.Values().beliefs_earned = 2;
    check(!ChooseReligionExpired(f.p) && ChooseBeliefExpired(f.p) &&
          f.send(f.make(ChooseReligion)).IsValid(), "unfounded with earned beliefs");
    game.religions.Edit().push_back({1, 0, {1, 2}});
    check(ChooseReligionExpired(f.p) && !ChooseBeliefExpired(f.p) &&
          f.send(f.make(ChooseBelief)).IsValid(), "founded with outstanding beliefs");
    f.manager.Update(f.p, f.update, f.events);
    check(f.manager.players[0].records.size() == 1 &&
          Hash(f.manager.GetEndTurnBlocking(f.p)) == 0x09bf97d5, "belief blocker after refresh");
    f.p.human = false;
    check(ChooseBeliefExpired(f.p), "human belief choice");
    f.p.human = true;
    game.religions.Edit()[0].beliefs = {GameCore::BeliefTypes{4}, GameCore::BeliefTypes{7}};
    check(ChooseBeliefExpired(f.p), "all earned beliefs selected");
    f.manager.Update(f.p, f.update, f.events);
    check(f.manager.players[0].records.empty() && f.events.dismissed == std::vector<Hash>{
        0x9456ed4a, 0xa6fdd52e, 0x276cf66c}, "resolved religion choices removed in order");
    game.religions.Edit().clear();
    world.players[0].pantheon = -1;
    f.p.human = false;
    check(ChooseReligionExpired(f.p) && ChoosePantheonExpired(f.p), "human founding and pantheon choices");
}

void spies() {
    Fixture f;
    GameCore::Player::Espionage state{0};
    Simulation::Movement::Unit movement;
    Combat::MeleeUnit health;
    SkipTurn::Operations operations;
    TurnUnit unit{movement, health, operations};
    unit.location = {2, 2};
    health.owner = 0;
    SpyDecisionUnit units[]{{unit, true, true, 0}};
    f.sources.espionage = &state;
    f.sources.own_units = f.sources.major_units = units;
    check(!ChooseEscapeRouteExpired(f.p) && f.send(f.make(ChooseEscapeRoute)).IsValid(), "escape route");
    health.delayed_death = true;
    check(ChooseEscapeRouteExpired(f.p), "lost spy");
    health.delayed_death = false;
    health.owner = 3;
    check(state.IsTrackingSpy(units) && ChooseDragnetPriorityExpired(f.p) &&
          !f.send(f.make(ChooseDragnetPriority)).IsValid(), "tracking result discarded");
    units[0].escaping = false;
    check(ChooseDragnetPriorityExpired(f.p) && ChooseEscapeRouteExpired(f.p), "inactive spies");
    f.sources.espionage = nullptr;
    bool queried = false;
    try {
        ChooseDragnetPriorityExpired(f.p);
    } catch (const std::invalid_argument&) {
        queried = true;
    }
    check(queried, "human dragnet check reaches the spy query");
    f.p.human = false;
    f.p.sources = nullptr;
    check(ChooseDragnetPriorityExpired(f.p) && ChooseEscapeRouteExpired(f.p), "non-human skips spy reads");
}

void city_and_artifact() {
    Fixture f;
    f.p.human = false;
    GameCore::Unit::Archaeology units[]{{1, 2, -1, 2, 4, true}, {2, 2, 1, 3, 5, false}};
    f.sources.archaeology = units;
    check(ChooseArtifactPlayerExpired(f.p), "artifact home and choosing must match");
    units[1].SetChoosingArtifact(true);
    check(!ChooseArtifactPlayerExpired(f.p) && f.send(f.make(ChooseArtifactPlayer)).IsValid(), "artifact pending");
    ActivationCity city{0, -1, 4, -1}, other{0, -1, -1, 2};
    const CityDecision cities[]{{.id = 4, .delayed_death = false, .queue_empty = false, .activation = &city},
                                {.id = 5, .delayed_death = true, .queue_empty = false, .activation = &other}};
    f.p.cities = cities;
    check(!ConsiderDisloyalCityExpired(f.p) && f.send(f.make(ConsiderDisloyalCity, 4)).IsValid(),
          "rebellion marker despite delayed death");
    check(Hash(f.manager.GetEndTurnBlocking(f.p)) == 0xdb118dc0, "higher severity city");
    f.p.tactical_commands = false;
    check(!f.manager.GetEndTurnBlocking(f.p), "no tactical actions");
    other.SetJustRebelledFrom(-1);
    f.p.tactical_commands = true;
    check(ConsiderDisloyalCityExpired(f.p) && Hash(f.manager.GetEndTurnBlocking(f.p)) == 0xf1ff2b17,
          "conquest alone does not keep rebellion pending");
    units[1].SetChoosingArtifact(false);
    check(!f.manager.GetEndTurnBlocking(f.p), "artifact choice resolved");

    auto n = f.make(ForeignCityBecameFreeCity, 1, {.location = PlotCoord{2, 3}, .expire_delta = 1});
    n.added_turn = f.p.turn;
    check(!n.IsTargetValid() && ForeignCityBecameFreeCityExpired(n, f.p), "invalid foreign city");
    n.target = {PlayerTypes(4), 5, ComponentID::UNIT};
    check(n.IsTargetValid() && n.IsExpired(f.p), "non-city component");
    n.target.SetType(GameCore::Player::ComponentID::CITY);
    std::optional<TargetCity> current;
    int lookups = 0;
    f.sources.city = [&](GameCore::Player::ComponentID key) {
        check(key == ComponentID{PlayerTypes(4), 5, ComponentID::CITY}, "full city identity");
        ++lookups;
        return current;
    };
    check(n.IsExpired(f.p), "foreign city removed");
    current = TargetCity{true, n.location};
    check(n.IsExpired(f.p), "foreign city delayed death");
    current->delayed_death = false;
    check(!ForeignCityBecameFreeCityExpired(n, f.p), "foreign city present");
    current->location = {2, 4};
    check(n.IsExpired(f.p), "foreign city moved");
    ++f.p.turn;
    check(n.BaseExpired(f.p) && n.IsExpired(f.p) && lookups == 4, "deadline before lookup");
}

void governors_and_claims() {
    Fixture f;
    GameCore::Player::CulturalIdentity owner{0};
    Identity::Context context;
    Governors::Rules rules;
    City city{1, 0};
    GameCore::City::CulturalIdentity home{city, 0, {1, 2}};
    Governors::Site sites[]{{2, home}};
    GameCore::Player::Governors titles{owner, context, rules, sites};
    f.sources.governors = &titles;
    auto& governor = titles.instances[0];
    governor.promotions = {1};
    titles.points = 1;
    check(titles.GetGovernorPoints() == 1 && !titles.HasTitleBeenConsidered() &&
          GovernorOpportunityExpired(f.p) && GovernorPromotionExpired(f.p) && !GovernorIdleExpired(f.p),
          "idle governor with no unspent title");
    governor.assigned = sites[0].key();
    ++titles.points;
    check(!GovernorOpportunityExpired(f.p) && !GovernorPromotionExpired(f.p) && GovernorIdleExpired(f.p),
          "unspent title with no idle governor");
    governor.assigned = Governors::unassigned;
    for (auto kind : {GovernorAppointment, GovernorOpportunity, GovernorPromotionNotification,
                      GovernorIdleNotification}) {
        check(f.send(f.make(kind)).IsValid(), "governor notification accepted");
    }
    titles.SetTitleConsidered(true);
    check(titles.HasTitleBeenConsidered() && GovernorIdleExpired(f.p) &&
          GovernorOpportunityExpired(f.p) && GovernorPromotionExpired(f.p), "title considered");
    f.manager.Update(f.p, f.update, f.events);
    check(f.manager.players[0].records.empty(), "all governor records expired");

    GameCore::Game::GreatPeople people;
    f.sources.people = &people;
    people.present = {{.player = 1}};
    check(ClaimGreatPersonExpired(f.p), "other player's claim");
    people.present.push_back({.player = 0});
    check(!ClaimGreatPersonExpired(f.p) && f.send(f.make(ClaimGreatPerson)).IsValid(), "active claim");
    titles.SetTitleConsidered(false);
    f.p.human = false;
    check(ClaimGreatPersonExpired(f.p) && GovernorIdleExpired(f.p) && GovernorOpportunityExpired(f.p) &&
          GovernorPromotionExpired(f.p), "human-only choices");
}

void influence_choice() {
    Fixture f;
    GameCore::Player::Influence account;
    Influence::Player sender{0, true, Influence::CivilizationLevel{true, false}};
    Influence::Recipient recipients[]{{{2, true, Influence::CivilizationLevel{false, true}}}};
    f.sources.influence = &account;
    f.sources.sender = &sender;
    f.sources.recipients = recipients;
    check(GiveInfluenceTokenExpired(f.p), "zero tokens");
    account.SetTokensToGive(1);
    check(GiveInfluenceTokenExpired(f.p), "unmet target");
    recipients[0].met_by_sender = true;
    check(!GiveInfluenceTokenExpired(f.p) && f.send(f.make(GiveInfluenceToken)).IsValid(), "envoy available");
    f.p.human = false;
    check(GiveInfluenceTokenExpired(f.p), "non-human sender");
    f.p.human = true;
    account.SetGivingTokensConsidered(true);
    check(GiveInfluenceTokenExpired(f.p) && !f.manager.GetEndTurnBlocking(f.p), "considered with token left");
}

void emergencies_and_congress() {
    Fixture f;
    GameCore::Congress::Manager congress;
    GameCore::Diplomacy::Manager diplomacy;
    GameCore::Emergency::Manager emergencies{congress, diplomacy};
    World::Congress world;
    f.sources.congress = &congress;
    f.sources.sessions = &world;
    f.p.human = false;
    congress.current_turn = f.p.turn;
    auto& owner = congress.players[0];
    auto& entries = congress.emergencies.entries;
    auto& done = entries.emplace_back();
    done.target = 0;
    done.complete = true;
    auto& first = entries.emplace_back();
    first.target = 3;
    first.type = 2;
    first.expired = true;
    first.members = {0};
    first.examined = {false, false};
    auto& second = entries.emplace_back();
    second.target = 0;
    second.type = 5;
    second.examined = {false};
    int target = 1, type = 4;
    check(emergencies.GetNextEmergencyThatNeedsPlayerAttention(0, target, type) && target == 3 &&
          type == 2 && !AcknowledgeEmergencyExpired(f.p), "first unexamined incomplete entry even if expired");
    emergencies.PlayerGlancedAtEmergency(0, &first);
    check(emergencies.GetNextEmergencyThatNeedsPlayerAttention(0, target, type) && target == 0 &&
          type == 5 && f.send(f.make(AcknowledgeEmergency)).IsValid(), "target examination");
    emergencies.PlayerGlancedAtEmergency(0, &second);
    check(!emergencies.GetNextEmergencyThatNeedsPlayerAttention(0, target, type) && target == 0 &&
          type == 5 && AcknowledgeEmergencyExpired(f.p), "exhaustion preserves outputs");
    check(CongressInSessionExpired(f.p), "no session");
    congress.segment = World::Congress::regular;
    check(!CongressInSessionExpired(f.p) && f.send(f.make(CongressInSession)).IsValid(), "active session");
    owner.completed_turn = f.p.turn;
    check(CongressInSessionExpired(f.p), "completed this turn");
    auto results = f.make(CongressResults, 1, {.expire_delta = 1});
    results.added_turn = 0;
    check(!CongressResultsExpired() && results.BaseExpired(f.p) && !results.IsExpired(f.p),
          "results ignore the base deadline");

    congress.alive_majors = {1, 3, 0};
    congress.players[1].id = 1;
    owner.met = {1};
    congress.players[3].met = {0};
    congress.discussion_definitions = {{0, 21, -1}, {1, 0x80000022, 2}, {2, 23, 5}, {3, 24, 7}};
    emergencies.definitions[2].hostile = true;
    emergencies.definitions[5].hostile = false;
    emergencies.definitions[7].hostile = std::nullopt;
    first.expired = false;
    auto& unavailable = entries.emplace_back();
    unavailable.target = 0;
    unavailable.type = 7;
    std::vector<Hash> types{91}, reasons{92};
    std::vector<int> targets{93};
    auto collect = [&] { return congress.GetDiscussionsToDecideOn(types, targets, reasons, 0, world); };
    check(!collect() && types.size() == 1 && reasons.size() == 1 && targets.size() == 1,
          "regular session preserves supplied vectors");
    congress.segment = World::Congress::special;
    check(!collect(), "special session also suppresses proposals");
    congress.segment = World::Congress::resolution;
    std::vector<Hash> options{11};
    congress.FindDiscussionOptions(3, 3, options);
    check(options.size() == 1, "hostile proposal cannot target self");
    congress.FindDiscussionOptions(0, 3, options);
    check(options == std::vector<Hash>{11, 0x80000022}, "hostile proposal by a member");
    congress.discussions.push_back({3, 0, 1});
    check(collect() && types == std::vector<Hash>{91, 0x80000022, 23} &&
          targets == std::vector<int>{93, 3, 0} &&
          reasons == std::vector<Hash>{92, 0xbfae978c, UINT32_MAX}, "ordered proposals and restrictions");
    check(!ConsiderCongressExpired(f.p) && f.send(f.make(ConsiderCongress)).IsValid(), "new opportunity");
    congress.last_special = f.p.turn - 1;
    congress.rules.minimum_special_interval = 2;
    check(!collect() && reasons[3] == 0x4adc9496 && reasons[4] == 0x4adc9496 &&
          ConsiderCongressExpired(f.p), "session interval takes priority over existing discussion");

    second.start = 10;
    second.data_type = 0;
    second.data = {4};
    emergencies.definitions[5].trigger = 0x193aa34e;
    emergencies.city_at = [](Hash) { return nullptr; };
    owner.last_considered = f.p.turn;
    check(ConsiderCongressExpired(f.p) && !second.complete, "considered turn avoids option scan");
    --owner.last_considered;
    check(ConsiderCongressExpired(f.p) && second.complete && second.end == 10,
          "option scan closes invalid emergency even while proposals are restricted");
}

void defeat_and_promotions() {
    Fixture f;
    auto defeat = f.make(PlayerDefeated, 1, {.defeated_player = 7, .request_defeat_session = true});
    auto other = defeat;
    check(!PlayerDefeatedExpired(defeat) && defeat.IsDuplicate(other), "pending defeat");
    other.defeated_player = 3;
    check(!defeat.IsDuplicate(other), "distinct defeated player");
    defeat.Activate(0, true, f.events);
    defeat.ActivateDefeat(0, f.events);
    check(PlayerDefeatedExpired(defeat) && defeat.IsExpired(f.p) && !defeat.HasBeenActivated() &&
          f.events.sessions == std::vector<Hash>{0x07ad627c} &&
          f.events.dismissed == std::vector<Hash>{0x85ace716}, "one session then dismissal");
    defeat.Release();
    defeat = f.make(PlayerDefeated, 1, {.request_defeat_session = true});
    check(!defeat.IsExpired(f.p) && !defeat.dismissed, "pooled defeat reset");
    defeat.ActivateDefeat(0, f.events);
    check(f.events.sessions.size() == 1 && defeat.dismissed, "no session for sentinel player");

    auto promote = f.make(DecisionType::PromoteUnit);
    auto& group = *promote.promotion;
    check(PromoteUnitExpired(group) && promote.IsNeeded(f.p) && group.units.capacity() >= 8, "empty group");
    const ComponentID a{PlayerTypes(0), 5, ComponentID::UNIT}, b{PlayerTypes(0), 6, ComponentID::UNIT};
    group.AddPromotableUnit(a);
    group.AddPromotableUnit(b);
    other = promote;
    check(!PromoteUnitExpired(group) && promote.IsTargetValid() && promote.IsDuplicate(other), "nonempty group");
    ++other.count;
    check(!promote.IsDuplicate(other), "different counts");
    --other.count;
    UnitLifetime::RemovePromotableUnit(group, a);
    check(!promote.IsDuplicate(other) && group.GetTarget() == b, "retargeted after first promotion");
    const auto key = f.send(std::move(promote));
    auto* attached = f.manager.players[0].Find(key.GetID());
    check(attached && !attached->IsExpired(f.p), "promotion state attached");
    UnitLifetime::RemovePromotableUnit(*attached->promotion, b);
    check(attached->IsExpired(f.p), "last promotion consumed");
    f.manager.Update(f.p, f.update, f.events);
    check(!f.manager.Find(key), "empty promotion removed");
}
} // namespace

int main() {
    try {
        initialization_and_phases();
        religion_choices();
        spies();
        city_and_artifact();
        governors_and_claims();
        influence_choice();
        emergencies_and_congress();
        defeat_and_promotions();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
