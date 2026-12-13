#include "c6/quests.hpp"

#include "c6/builder.hpp"
#include "c6/civics.hpp"
#include "c6/eras.hpp"
#include "c6/game_instance.hpp"
#include "c6/pillage.hpp"
#include "c6/player_events.hpp"
#include "c6/research.hpp"
#include "c6/starting_grants.hpp"
#include "c6/world_turn.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace c6::quests {
namespace {

constexpr std::array names{
    "QUEST_CONVERT_CAPITAL_TO_RELIGION", "QUEST_SEND_TRADE_ROUTE",
    "QUEST_CLEAR_BARBARIAN_CAMP", "QUEST_TRAIN_UNIT_TYPE", "QUEST_ZONE_DISTRICT_TYPE",
    "QUEST_TRIGGER_TECH_BOOST", "QUEST_TRIGGER_CIVIC_BOOST", "QUEST_RECRUIT_GREAT_PERSON_CLASS"
};

Hash quest_hash(Kind kind) {
    return initialization::MakeHash(names.at(static_cast<std::size_t>(kind)));
}

bool valid(const auto& values, Id id) {
    return id >= 0 && static_cast<std::size_t>(id) < values.size();
}

bool any_valid(std::size_t count, auto predicate) {
    for (std::size_t i = 0; i < count; ++i)
        if (predicate(static_cast<Id>(i))) return true;
    return false;
}

std::vector<Id> collect(std::size_t count, auto predicate) {
    std::vector<Id> result;
    for (std::size_t i = 0; i < count; ++i)
        if (predicate(static_cast<Id>(i))) result.push_back(static_cast<Id>(i));
    return result;
}

Id select_target(std::vector<Id> choices, Random& gameplay) {
    return choices.empty() ? none : RemoveAtRandom(choices, gameplay);
}

bool matches(const Quest& q, Id type, Id actor, Id target) {
    return q.type == type && q.actor == actor && q.primary == target;
}

} // namespace

// Linux XP2 RVA 0x2b5ccc0
PlayerQuests::PlayerQuests() = default;

// Linux XP2 RVA 0x2b5cc30
void PlayerQuests::Initialize(const influence::Player& owner, bool participant) {
    parent = &owner;
    archive_id = participant ? 0x1e0000u | static_cast<std::uint16_t>(GetPlayer().id) : 0xffffffffu;
}

// Linux XP2 RVA 0x2b5cd20
void PlayerQuests::Reset() {}

// Linux XP2 RVA 0x2b5cd30
void PlayerQuests::Uninitialize() {
    archive_id = 0xffffffffu;
}

// Linux XP2 RVA 0x2b5cdb0
const influence::Player& PlayerQuests::GetPlayer() const {
    if (!parent) throw std::logic_error("unbound player quests");
    return *parent;
}

// Linux XP2 RVA 0x2b5cd40
void PlayerQuests::DoTurn() {}

// Linux XP2 RVA 0x2b5cd50
bool PlayerQuests::CanProposeQuests() const {
    return influence::CanReceiveInfluence(GetPlayer());
}

// Linux XP2 RVA 0x2b5cd70
bool PlayerQuests::CanCompleteQuests() const {
    return influence::CanGiveInfluence(GetPlayer());
}

// Linux XP2 RVA 0x2c9aa60
Quest NewQuest() {
    return {0, none, none, none, none, none, none, none, none};
}

// Linux XP2 RVA 0x26a8d20
Id RemoveAtRandom(std::vector<Id>& choices, Random& gameplay) {
    if (choices.empty()) throw std::invalid_argument("empty quest choices");
    const auto i = gameplay.Get(static_cast<std::uint16_t>(choices.size()));
    const auto choice = choices[i];
    choices.erase(choices.begin() + i);
    return choice;
}

Listeners::~Listeners() { Clear(); }

void Listeners::Clear(std::size_t first) {
    for (std::size_t i = first; i < handles.size(); ++i)
        if (auto stop = std::exchange(handles[i], {})) stop();
}

// Linux XP2 RVA 0x2c94c30
BaseQuest::BaseQuest() : Listeners(2) {}

Registration::Registration(Kind type) : kind(type) {
    switch (kind) {
    case Kind::train_unit: handles.resize(5); break;
    case Kind::tech_boost:
    case Kind::civic_boost: handles.resize(4); break;
    default: handles.resize(3); break;
    }
}

// Linux XP2 RVA 0x26ab220
TrainUnitType::TrainUnitType() : Registration(Kind::train_unit) {}

// Linux XP2 RVA 0x26ab2e0
TriggerTechBoost::TriggerTechBoost() : Registration(Kind::tech_boost) {}

// Linux XP2 RVA 0x26ab340
TriggerCivicBoost::TriggerCivicBoost() : Registration(Kind::civic_boost) {}

// Linux XP2 RVA 0x26a6f80
Manager::Manager(world::Quests& storage, Random& random, influence::EnvoyEffects& effects)
    : records(storage), gameplay(random), envoys(effects) {
    records.current.clear();
    records.completed.clear();
}

// Linux XP2 RVA 0x26a6e50
const Manager* Manager::Get(const components::Game& game) {
    const auto* slot = dynamic_cast<const components::QuestsComponent*>(
        game.GetComponentByIndex(game.quests_index));
    return slot ? &slot->manager : nullptr;
}

// Linux XP2 RVA 0x26a8d10
components::Game* Manager::EditParent() { return parent; }

// Linux XP2 RVA 0x2c958b0
std::vector<Quest>& Manager::GetCurrentQuestData() { return records.current; }

// Linux XP2 RVA 0x22f5950
std::uint32_t Manager::size() const { return static_cast<std::uint32_t>(definitions.size()); }

// Linux XP2 RVA 0x26ab520
std::uint32_t Manager::GetCount() const { return size(); }

initialization::GameSignals* Manager::game_signals() {
    auto* game = EditParent();
    return game && game->state ? game->state->game.signals.get() : nullptr;
}

// Convenience input for fixtures with a known collection order.
void Manager::Initialize(std::vector<Kind> collection) {
    std::vector<Hash> hashes;
    for (const auto kind : collection) hashes.push_back(quest_hash(kind));
    Initialize(std::move(hashes), game_present, parent);
}

// Linux XP2 RVA 0x26a7280
void Manager::Initialize(std::vector<Hash> collection, bool present, components::Game* owner) {
    parent = owner;
    game_present = present;
    definitions = std::move(collection);
    Reset();
    std::array<Id, names.size()> types;
    for (std::size_t i = 0; i < types.size(); ++i)
        types[i] = GetIndex(initialization::MakeHash(names[i]));
    AllocateAndRegisterConversion(types[0]);
    AllocateAndRegisterTradeRoute(types[1]);
    AllocateAndRegisterCamp(types[2]);
    AllocateAndRegisterUnit(types[3]);
    AllocateAndRegisterDistrict(types[4]);
    AllocateAndRegisterTechBoost(types[5]);
    AllocateAndRegisterCivicBoost(types[6]);
    AllocateAndRegisterGreatPerson(types[7]);
    SubscribeToSignals();
}

// Linux XP2 RVA 0x2952eb0
Id Manager::GetIndex(Hash type) const {
    return GetTypeIndex(type);
}

// Linux XP2 RVA 0x2958ff0
Id Manager::GetTypeIndex(Hash type) const {
    if (type < size()) return static_cast<Id>(type);
    if (!IsHash(type)) return none;
    const auto* found = Find(type);
    return found ? static_cast<Id>(found - definitions.data()) : none;
}

// Linux XP2 RVA 0x295cda0
const Hash* Manager::Find(Hash type) const {
    if (type < definitions.size()) return &definitions[type];
    const auto it = std::ranges::find(definitions, type);
    return it == definitions.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x26a7400
void Manager::Reset() {
    assigned = 0;
    records.current.clear();
    records.completed.clear();
    ResetLogic();
}

// Linux XP2 RVA 0x26ab430
void Manager::ResetLogic() {
    fallback.reset();
    logic.clear();
    logic.resize(GetCount());
}

void Manager::register_quest(Id type, Kind kind) {
    if (type < 0 || static_cast<std::size_t>(type) > logic.size()) return;
    // IndexList has a separate default element for out-of-range indices.
    auto& slot = static_cast<std::size_t>(type) == logic.size() ? fallback : logic[type];
    switch (kind) {
    case Kind::train_unit: slot = std::make_unique<TrainUnitType>(); break;
    case Kind::tech_boost: slot = std::make_unique<TriggerTechBoost>(); break;
    case Kind::civic_boost: slot = std::make_unique<TriggerCivicBoost>(); break;
    default: slot = std::make_unique<Registration>(kind); break;
    }
    SubscribeQuest(*slot);
}

// Linux XP2 RVA 0x26a8510
void Manager::AllocateAndRegisterConversion(Id type) { register_quest(type, Kind::conversion); }

// Linux XP2 RVA 0x26a85e0
void Manager::AllocateAndRegisterTradeRoute(Id type) { register_quest(type, Kind::trade_route); }

// Linux XP2 RVA 0x26a86b0
void Manager::AllocateAndRegisterCamp(Id type) { register_quest(type, Kind::clear_camp); }

// Linux XP2 RVA 0x26a8780
void Manager::AllocateAndRegisterUnit(Id type) { register_quest(type, Kind::train_unit); }

// Linux XP2 RVA 0x26a8850
void Manager::AllocateAndRegisterDistrict(Id type) { register_quest(type, Kind::district); }

// Linux XP2 RVA 0x26a8920
void Manager::AllocateAndRegisterTechBoost(Id type) { register_quest(type, Kind::tech_boost); }

// Linux XP2 RVA 0x26a89f0
void Manager::AllocateAndRegisterCivicBoost(Id type) { register_quest(type, Kind::civic_boost); }

// Linux XP2 RVA 0x26a8ac0
void Manager::AllocateAndRegisterGreatPerson(Id type) { register_quest(type, Kind::great_person); }

// Linux XP2 RVA 0x2c94f80
void Manager::SubscribeQuest(Registration& quest) {
    quest.Clear();
    auto* live = game_signals();
    if (live) {
        quest.handles[0] = live->war_declared.Subscribe(
            [this, kind = quest.kind](Id a, Id b, Hash, bool) { OnWarDeclared(kind, a, b); });
    } else {
        quest.handles[0] = signals.war.Subscribe(
            [this, kind = quest.kind](Id a, Id b) { OnWarDeclared(kind, a, b); });
    }
    quest.handles[1] = (live ? live->player_destroyed : signals.destroyed).Subscribe(
        [this, kind = quest.kind](Id player) { OnPlayerDestroyed(kind, player); });
    switch (quest.kind) {
    case Kind::conversion: SubscribeConversion(quest); break;
    case Kind::trade_route: SubscribeTradeRoute(quest); break;
    case Kind::clear_camp: SubscribeCamp(quest); break;
    case Kind::train_unit: SubscribeUnit(quest); break;
    case Kind::district: SubscribeDistrict(quest); break;
    case Kind::tech_boost: SubscribeTechBoost(quest); break;
    case Kind::civic_boost: SubscribeCivicBoost(quest); break;
    case Kind::great_person: SubscribeGreatPerson(quest); break;
    }
}

// Linux XP2 RVA 0x2c96590
void Manager::SubscribeConversion(Registration& quest) {
    quest.Clear(2);
    quest.handles[2] = signals.religion.Subscribe(
        [this](Id owner, bool capital, Id religion) { OnCityChangesReligion(owner, capital, religion); });
}

// Linux XP2 RVA 0x2c978a0
void Manager::SubscribeTradeRoute(Registration& quest) {
    quest.Clear(2);
    if (auto* live = game_signals()) {
        quest.handles[2] = live->route_started.Subscribe(
            [this](WorkerCityID from, WorkerCityID to) { OnTradeRouteStarted(from.owner, to.owner); });
        return;
    }
    quest.handles[2] = signals.trade_route.Subscribe(
        [this](Id from, Id to) { OnTradeRouteStarted(from, to); });
}

// Linux XP2 RVA 0x2c95e50
void Manager::SubscribeCamp(Registration& quest) {
    quest.Clear(2);
    if (auto* live = game_signals()) {
        quest.handles[2] = live->improvement_destroyed_by_unit.Subscribe(
            [this](Id type, const initialization::StartingUnit* unit) {
                if (unit) OnImprovementDestroyedByUnit(type, unit->GetOwner(), unit->GetLocation());
            });
        return;
    }
    quest.handles[2] = signals.improvement.Subscribe(
        [this](Id type, Id owner, PlotCoord location) { OnImprovementDestroyedByUnit(type, owner, location); });
}

// Linux XP2 RVA 0x2c97f60
void Manager::SubscribeUnit(Registration& quest) {
    quest.Clear(2);
    auto* live = game_signals();
    if (live) {
        quest.handles[2] = live->unit_created.Subscribe(
            [this](const initialization::StartingUnit* unit, const found_city::Record*) {
                if (unit) OnUnitCreated(unit->GetOwner(), unit->GetType());
            });
    } else {
        quest.handles[2] = signals.unit.Subscribe([this](Id actor, Id unit) { OnUnitCreated(actor, unit); });
    }
    quest.handles[3] = (live ? live->tech_researched : signals.technology).Subscribe(
        [this](Id actor, Id tech) { OnTrainUnitTechnologyResearched(actor, tech); });
    quest.handles[4] = (live ? live->civic_culturevated : signals.civic).Subscribe(
        [this](Id actor, Id civic) { OnTrainUnitCivicCulturevated(actor, civic); });
}

// Linux XP2 RVA 0x2c9a240
void Manager::SubscribeDistrict(Registration& quest) {
    quest.Clear(2);
    if (auto* live = game_signals(); live && live->build) {
        quest.handles[2] = live->district_constructed.Subscribe(
            [this, live](const DistrictWork* district, bool) {
                if (district) OnDistrictConstructed(district->GetOwner(live->build->yields),
                                                     district->GetType());
            });
        return;
    }
    quest.handles[2] = signals.district.Subscribe(
        [this](Id actor, Id district) { OnDistrictConstructed(actor, district); });
}

// Linux XP2 RVA 0x2c998f0
void Manager::SubscribeTechBoost(Registration& quest) {
    quest.Clear(2);
    auto* live = game_signals();
    quest.handles[2] = (live ? live->tech_researched : signals.technology).Subscribe(
        [this](Id actor, Id tech) { OnTechnologyResearched(actor, tech); });
    quest.handles[3] = signals.tech_boost.Subscribe(
        [this](Id actor, Id tech) { OnTechnologyBoosted(actor, tech); });
}

// Linux XP2 RVA 0x2c98fc0
void Manager::SubscribeCivicBoost(Registration& quest) {
    quest.Clear(2);
    auto* live = game_signals();
    quest.handles[2] = (live ? live->civic_culturevated : signals.civic).Subscribe(
        [this](Id actor, Id civic) { OnCivicCulturevated(actor, civic); });
    quest.handles[3] = signals.civic_boost.Subscribe(
        [this](Id actor, Id civic) { OnCivicBoosted(actor, civic); });
}

// Linux XP2 RVA 0x2c96c40
void Manager::SubscribeGreatPerson(Registration& quest) {
    quest.Clear(2);
    auto* live = game_signals();
    if (!live && people && people->parent) live = people->parent->signals.get();
    if (live) {
        quest.handles[2] = live->great_person_created.Subscribe(
            [this](const initialization::StartingUnit* unit, Id, Id, Id) {
                if (unit) OnGreatPersonCreated(unit->GetOwner(), unit->IsGreatPerson(),
                                                unit->GetGreatPerson().person_class);
            });
    } else {
        quest.handles[2] = signals.great_person.Subscribe(
            [this](Id owner, bool person, Id type) { OnGreatPersonCreated(owner, person, type); });
    }
}

// Linux XP2 RVA 0x26a7460
void Manager::SubscribeToSignals() {
    if (world_builder || !game_present) return;
    manager_listeners.Clear();
    auto* live = game_signals();
    manager_listeners.handles[0] = (live ? live->players_met : signals.met).Subscribe(
        [this](Id a, Id b) { OnPlayersMet(a, b); });
    if (parent) game_eras = parent->GetComponentByName("GameEras") != nullptr;
    meeting_signal = true;
    era_signal = game_eras ? EraSignal::game : EraSignal::player;
    if (game_eras) {
        manager_listeners.handles[2] = (live ? live->game_era_changed : signals.game_era).Subscribe(
            [this](Id previous, Id next) { OnGameEraChanged(previous, next); });
    } else {
        manager_listeners.handles[1] = (live ? live->player_era_changed : signals.player_era).Subscribe(
            [this](Id actor, Id previous, Id next) { OnPlayerChangeEra(actor, previous, next); });
    }
}

// Linux XP2 RVA 0x26a76c0
void Manager::UnsubscribeFromSignals() {
    if (world_builder) return;
    manager_listeners.Clear();
    meeting_signal = false;
    era_signal = EraSignal::disabled;
}

// Linux XP2 RVA 0x26a7640
void Manager::Uninitialize() {
    archive_id = 0xffffffffu;
    UnsubscribeFromSignals();
    assigned = 0;
    records.current.clear();
    records.completed.clear();
    logic.clear();
}

// Linux XP2 RVA 0x2c94d00
Id Manager::GetType(Kind kind) const {
    const auto* found = Find(quest_hash(kind));
    return found ? static_cast<Id>(found - definitions.data()) : none;
}

// Linux XP2 RVA 0x26a77d0
bool Manager::HasActiveQuestFromPlayer(Id actor, Id client, Id type) const {
    return std::ranges::any_of(records.current, [&](const Quest& q) {
        return q.state == 1 && q.actor == actor && q.client == client && q.type == type;
    });
}

// Linux XP2 RVA 0x26a7850
Id Manager::CountActiveQuestsFromPlayer(Id actor, Id client) const {
    return static_cast<Id>(std::ranges::count_if(records.current, [&](const Quest& q) {
        return q.state == 1 && q.actor == actor && q.client == client;
    }));
}

// Linux XP2 RVA 0x26a81b0
bool Manager::MatchesType(Id type, const std::unique_ptr<Registration>& quest) const {
    return quest && GetType(quest->kind) == type;
}

// Linux XP2 RVA 0x26a7cb0
void Manager::AttemptNewQuests(Id client, Id actor) {
    if (CountActiveQuestsFromPlayer(actor, client) >= 1) return;
    Id latest = std::numeric_limits<Id>::min();
    Id previous = none;
    for (const auto& q : records.completed) {
        if (q.client == client && q.actor == actor && q.completed > latest) {
            latest = q.completed;
            previous = q.type;
        }
    }
    std::vector<Id> choices;
    for (const auto& quest : logic) {
        if (!quest) throw std::logic_error("unregistered quest definition");
        const auto kind = quest->kind;
        const auto type = GetType(kind);
        if (type != previous && IsValidToStartQuest(kind, client, actor)) choices.push_back(type);
    }
    if (choices.empty()) return;
    const auto type = RemoveAtRandom(choices, gameplay);
    const auto it = std::ranges::find_if(logic, [&](const auto& quest) { return MatchesType(type, quest); });
    if (it == logic.end()) return;
    auto q = NewQuest();
    const auto id = assigned;
    assigned = static_cast<Id>(static_cast<std::uint32_t>(assigned) + 1u);
    StartQuest((*it)->kind, q, client, actor, id);
    GetCurrentQuestData().push_back(q);
}

// Linux XP2 RVA 0x26a7fc0
void Manager::OnPlayersMet(Id first, Id second) {
    if (first == none || second == none) return;
    AttemptNewQuests(first, second);
    AttemptNewQuests(second, first);
}

// Linux XP2 RVA 0x26a8030
void Manager::OnGameEraChanged(Id, Id) {
    const auto& roster = parent && parent->state ? parent->state->game.GetWasEverAliveIDs() : ever_alive;
    for (const auto client : roster)
        for (const auto actor : roster) AttemptNewQuests(client, actor);
}

// Linux XP2 RVA 0x26a80e0
void Manager::OnPlayerChangeEra(Id actor, Id, Id) {
    const auto& roster = parent && parent->state ? parent->state->game.GetWasEverAliveIDs() : ever_alive;
    for (const auto client : roster) AttemptNewQuests(client, actor);
}

// Linux XP2 RVA 0x2c95230
bool Manager::IsValidToStartQuest(Kind kind, Id client, Id actor) const {
    if (GetType(kind) == none || client == actor || client == none || actor == none) return false;
    const auto& giver = players.at(client);
    const auto& receiver = players.at(actor);
    if (!giver.quests.GetPlayer().alive || !receiver.quests.GetPlayer().alive ||
        !giver.quests.CanProposeQuests() || !receiver.quests.CanCompleteQuests() ||
        !giver.met.test(actor) || giver.at_war.test(actor)) return false;
    switch (kind) {
    case Kind::conversion: return IsConversionValid(client, actor);
    case Kind::trade_route: return IsTradeRouteValid(client, actor);
    case Kind::clear_camp: return IsAnyCampNearClient(client);
    case Kind::train_unit: return IsAnyUnitValid(actor);
    case Kind::district: return IsAnyDistrictValid(actor);
    case Kind::tech_boost: return IsAnyTechBoostValid(actor);
    case Kind::civic_boost: return IsAnyCivicBoostValid(actor);
    case Kind::great_person: return IsAnyClassValid(actor);
    }
    return false;
}

// Linux XP2 RVA 0x2c95310
void Manager::StartQuest(Kind kind, Quest& q, Id client, Id actor, Id id) {
    if (q.state != 0 || !IsValidToStartQuest(kind, client, actor)) return;
    q.state = 1;
    q.client = client;
    q.actor = actor;
    q.type = GetType(kind);
    q.id = id;
    q.started = parent && parent->state ? parent->state->game.GetCurrentGameTurn() : turn;
    switch (kind) {
    case Kind::conversion: StartConversion(q, actor); break;
    case Kind::trade_route:
    case Kind::clear_camp: break;
    case Kind::train_unit: StartTrainUnit(q, actor); break;
    case Kind::district: StartDistrict(q, actor); break;
    case Kind::tech_boost: StartTechBoost(q, actor); break;
    case Kind::civic_boost: StartCivicBoost(q, actor); break;
    case Kind::great_person: StartGreatPerson(q, actor); break;
    }
    if (report) report(q);
    if (notify) notify(q);
}

// All eight CompleteQuest_Impl methods give one free token through the actor.
// Linux XP2 RVA 0x2c97a70
void Manager::GiveQuestReward(const Quest& q) {
    const auto& actor = players.at(q.actor);
    const auto& client = players.at(q.client);
    if (!actor.influence) throw std::logic_error("missing quest actor influence");
    const influence::Recipient recipient{
        client.quests.GetPlayer(), client.blocked_from, actor.met.test(q.client)};
    (void)actor.influence->GiveFreeTokenToPlayer(actor.quests.GetPlayer(), recipient, envoys);
}

// Linux XP2 RVA 0x2c95530
bool Manager::CompleteQuest(Quest& q) {
    if (q.state != 1) return false;
    q.state = 2;
    q.completed = parent && parent->state ? parent->state->game.GetCurrentGameTurn() : turn;
    if (report) report(q);
    if (notify) notify(q);
    GiveQuestReward(q);
    return true;
}

// Linux XP2 RVA 0x2c95710
void Manager::CancelQuest(Quest& q) {
    if (q.state != 1) return;
    q.state = 3;
    // Each registered CancelQuest_Impl immediately returns.
    if (report) report(q);
}

// Linux XP2 RVA 0x2c950f0
void Manager::OnWarDeclared(Kind kind, Id first, Id second) {
    const auto type = GetType(kind);
    for (auto& q : GetCurrentQuestData()) {
        if (q.type == type && ((q.actor == first && q.client == second) ||
                               (q.client == first && q.actor == second))) CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c951a0
void Manager::OnPlayerDestroyed(Kind kind, Id player) {
    const auto type = GetType(kind);
    for (auto& q : GetCurrentQuestData())
        if (q.type == type && (q.actor == player || q.client == player)) CancelQuest(q);
}

// Linux XP2 RVA 0x2c97a20
bool Manager::IsTradeRouteValid(Id client, Id actor) const {
    return game_present && (!outgoing_routes || outgoing_routes(actor, client) == 0);
}

// Linux XP2 RVA 0x2c97960
void Manager::OnTradeRouteStarted(Id origin_owner, Id destination_owner) {
    if (origin_owner == none || destination_owner == none) return;
    const auto type = GetType(Kind::trade_route);
    for (auto& q : GetCurrentQuestData())
        if (q.type == type && q.actor == origin_owner && q.client == destination_owner)
            CompleteQuest(q);
}

// Linux XP2 RVA 0x2c966f0
bool Manager::IsConversionValid(Id client, Id actor) const {
    const auto& p = players.at(actor);
    const auto& capital = players.at(client).capital;
    return p.created_religion && p.religion != none && capital && capital->majority != p.religion;
}

// Linux XP2 RVA 0x2c96770
void Manager::StartConversion(Quest& q, Id actor) const {
    const auto religion = players.at(actor).religion;
    if (religion != none) q.primary = religion;
}

// Linux XP2 RVA 0x2c96650
void Manager::OnCityChangesReligion(Id owner, bool capital, Id religion) {
    const auto type = GetType(Kind::conversion);
    for (auto& q : GetCurrentQuestData())
        if (q.type == type && q.client == owner && capital && q.primary == religion)
            CompleteQuest(q);
}

// Linux XP2 RVA 0x2c961a0
Id Manager::GetMaximumCampDistance() const {
    return 5;
}

// Linux XP2 RVA 0x2c961b0
PlotCoord Manager::GetClientLocation(Id client) const {
    const auto& capital = players.at(client).capital;
    return capital ? capital->location : PlotCoord{-9999, -9999};
}

// Linux XP2 RVA 0x2c96030
bool Manager::IsAnyCampNearClient(Id client) const {
    if (!map || camp == none) return false;
    const auto center = GetClientLocation(client);
    if (!center.IsValid()) return false;
    bool found = false;
    map->IterateNeighbors(center.x, center.y, GetMaximumCampDistance(), [&](const Map::Plot* plot) {
        if (valid(improvements, plot->index) && improvements[plot->index] == camp) found = true;
    });
    return found;
}

// Linux XP2 RVA 0x2c96130
bool Manager::IsCampNearClient(Id client, PlotCoord location) const {
    if (!map || camp == none) return false;
    const auto center = GetClientLocation(client);
    return center.IsValid() && map->GetPlotDistance(map->GetPlotIndex(center),
        map->GetPlotIndex(location)) <= GetMaximumCampDistance();
}

// Linux XP2 RVA 0x2c95ef0
void Manager::OnImprovementDestroyedByUnit(Id improvement, Id owner, PlotCoord location) {
    if (camp == none || improvement != camp || !location.IsValid()) return;
    const auto type = GetType(Kind::clear_camp);
    for (auto& q : GetCurrentQuestData()) {
        if (q.type != type) continue;
        if (q.actor == owner && IsCampNearClient(q.client, location)) CompleteQuest(q);
        else if (!IsAnyCampNearClient(q.client)) CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c99d10
bool Manager::IsTechBoostValid(Id actor, Id technology) const {
    const auto& p = players.at(actor);
    if (!techs || !p.techs || p.techs->HasTech(*techs, technology) ||
        p.techs->HasBoostBeenTriggered(*techs, technology) ||
        !valid(techs->definitions, technology) ||
        std::ranges::find(techs->boosts, technology, &research::Boost::technology) ==
            techs->boosts.end()) return false;
    const auto era = techs->definitions[technology].era;
    return era != none && era == p.era;
}

// Linux XP2 RVA 0x2c99b50
bool Manager::IsAnyTechBoostValid(Id actor) const {
    return techs && any_valid(techs->definitions.size(),
        [&](Id id) { return IsTechBoostValid(actor, id); });
}

// Linux XP2 RVA 0x2c99c50
std::vector<Id> Manager::FindValidTechBoosts(Id actor) const {
    return collect(techs ? techs->definitions.size() : 0,
        [&](Id id) { return IsTechBoostValid(actor, id); });
}

// Linux XP2 RVA 0x2c99bb0
void Manager::StartTechBoost(Quest& q, Id actor) {
    q.primary = select_target(FindValidTechBoosts(actor), gameplay);
}

// Linux XP2 RVA 0x2c99a80
void Manager::OnTechnologyBoosted(Id actor, Id technology) {
    const auto type = GetType(Kind::tech_boost);
    // This subscriber reacquires the current list after each successful award.
    std::size_t i = 0;
    while (i < GetCurrentQuestData().size()) {
        auto& q = GetCurrentQuestData()[i];
        if (matches(q, type, actor, technology) && CompleteQuest(q)) i = 0;
        else ++i;
    }
}

// Linux XP2 RVA 0x2c999f0
void Manager::OnTechnologyResearched(Id actor, Id technology) {
    const auto type = GetType(Kind::tech_boost);
    for (auto& q : GetCurrentQuestData())
        if (matches(q, type, actor, technology)) CancelQuest(q);
}

// Linux XP2 RVA 0x2c993b0
bool Manager::IsCivicBoostValid(Id actor, Id civic) const {
    const auto& p = players.at(actor);
    if (!culture || !p.culture || p.culture->HasCivic(*culture, civic) ||
        p.culture->HasBoostBeenTriggered(*culture, civic) ||
        !valid(culture->definitions, civic) ||
        std::ranges::find(culture->boosts, civic, &civics::Boost::civic) ==
            culture->boosts.end()) return false;
    const auto era = culture->definitions[civic].era;
    return era != none && era == p.era;
}

// Linux XP2 RVA 0x2c991f0
bool Manager::IsAnyCivicBoostValid(Id actor) const {
    return culture && any_valid(culture->definitions.size(),
        [&](Id id) { return IsCivicBoostValid(actor, id); });
}

// Linux XP2 RVA 0x2c992f0
std::vector<Id> Manager::FindValidCivicBoosts(Id actor) const {
    return collect(culture ? culture->definitions.size() : 0,
        [&](Id id) { return IsCivicBoostValid(actor, id); });
}

// Linux XP2 RVA 0x2c99250
void Manager::StartCivicBoost(Quest& q, Id actor) {
    q.primary = select_target(FindValidCivicBoosts(actor), gameplay);
}

// Linux XP2 RVA 0x2c99150
void Manager::OnCivicBoosted(Id actor, Id civic) {
    const auto type = GetType(Kind::civic_boost);
    for (auto& q : GetCurrentQuestData())
        if (matches(q, type, actor, civic)) CompleteQuest(q);
}

// Linux XP2 RVA 0x2c990c0
void Manager::OnCivicCulturevated(Id actor, Id civic) {
    const auto type = GetType(Kind::civic_boost);
    for (auto& q : GetCurrentQuestData())
        if (matches(q, type, actor, civic)) CancelQuest(q);
}

// Linux XP2 RVA 0x2c984b0
bool Manager::IsUnitUpgradeAvailable(Id actor, Id unit) const {
    if (!valid(units, unit)) return false;
    const auto& p = players.at(actor);
    for (const auto upgrade : units[unit].upgrades) {
        if (!valid(units, upgrade)) continue;
        const auto& u = units[upgrade];
        const bool has_tech = u.tech == none || (p.techs && techs && p.techs->HasTech(*techs, u.tech));
        const bool has_civic = u.civic == none ||
            (p.culture && culture && p.culture->HasCivic(*culture, u.civic));
        if (has_tech && has_civic && valid(p.trainable, upgrade) && p.trainable[upgrade])
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c98630
bool Manager::IsUnitValid(Id actor, Id unit) const {
    const auto& p = players.at(actor);
    if (!valid(p.trainable, unit) || !p.trainable[unit] || !valid(units, unit)) return false;
    const auto& u = units[unit];
    return u.can_train && (u.combat > 0 || u.ranged > 0 || u.bombard > 0) &&
        !IsUnitUpgradeAvailable(actor, unit) && u.prereq_era == p.era;
}

// Linux XP2 RVA 0x2c982f0
bool Manager::IsAnyUnitValid(Id actor) const {
    return any_valid(units.size(), [&](Id id) { return IsUnitValid(actor, id); });
}

// Linux XP2 RVA 0x2c983f0
std::vector<Id> Manager::FindValidUnits(Id actor) const {
    return collect(units.size(), [&](Id id) { return IsUnitValid(actor, id); });
}

// Linux XP2 RVA 0x2c98350
void Manager::StartTrainUnit(Quest& q, Id actor) {
    q.primary = select_target(FindValidUnits(actor), gameplay);
}

// Linux XP2 RVA 0x2c980e0
void Manager::OnUnitCreated(Id actor, Id unit) {
    const auto type = GetType(Kind::train_unit);
    for (auto& q : GetCurrentQuestData())
        if (matches(q, type, actor, unit)) CompleteQuest(q);
}

void Manager::cancel_upgraded_units(Id actor) {
    if (actor == none) return;
    const auto type = GetType(Kind::train_unit);
    for (auto& q : GetCurrentQuestData())
        if (q.type == type && q.actor == actor && IsUnitUpgradeAvailable(actor, q.primary))
            CancelQuest(q);
}

// Linux XP2 RVA 0x2c98180
void Manager::OnTrainUnitTechnologyResearched(Id actor, Id) {
    cancel_upgraded_units(actor);
}

// Linux XP2 RVA 0x2c98230
void Manager::OnTrainUnitCivicCulturevated(Id actor, Id) {
    cancel_upgraded_units(actor);
}

// Linux XP2 RVA 0x2c9a550
bool Manager::IsDistrictValid(Id actor, Id district) const {
    const auto& p = players.at(actor);
    if (!valid(p.zoneable, district) || !p.zoneable[district] || !valid(districts, district))
        return false;
    const auto& d = districts[district];
    if (!d.specialty || d.prereq_era == none ||
        great_people::GetMaxEra(eras, d.prereq_era, p.era) != p.era) return false;
    return d.max_per_player < 0 ||
        static_cast<float>(p.district_counts.at(district)) < d.max_per_player;
}

// Linux XP2 RVA 0x2c9a390
bool Manager::IsAnyDistrictValid(Id actor) const {
    return any_valid(districts.size(), [&](Id id) { return IsDistrictValid(actor, id); });
}

// Linux XP2 RVA 0x2c9a490
std::vector<Id> Manager::FindValidDistricts(Id actor) const {
    return collect(districts.size(), [&](Id id) { return IsDistrictValid(actor, id); });
}

// Linux XP2 RVA 0x2c9a3f0
void Manager::StartDistrict(Quest& q, Id actor) {
    q.primary = select_target(FindValidDistricts(actor), gameplay);
}

// Linux XP2 RVA 0x2c9a2e0
void Manager::OnDistrictConstructed(Id actor, Id district) {
    const auto type = GetType(Kind::district);
    for (auto& q : GetCurrentQuestData())
        if (matches(q, type, actor, district)) CompleteQuest(q);
}

// Linux XP2 RVA 0x2c96fa0
bool Manager::IsClassValid(Id actor, Id person_class) const {
    const auto& p = players.at(actor);
    if (!game_present || !people || !valid(people->classes, person_class) || !p.points ||
        !people->CanEverEarnClass(*p.points, person_class, true)) return false;
    const auto era = people->GetAvailablePersonEraByClass(person_class);
    return p.era != none && era != none &&
        (great_people::GetMaxEra(people->eras, p.era, era) == p.era ||
         people->GetNextEra(p.era) == era);
}

// Linux XP2 RVA 0x2c96dd0
bool Manager::IsAnyClassValid(Id actor) const {
    return people && any_valid(people->classes.size(),
        [&](Id id) { return IsClassValid(actor, id); });
}

// Linux XP2 RVA 0x2c96ed0
std::vector<Id> Manager::FindValidClasses(Id actor) const {
    return collect(people ? people->classes.size() : 0,
        [&](Id id) { return IsClassValid(actor, id); });
}

// Linux XP2 RVA 0x2c96e30
void Manager::StartGreatPerson(Quest& q, Id actor) {
    q.primary = select_target(FindValidClasses(actor), gameplay);
}

// Linux XP2 RVA 0x2c96ce0
void Manager::OnGreatPersonCreated(Id owner, bool great_person, Id person_class) {
    if (owner == none || !great_person || !game_present || !people) return;
    const auto type = GetType(Kind::great_person);
    for (auto& q : GetCurrentQuestData()) {
        if (q.type != type) continue;
        if (q.actor == owner && q.primary == person_class) CompleteQuest(q);
        else if (!people->IsClassAvailable(q.primary)) CancelQuest(q);
    }
}

// Linux XP2 RVA 0x295d410
const CommemorationDefinition* CommemorationEffects::At(std::uint32_t index) const {
    return index < definitions.size() ? &definitions[index] : nullptr;
}

// Linux XP2 RVA 0x242ddb0
const CommemorationDefinition* CommemorationEffects::Find(Hash type) const {
    if (const auto* indexed = At(type)) return indexed;
    const auto it = std::ranges::find(definitions, type, &CommemorationDefinition::hash);
    return it == definitions.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x23ddd60
modifiers::Object CommemorationEffects::MakeObject(Id player, Id type) const {
    const auto* row = Find(type);
    return row ? player_object(player, 5, static_cast<Id>(row->hash)) : nullptr;
}

// Linux XP2 RVA 0x23e6b20
void CommemorationEffects::OnCommemorationBegun_AttachGameEffects(Id type, Id player) {
    if (type == none || player == none) return;
    const auto* row = Find(type);
    if (!row) return;
    auto names = row->modifier_ids;
    std::ranges::sort(names);
    std::vector<modifiers::Definition> selected;
    for (const auto& name : names) {
        if (name.empty()) continue;
        if (auto definition = system.GetModifierDefinition(name)) selected.push_back(definition);
    }
    if (selected.empty()) return;
    const auto owner = MakeObject(player, type);
    for (const auto& definition : selected) system.AttachModifier(owner, definition, true);
}

// Linux XP2 RVA 0x23e6df0
void CommemorationEffects::OnCommemorationEnded_DetachGameEffects(Id type, Id player) {
    if (type == none || player == none) return;
    system.ObjectDestroyed(MakeObject(player, type));
}

// Linux XP2 RVA 0x23a5a90
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a5b10
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Apply(eras::GameEras& world, Id player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerAlwaysAllowedCommemorationQuestCount(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a5b50
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Remove(eras::GameEras& world, Id player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerAlwaysAllowedCommemorationQuestCount(player, static_cast<Id>(0u - amount));
    return true;
}

// Linux XP2 RVA 0x2d2acf0
void CommemorationAvailable::Unregister(NotificationPool& pool) {
    pool.available.clear();
}

// Linux XP2 RVA 0x2d2ac40
bool CommemorationAvailable::IsExpired(const eras::GameEras& world) const {
    return !world.game.game_attached || world.GetPlayerNumAllowedCommemorations(player) <= 0;
}

// Linux XP2 RVA 0x2d2ac90
bool CommemorationAvailable::IsValidForPhase(const Processor& turns) const {
    return turns.IsAllowTacticalCommands(player);
}

} // namespace c6::quests

namespace c6::requirements {

// Linux XP2 RVA 0x23b7190
bool PlayerAlwaysAllowedCommemorationQuest::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = begun_.Subscribe(
        // Linux XP2 RVA 0x24117d0
        [this](std::int32_t type, std::int32_t player) { OnCommemorationBegun(type, player); });
    return true;
}

// Linux XP2 RVA 0x23b72c0
State PlayerAlwaysAllowedCommemorationQuest::Test() {
    const auto* player = ResolvePlayer(GetContext());
    const auto* game = queries_.game ? queries_.game(GetContext()) : nullptr;
    return player && game && game->game.game_attached &&
        game->IsPlayerAlwaysAllowedCommemorationQuest(player->player.id) ? Met : NotMet;
}

// Linux XP2 RVA 0x23b7340
void PlayerAlwaysAllowedCommemorationQuest::OnCommemorationBegun(std::int32_t, std::int32_t player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && context->player.id == player) Invalidate();
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>
// XP2 pending 0x2246780
c6::quests::CommemorationEffects::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2246780";
}
// XP2 pending 0x2249910
c6::quests::CommemorationEffects::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2249910";
}
// XP2 pending 0x229f410
void c6::quests::CommemorationEffects::clear() {
    throw "TODO: reconstruct 0x229f410";
}
// XP2 pending 0x22b9940
void c6::quests::CommemorationEffects::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x22b9940";
}
// XP2 pending 0x22b9980
void c6::quests::CommemorationEffects::push_back(GameCore::Definition::CommemorationType * value) {
    throw "TODO: reconstruct 0x22b9980";
}
// XP2 pending 0x228b370
c6::quests::CommemorationEffects::iterator c6::quests::CommemorationEffects::begin() {
    throw "TODO: reconstruct 0x228b370";
}
// XP2 pending 0x21042e0
c6::quests::CommemorationEffects::const_iterator c6::quests::CommemorationEffects::begin() const {
    throw "TODO: reconstruct 0x21042e0";
}
// XP2 pending 0x228b380
c6::quests::CommemorationEffects::iterator c6::quests::CommemorationEffects::end() {
    throw "TODO: reconstruct 0x228b380";
}
// XP2 pending 0x21042f0
c6::quests::CommemorationEffects::const_iterator c6::quests::CommemorationEffects::end() const {
    throw "TODO: reconstruct 0x21042f0";
}
// XP2 pending 0x2112800
const GameCore::Definition::CommemorationType * c6::quests::CommemorationEffects::AtRow(int32_t rowid) const {
    throw "TODO: reconstruct 0x2112800";
}
// XP2 pending 0x21127f0
uint32_t c6::quests::CommemorationEffects::size() const {
    throw "TODO: reconstruct 0x21127f0";
}
// XP2 pending 0x21042d0
uint32_t c6::quests::CommemorationEffects::GetCount() const {
    throw "TODO: reconstruct 0x21042d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>
// XP2 pending 0x22471a0
c6::quests::Manager::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x22471a0";
}
// XP2 pending 0x22484d0
c6::quests::Manager::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x22484d0";
}
// XP2 pending 0x22a3af0
void c6::quests::Manager::clear() {
    throw "TODO: reconstruct 0x22a3af0";
}
// XP2 pending 0x22f5910
void c6::quests::Manager::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x22f5910";
}
// XP2 pending 0x22f5960
void c6::quests::Manager::push_back(GameCore::Definition::Quest * value) {
    throw "TODO: reconstruct 0x22f5960";
}
// XP2 pending 0x231d820
c6::quests::Manager::iterator c6::quests::Manager::begin() {
    throw "TODO: reconstruct 0x231d820";
}
// XP2 pending 0x231d830
c6::quests::Manager::iterator c6::quests::Manager::end() {
    throw "TODO: reconstruct 0x231d830";
}
// XP2 pending 0x295cd80
const GameCore::Definition::Quest * c6::quests::Manager::At(uint32_t index) const {
    throw "TODO: reconstruct 0x295cd80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>
// XP2 pending 0x26a8430
c6::quests::Manager::~IndexList() {
    throw "TODO: reconstruct 0x26a8430";
}
// XP2 pending 0x26a8410
c6::quests::Manager::IndexList() {
    throw "TODO: reconstruct 0x26a8410";
}
// XP2 pending 0x26a8bf0
void c6::quests::Manager::Reset() {
    throw "TODO: reconstruct 0x26a8bf0";
}
// XP2 pending 0x26a8c00
const Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> > & c6::quests::Manager::get() const {
    throw "TODO: reconstruct 0x26a8c00";
}
// XP2 pending 0x26a8bc0
Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> > & c6::quests::Manager::edit() {
    throw "TODO: reconstruct 0x26a8bc0";
}
// XP2 pending 0x26a8240
const std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > & c6::quests::Manager::operator[](int i) const {
    throw "TODO: reconstruct 0x26a8240";
}
// XP2 pending 0x26a8320
std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > & c6::quests::Manager::operator[](int i) {
    throw "TODO: reconstruct 0x26a8320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Quests
// XP2 pending 0x2b341c0
c6::quests::PlayerQuests::~PlayerQuests() {
    throw "TODO: reconstruct 0x2b341c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::BaseQuest
// XP2 pending 0x2c94c80
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c94c80";
}
// XP2 pending 0x2c94cf0
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c94cf0";
}
// XP2 pending 0x2c94d50
void c6::quests::Manager::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    throw "TODO: reconstruct 0x2c94d50";
}
// XP2 pending 0x2c94df0
void c6::quests::Manager::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    throw "TODO: reconstruct 0x2c94df0";
}
// XP2 pending 0x2c94e90
void c6::quests::Manager::GetReward(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    throw "TODO: reconstruct 0x2c94e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::ClearBarbarianCamp
// XP2 pending 0x26ab1e0
c6::quests::Manager::Manager() {
    throw "TODO: reconstruct 0x26ab1e0";
}
// XP2 pending 0x2c95dd0
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c95dd0";
}
// XP2 pending 0x2c95e30
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c95e30";
}
// XP2 pending 0x2c96350
const char * c6::quests::Manager::GetTypeName() const {
    throw "TODO: reconstruct 0x2c96350";
}
// XP2 pending 0x2c96360
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c96360";
}
// XP2 pending 0x2c96370
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c96370";
}
// XP2 pending 0x2c96020
bool c6::quests::Manager::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    throw "TODO: reconstruct 0x2c96020";
}
// XP2 pending 0x2c960f0
void c6::quests::Manager::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) {
    throw "TODO: reconstruct 0x2c960f0";
}
// XP2 pending 0x2c96100
void c6::quests::Manager::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c96100";
}
// XP2 pending 0x2c96120
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c96120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::ConvertCapitalToReligion
// XP2 pending 0x26ab160
c6::quests::Manager::Manager() {
    throw "TODO: reconstruct 0x26ab160";
}
// XP2 pending 0x2c964a0
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c964a0";
}
// XP2 pending 0x2c96500
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c96500";
}
// XP2 pending 0x2c96810
const char * c6::quests::Manager::GetTypeName() const {
    throw "TODO: reconstruct 0x2c96810";
}
// XP2 pending 0x2c96520
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c96520";
}
// XP2 pending 0x2c96560
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c96560";
}
// XP2 pending 0x2c967a0
void c6::quests::Manager::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c967a0";
}
// XP2 pending 0x2c967c0
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c967c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::RecruitGreatPersonClass
// XP2 pending 0x26ab3a0
c6::quests::Manager::Manager() {
    throw "TODO: reconstruct 0x26ab3a0";
}
// XP2 pending 0x2c96940
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c96940";
}
// XP2 pending 0x2c969a0
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c969a0";
}
// XP2 pending 0x2c97060
const char * c6::quests::Manager::GetTypeName() const {
    throw "TODO: reconstruct 0x2c97060";
}
// XP2 pending 0x2c96a50
void c6::quests::Manager::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    throw "TODO: reconstruct 0x2c96a50";
}
// XP2 pending 0x2c96b40
void c6::quests::Manager::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    throw "TODO: reconstruct 0x2c96b40";
}
// XP2 pending 0x2c969c0
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c969c0";
}
// XP2 pending 0x2c96a10
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c96a10";
}
// XP2 pending 0x2c96dc0
bool c6::quests::Manager::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    throw "TODO: reconstruct 0x2c96dc0";
}
// XP2 pending 0x2c96f70
void c6::quests::Manager::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c96f70";
}
// XP2 pending 0x2c96f90
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c96f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::SendTradeRoute
// XP2 pending 0x26ab1a0
c6::quests::Manager::Manager() {
    throw "TODO: reconstruct 0x26ab1a0";
}
// XP2 pending 0x2c97820
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c97820";
}
// XP2 pending 0x2c97880
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c97880";
}
// XP2 pending 0x2c97ae0
const char * c6::quests::Manager::GetTypeName() const {
    throw "TODO: reconstruct 0x2c97ae0";
}
// XP2 pending 0x2c97af0
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c97af0";
}
// XP2 pending 0x2c97b00
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c97b00";
}
// XP2 pending 0x2c97a60
void c6::quests::Manager::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) {
    throw "TODO: reconstruct 0x2c97a60";
}
// XP2 pending 0x2c97a90
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c97a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::TrainUnitType
// XP2 pending 0x2c97c30
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c97c30";
}
// XP2 pending 0x2c97cd0
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c97cd0";
}
// XP2 pending 0x2c986e0
const char * c6::quests::Manager::GetTypeName() const {
    throw "TODO: reconstruct 0x2c986e0";
}
// XP2 pending 0x2c97d80
void c6::quests::Manager::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    throw "TODO: reconstruct 0x2c97d80";
}
// XP2 pending 0x2c97e70
void c6::quests::Manager::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    throw "TODO: reconstruct 0x2c97e70";
}
// XP2 pending 0x2c97cf0
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c97cf0";
}
// XP2 pending 0x2c97d40
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c97d40";
}
// XP2 pending 0x2c982e0
bool c6::quests::Manager::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    throw "TODO: reconstruct 0x2c982e0";
}
// XP2 pending 0x2c98480
void c6::quests::Manager::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c98480";
}
// XP2 pending 0x2c984a0
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c984a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::TriggerCivicBoost
// XP2 pending 0x2c98cc0
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c98cc0";
}
// XP2 pending 0x2c98d30
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c98d30";
}
// XP2 pending 0x2c99440
const char * c6::quests::Manager::GetTypeName() const {
    throw "TODO: reconstruct 0x2c99440";
}
// XP2 pending 0x2c98de0
void c6::quests::Manager::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    throw "TODO: reconstruct 0x2c98de0";
}
// XP2 pending 0x2c98ed0
void c6::quests::Manager::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    throw "TODO: reconstruct 0x2c98ed0";
}
// XP2 pending 0x2c98d50
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c98d50";
}
// XP2 pending 0x2c98da0
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c98da0";
}
// XP2 pending 0x2c991e0
bool c6::quests::Manager::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    throw "TODO: reconstruct 0x2c991e0";
}
// XP2 pending 0x2c99380
void c6::quests::Manager::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c99380";
}
// XP2 pending 0x2c993a0
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c993a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::TriggerTechBoost
// XP2 pending 0x2c995f0
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c995f0";
}
// XP2 pending 0x2c99660
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c99660";
}
// XP2 pending 0x2c99da0
const char * c6::quests::Manager::GetTypeName() const {
    throw "TODO: reconstruct 0x2c99da0";
}
// XP2 pending 0x2c99710
void c6::quests::Manager::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    throw "TODO: reconstruct 0x2c99710";
}
// XP2 pending 0x2c99800
void c6::quests::Manager::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    throw "TODO: reconstruct 0x2c99800";
}
// XP2 pending 0x2c99680
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c99680";
}
// XP2 pending 0x2c996d0
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c996d0";
}
// XP2 pending 0x2c99b40
bool c6::quests::Manager::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    throw "TODO: reconstruct 0x2c99b40";
}
// XP2 pending 0x2c99ce0
void c6::quests::Manager::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c99ce0";
}
// XP2 pending 0x2c99d00
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c99d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::ZoneDistrictType
// XP2 pending 0x26ab2a0
c6::quests::Manager::Manager() {
    throw "TODO: reconstruct 0x26ab2a0";
}
// XP2 pending 0x2c99f50
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c99f50";
}
// XP2 pending 0x2c99fb0
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c99fb0";
}
// XP2 pending 0x2c9a640
const char * c6::quests::Manager::GetTypeName() const {
    throw "TODO: reconstruct 0x2c9a640";
}
// XP2 pending 0x2c9a060
void c6::quests::Manager::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    throw "TODO: reconstruct 0x2c9a060";
}
// XP2 pending 0x2c9a150
void c6::quests::Manager::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    throw "TODO: reconstruct 0x2c9a150";
}
// XP2 pending 0x2c99fd0
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c99fd0";
}
// XP2 pending 0x2c9a020
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    throw "TODO: reconstruct 0x2c9a020";
}
// XP2 pending 0x2c9a380
bool c6::quests::Manager::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    throw "TODO: reconstruct 0x2c9a380";
}
// XP2 pending 0x2c9a520
void c6::quests::Manager::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c9a520";
}
// XP2 pending 0x2c9a540
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    throw "TODO: reconstruct 0x2c9a540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Manager
// XP2 pending 0x26a6f10
GameCore::Quests::Manager * c6::quests::Manager::CreateComponent() {
    throw "TODO: reconstruct 0x26a6f10";
}
// XP2 pending 0x26a71e0
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x26a71e0";
}
// XP2 pending 0x26a7260
c6::quests::Manager::~Manager() {
    throw "TODO: reconstruct 0x26a7260";
}
// XP2 pending 0x26a78c0
void c6::quests::Manager::GetActiveQuestName(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const {
    throw "TODO: reconstruct 0x26a78c0";
}
// XP2 pending 0x26a7a10
void c6::quests::Manager::GetActiveQuestDescription(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const {
    throw "TODO: reconstruct 0x26a7a10";
}
// XP2 pending 0x26a7b60
void c6::quests::Manager::GetActiveQuestReward(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const {
    throw "TODO: reconstruct 0x26a7b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::QuestData
// XP2 pending 0x2c9aa80
AutoVariableString GameCore::Quests::QuestData::toString() const {
    throw "TODO: reconstruct 0x2c9aa80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CommemorationAvailable
// XP2 pending 0x2d2ad80
c6::quests::CommemorationAvailable::~CommemorationAvailable() {
    throw "TODO: reconstruct 0x2d2ad80";
}
// XP2 pending 0x2d2abf0
c6::quests::CommemorationAvailable::CommemorationAvailable() {
    throw "TODO: reconstruct 0x2d2abf0";
}
// XP2 pending 0x2d2acc0
void c6::quests::CommemorationAvailable::Register() {
    throw "TODO: reconstruct 0x2d2acc0";
}
// XP2 pending 0x2d2aca0
GameCore::Reporting::Notification::Instance * c6::quests::CommemorationAvailable::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    throw "TODO: reconstruct 0x2d2aca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement
// XP2 pending 0x26ab970
GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement::WeightedElement() {
    throw "TODO: reconstruct 0x26ab970";
}
// XP2 pending 0x26abaf0
GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement & source) {
    throw "TODO: reconstruct 0x26abaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount
// XP2 pending 0x2435f90
c6::quests::AdjustPlayerAlwaysAllowCommemorationQuestCount::~AdjustPlayerAlwaysAllowCommemorationQuestCount() {
    throw "TODO: reconstruct 0x2435f90";
}
// XP2 pending 0x2586010
c6::quests::AdjustPlayerAlwaysAllowCommemorationQuestCount::AdjustPlayerAlwaysAllowCommemorationQuestCount() {
    throw "TODO: reconstruct 0x2586010";
}
// XP2 pending 0x23a5a70
const char * c6::quests::AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeName() {
    throw "TODO: reconstruct 0x23a5a70";
}
// XP2 pending 0x23a5a80
void c6::quests::AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a5a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest
// XP2 pending 0x23b7240
c6::requirements::PlayerAlwaysAllowedCommemorationQuest::~PlayerAlwaysAllowedCommemorationQuest() {
    throw "TODO: reconstruct 0x23b7240";
}
// XP2 pending 0x23b72a0
c6::requirements::PlayerAlwaysAllowedCommemorationQuest::~PlayerAlwaysAllowedCommemorationQuest() {
    throw "TODO: reconstruct 0x23b72a0";
}
// XP2 pending 0x23b7170
const char * c6::requirements::PlayerAlwaysAllowedCommemorationQuest::GetTypeName() {
    throw "TODO: reconstruct 0x23b7170";
}
// XP2 pending 0x23b7180
void c6::requirements::PlayerAlwaysAllowedCommemorationQuest::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b7180";
}
#endif // XP2 scaffold
