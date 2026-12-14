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
    pool.Clear();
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
    /* XP2 assembly
    0x2246780: xorps  xmm0,xmm0
    0x2246783: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246787: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224678b: movups XMMWORD PTR [rdi],xmm0
    0x224678e: ret
    */
    throw "TODO: reconstruct 0x2246780";
}
// XP2 pending 0x2249910
c6::quests::CommemorationEffects::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249910: push   rbx
    0x2249911: mov    rbx,rdi
    0x2249914: call   1ec6e30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::clear()@plt>
    0x2249919: lea    rdi,[rbx+0x18]
    0x224991d: call   1eb9400 <std::__1::__vector_base<GameCore::Definition::CommemorationType*, std::__1::allocator<GameCore::Definition::CommemorationType*> >::~__vector_base()@plt>
    0x2249922: mov    rdi,rbx
    0x2249925: pop    rbx
    0x2249926: jmp    1eb9400 <std::__1::__vector_base<GameCore::Definition::CommemorationType*, std::__1::allocator<GameCore::Definition::CommemorationType*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249910";
}
// XP2 pending 0x229f410
void c6::quests::CommemorationEffects::clear() {
    /* XP2 assembly
    0x229f410: push   r15
    0x229f412: push   r14
    0x229f414: push   rbx
    0x229f415: mov    r14,rdi
    0x229f418: mov    rbx,QWORD PTR [r14]
    0x229f41b: mov    r15,QWORD PTR [r14+0x8]
    0x229f41f: cmp    rbx,r15
    0x229f422: je     229f447
    0x229f424: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229f430: mov    rdi,QWORD PTR [rbx]
    0x229f433: test   rdi,rdi
    0x229f436: je     229f43e
    0x229f438: mov    rax,QWORD PTR [rdi]
    0x229f43b: call   QWORD PTR [rax+0x8]
    0x229f43e: add    rbx,0x8
    0x229f442: cmp    r15,rbx
    0x229f445: jne    229f430
    0x229f447: mov    rax,QWORD PTR [r14]
    0x229f44a: mov    rcx,QWORD PTR [r14+0x18]
    0x229f44e: mov    QWORD PTR [r14+0x8],rax
    0x229f452: mov    QWORD PTR [r14+0x20],rcx
    0x229f456: pop    rbx
    0x229f457: pop    r14
    0x229f459: pop    r15
    0x229f45b: ret
    */
    throw "TODO: reconstruct 0x229f410";
}
// XP2 pending 0x22b9940
void c6::quests::CommemorationEffects::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b9940: push   r14
    0x22b9942: push   rbx
    0x22b9943: push   rax
    0x22b9944: mov    rbx,rdi
    0x22b9947: mov    r14d,esi
    0x22b994a: mov    rsi,r14
    0x22b994d: call   1e21f90 <std::__1::vector<GameCore::Definition::CommemorationType*, std::__1::allocator<GameCore::Definition::CommemorationType*> >::reserve(unsigned long)@plt>
    0x22b9952: add    rbx,0x18
    0x22b9956: mov    rdi,rbx
    0x22b9959: mov    rsi,r14
    0x22b995c: add    rsp,0x8
    0x22b9960: pop    rbx
    0x22b9961: pop    r14
    0x22b9963: jmp    1e21f90 <std::__1::vector<GameCore::Definition::CommemorationType*, std::__1::allocator<GameCore::Definition::CommemorationType*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22b9940";
}
// XP2 pending 0x22b9980
void c6::quests::CommemorationEffects::push_back(GameCore::Definition::CommemorationType * value) {
    /* XP2 assembly
    0x22b9980: push   r14
    0x22b9982: push   rbx
    0x22b9983: push   rax
    0x22b9984: mov    rbx,rdi
    0x22b9987: mov    QWORD PTR [rsp],rsi
    0x22b998b: test   rsi,rsi
    0x22b998e: je     22b99d8
    0x22b9990: mov    rax,QWORD PTR [rbx+0x8]
    0x22b9994: cmp    rax,QWORD PTR [rbx+0x10]
    0x22b9998: jae    22b99a8
    0x22b999a: mov    rcx,QWORD PTR [rsp]
    0x22b999e: mov    QWORD PTR [rax],rcx
    0x22b99a1: add    QWORD PTR [rbx+0x8],0x8
    0x22b99a6: jmp    22b99b3
    0x22b99a8: mov    rsi,rsp
    0x22b99ab: mov    rdi,rbx
    0x22b99ae: call   1f06560 <void std::__1::vector<GameCore::Definition::CommemorationType*, std::__1::allocator<GameCore::Definition::CommemorationType*> >::__emplace_back_slow_path<GameCore::Definition::CommemorationType*&>(GameCore::Definition::CommemorationType*&)@plt>
    0x22b99b3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22b99b7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22b99bb: lea    rbx,[rbx+0x18]
    0x22b99bf: mov    r14,rsp
    0x22b99c2: mov    rdx,r14
    0x22b99c5: call   1ed92b0 <std::__1::__wrap_iter<GameCore::Definition::CommemorationType**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::CommemorationType**>, GameCore::Definition::CommemorationType*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::push_back(GameCore::Definition::CommemorationType*)::{lambda(GameCore::Definition::CommemorationType const*, GameCore::Definition::CommemorationType const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::CommemorationType**>, std::__1::__wrap_iter<GameCore::Definition::CommemorationType**>, GameCore::Definition::CommemorationType* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::push_back(GameCore::Definition::CommemorationType*)::{lambda(GameCore::Definition::CommemorationType const*, GameCore::Definition::CommemorationType const*)#1})@plt>
    0x22b99ca: mov    rdi,rbx
    0x22b99cd: mov    rsi,rax
    0x22b99d0: mov    rdx,r14
    0x22b99d3: call   1fa2fc0 <std::__1::__wrap_iter<GameCore::Definition::CommemorationType**> std::__1::vector<GameCore::Definition::CommemorationType*, std::__1::allocator<GameCore::Definition::CommemorationType*> >::emplace<GameCore::Definition::CommemorationType*&>(std::__1::__wrap_iter<GameCore::Definition::CommemorationType* const*>, GameCore::Definition::CommemorationType*&)@plt>
    0x22b99d8: add    rsp,0x8
    0x22b99dc: pop    rbx
    0x22b99dd: pop    r14
    0x22b99df: ret
    */
    throw "TODO: reconstruct 0x22b9980";
}
// XP2 pending 0x228b370
c6::quests::CommemorationEffects::iterator c6::quests::CommemorationEffects::begin() {
    /* XP2 assembly
    0x228b370: mov    rax,QWORD PTR [rdi]
    0x228b373: ret
    */
    throw "TODO: reconstruct 0x228b370";
}
// XP2 pending 0x21042e0
c6::quests::CommemorationEffects::const_iterator c6::quests::CommemorationEffects::begin() const {
    /* XP2 assembly
    0x21042e0: mov    rax,QWORD PTR [rdi]
    0x21042e3: ret
    */
    throw "TODO: reconstruct 0x21042e0";
}
// XP2 pending 0x228b380
c6::quests::CommemorationEffects::iterator c6::quests::CommemorationEffects::end() {
    /* XP2 assembly
    0x228b380: mov    rax,QWORD PTR [rdi+0x8]
    0x228b384: ret
    */
    throw "TODO: reconstruct 0x228b380";
}
// XP2 pending 0x21042f0
c6::quests::CommemorationEffects::const_iterator c6::quests::CommemorationEffects::end() const {
    /* XP2 assembly
    0x21042f0: mov    rax,QWORD PTR [rdi+0x8]
    0x21042f4: ret
    */
    throw "TODO: reconstruct 0x21042f0";
}
// XP2 pending 0x2112800
const GameCore::Definition::CommemorationType * c6::quests::CommemorationEffects::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2112800: push   rbp
    0x2112801: push   r15
    0x2112803: push   r14
    0x2112805: push   rbx
    0x2112806: push   rax
    0x2112807: mov    r15d,esi
    0x211280a: mov    rbx,QWORD PTR [rdi]
    0x211280d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2112811: xor    r14d,r14d
    0x2112814: cmp    rbx,rbp
    0x2112817: je     211283b
    0x2112819: nop    DWORD PTR [rax+0x0]
    0x2112820: mov    rdi,QWORD PTR [rbx]
    0x2112823: call   1e155f0 <GameCore::Definition::CommemorationType::GetDatabaseRowId() const@plt>
    0x2112828: cmp    eax,r15d
    0x211282b: je     2112838
    0x211282d: add    rbx,0x8
    0x2112831: cmp    rbp,rbx
    0x2112834: jne    2112820
    0x2112836: jmp    211283b
    0x2112838: mov    r14,QWORD PTR [rbx]
    0x211283b: mov    rax,r14
    0x211283e: add    rsp,0x8
    0x2112842: pop    rbx
    0x2112843: pop    r14
    0x2112845: pop    r15
    0x2112847: pop    rbp
    0x2112848: ret
    */
    throw "TODO: reconstruct 0x2112800";
}
// XP2 pending 0x21127f0
uint32_t c6::quests::CommemorationEffects::size() const {
    /* XP2 assembly
    0x21127f0: mov    rax,QWORD PTR [rdi+0x8]
    0x21127f4: sub    rax,QWORD PTR [rdi]
    0x21127f7: shr    rax,0x3
    0x21127fb: ret
    */
    throw "TODO: reconstruct 0x21127f0";
}
// XP2 pending 0x21042d0
uint32_t c6::quests::CommemorationEffects::GetCount() const {
    /* XP2 assembly
    0x21042d0: jmp    1f33ae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>::size() const@plt>
    */
    throw "TODO: reconstruct 0x21042d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>
// XP2 pending 0x22471a0
c6::quests::Manager::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22471a0: xorps  xmm0,xmm0
    0x22471a3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22471a7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22471ab: movups XMMWORD PTR [rdi],xmm0
    0x22471ae: ret
    */
    throw "TODO: reconstruct 0x22471a0";
}
// XP2 pending 0x22484d0
c6::quests::Manager::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22484d0: push   rbx
    0x22484d1: mov    rbx,rdi
    0x22484d4: call   1e72280 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::clear()@plt>
    0x22484d9: lea    rdi,[rbx+0x18]
    0x22484dd: call   1eb8310 <std::__1::__vector_base<GameCore::Definition::Quest*, std::__1::allocator<GameCore::Definition::Quest*> >::~__vector_base()@plt>
    0x22484e2: mov    rdi,rbx
    0x22484e5: pop    rbx
    0x22484e6: jmp    1eb8310 <std::__1::__vector_base<GameCore::Definition::Quest*, std::__1::allocator<GameCore::Definition::Quest*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22484d0";
}
// XP2 pending 0x22a3af0
void c6::quests::Manager::clear() {
    /* XP2 assembly
    0x22a3af0: push   r15
    0x22a3af2: push   r14
    0x22a3af4: push   rbx
    0x22a3af5: mov    r14,rdi
    0x22a3af8: mov    rbx,QWORD PTR [r14]
    0x22a3afb: mov    r15,QWORD PTR [r14+0x8]
    0x22a3aff: cmp    rbx,r15
    0x22a3b02: je     22a3b27
    0x22a3b04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3b10: mov    rdi,QWORD PTR [rbx]
    0x22a3b13: test   rdi,rdi
    0x22a3b16: je     22a3b1e
    0x22a3b18: mov    rax,QWORD PTR [rdi]
    0x22a3b1b: call   QWORD PTR [rax+0x8]
    0x22a3b1e: add    rbx,0x8
    0x22a3b22: cmp    r15,rbx
    0x22a3b25: jne    22a3b10
    0x22a3b27: mov    rax,QWORD PTR [r14]
    0x22a3b2a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a3b2e: mov    QWORD PTR [r14+0x8],rax
    0x22a3b32: mov    QWORD PTR [r14+0x20],rcx
    0x22a3b36: pop    rbx
    0x22a3b37: pop    r14
    0x22a3b39: pop    r15
    0x22a3b3b: ret
    */
    throw "TODO: reconstruct 0x22a3af0";
}
// XP2 pending 0x22f5910
void c6::quests::Manager::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f5910: push   r14
    0x22f5912: push   rbx
    0x22f5913: push   rax
    0x22f5914: mov    rbx,rdi
    0x22f5917: mov    r14d,esi
    0x22f591a: mov    rsi,r14
    0x22f591d: call   1e00640 <std::__1::vector<GameCore::Definition::Quest*, std::__1::allocator<GameCore::Definition::Quest*> >::reserve(unsigned long)@plt>
    0x22f5922: add    rbx,0x18
    0x22f5926: mov    rdi,rbx
    0x22f5929: mov    rsi,r14
    0x22f592c: add    rsp,0x8
    0x22f5930: pop    rbx
    0x22f5931: pop    r14
    0x22f5933: jmp    1e00640 <std::__1::vector<GameCore::Definition::Quest*, std::__1::allocator<GameCore::Definition::Quest*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f5910";
}
// XP2 pending 0x22f5960
void c6::quests::Manager::push_back(GameCore::Definition::Quest * value) {
    /* XP2 assembly
    0x22f5960: push   r14
    0x22f5962: push   rbx
    0x22f5963: push   rax
    0x22f5964: mov    rbx,rdi
    0x22f5967: mov    QWORD PTR [rsp],rsi
    0x22f596b: test   rsi,rsi
    0x22f596e: je     22f59b8
    0x22f5970: mov    rax,QWORD PTR [rbx+0x8]
    0x22f5974: cmp    rax,QWORD PTR [rbx+0x10]
    0x22f5978: jae    22f5988
    0x22f597a: mov    rcx,QWORD PTR [rsp]
    0x22f597e: mov    QWORD PTR [rax],rcx
    0x22f5981: add    QWORD PTR [rbx+0x8],0x8
    0x22f5986: jmp    22f5993
    0x22f5988: mov    rsi,rsp
    0x22f598b: mov    rdi,rbx
    0x22f598e: call   1eee230 <void std::__1::vector<GameCore::Definition::Quest*, std::__1::allocator<GameCore::Definition::Quest*> >::__emplace_back_slow_path<GameCore::Definition::Quest*&>(GameCore::Definition::Quest*&)@plt>
    0x22f5993: mov    rdi,QWORD PTR [rbx+0x18]
    0x22f5997: mov    rsi,QWORD PTR [rbx+0x20]
    0x22f599b: lea    rbx,[rbx+0x18]
    0x22f599f: mov    r14,rsp
    0x22f59a2: mov    rdx,r14
    0x22f59a5: call   1e8d3e0 <std::__1::__wrap_iter<GameCore::Definition::Quest**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Quest**>, GameCore::Definition::Quest*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::push_back(GameCore::Definition::Quest*)::{lambda(GameCore::Definition::Quest const*, GameCore::Definition::Quest const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Quest**>, std::__1::__wrap_iter<GameCore::Definition::Quest**>, GameCore::Definition::Quest* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::push_back(GameCore::Definition::Quest*)::{lambda(GameCore::Definition::Quest const*, GameCore::Definition::Quest const*)#1})@plt>
    0x22f59aa: mov    rdi,rbx
    0x22f59ad: mov    rsi,rax
    0x22f59b0: mov    rdx,r14
    0x22f59b3: call   1f686b0 <std::__1::__wrap_iter<GameCore::Definition::Quest**> std::__1::vector<GameCore::Definition::Quest*, std::__1::allocator<GameCore::Definition::Quest*> >::emplace<GameCore::Definition::Quest*&>(std::__1::__wrap_iter<GameCore::Definition::Quest* const*>, GameCore::Definition::Quest*&)@plt>
    0x22f59b8: add    rsp,0x8
    0x22f59bc: pop    rbx
    0x22f59bd: pop    r14
    0x22f59bf: ret
    */
    throw "TODO: reconstruct 0x22f5960";
}
// XP2 pending 0x231d820
c6::quests::Manager::iterator c6::quests::Manager::begin() {
    /* XP2 assembly
    0x231d820: mov    rax,QWORD PTR [rdi]
    0x231d823: ret
    */
    throw "TODO: reconstruct 0x231d820";
}
// XP2 pending 0x231d830
c6::quests::Manager::iterator c6::quests::Manager::end() {
    /* XP2 assembly
    0x231d830: mov    rax,QWORD PTR [rdi+0x8]
    0x231d834: ret
    */
    throw "TODO: reconstruct 0x231d830";
}
// XP2 pending 0x295cd80
const GameCore::Definition::Quest * c6::quests::Manager::At(uint32_t index) const {
    /* XP2 assembly
    0x295cd80: mov    eax,esi
    0x295cd82: mov    rcx,QWORD PTR [rdi+0x8]
    0x295cd86: sub    rcx,QWORD PTR [rdi]
    0x295cd89: sar    rcx,0x3
    0x295cd8d: cmp    rcx,rax
    0x295cd90: jbe    295cd9a
    0x295cd92: mov    rcx,QWORD PTR [rdi]
    0x295cd95: mov    rax,QWORD PTR [rcx+rax*8]
    0x295cd99: ret
    0x295cd9a: xor    eax,eax
    0x295cd9c: ret
    */
    throw "TODO: reconstruct 0x295cd80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>
// XP2 pending 0x26a8430
c6::quests::Manager::~IndexList() {
    /* XP2 assembly
    0x26a8430: push   rbx
    0x26a8431: mov    rbx,rdi
    0x26a8434: mov    rdi,QWORD PTR [rbx+0x18]
    0x26a8438: mov    QWORD PTR [rbx+0x18],0x0
    0x26a8440: test   rdi,rdi
    0x26a8443: je     26a844b
    0x26a8445: mov    rax,QWORD PTR [rdi]
    0x26a8448: call   QWORD PTR [rax+0x8]
    0x26a844b: mov    rdi,rbx
    0x26a844e: pop    rbx
    0x26a844f: jmp    1e9ea20 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x26a8430";
}
// XP2 pending 0x26a8410
c6::quests::Manager::IndexList() {
    /* XP2 assembly
    0x26a8410: push   rbx
    0x26a8411: mov    rbx,rdi
    0x26a8414: call   1e8c5e0 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26a8419: mov    QWORD PTR [rbx+0x18],0x0
    0x26a8421: pop    rbx
    0x26a8422: ret
    */
    throw "TODO: reconstruct 0x26a8410";
}
// XP2 pending 0x26a8bf0
void c6::quests::Manager::Reset() {
    /* XP2 assembly
    0x26a8bf0: jmp    1e62610 <std::__1::enable_if<((!std::is_arithmetic<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > >::value)&&(!std::is_same<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, FixedPointT<8u> >::value))&&std::is_class<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > >::value, void>::type GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::DoReset<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > >()@plt>
    */
    throw "TODO: reconstruct 0x26a8bf0";
}
// XP2 pending 0x26a8c00
const Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> > & c6::quests::Manager::get() const {
    /* XP2 assembly
    0x26a8c00: mov    rax,rdi
    0x26a8c03: ret
    */
    throw "TODO: reconstruct 0x26a8c00";
}
// XP2 pending 0x26a8bc0
Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> > & c6::quests::Manager::edit() {
    /* XP2 assembly
    0x26a8bc0: mov    rax,rdi
    0x26a8bc3: ret
    */
    throw "TODO: reconstruct 0x26a8bc0";
}
// XP2 pending 0x26a8240
const std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > & c6::quests::Manager::operator[](int i) const {
    /* XP2 assembly
    0x26a8240: push   rbp
    0x26a8241: push   rbx
    0x26a8242: push   rax
    0x26a8243: mov    ebp,esi
    0x26a8245: mov    rbx,rdi
    0x26a8248: test   ebp,ebp
    0x26a824a: js     26a8269
    0x26a824c: mov    rdi,rbx
    0x26a824f: call   1faa170 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26a8254: cmp    eax,ebp
    0x26a8256: jle    26a8269
    0x26a8258: movsxd rsi,ebp
    0x26a825b: mov    rdi,rbx
    0x26a825e: add    rsp,0x8
    0x26a8262: pop    rbx
    0x26a8263: pop    rbp
    0x26a8264: jmp    1e64200 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26a8269: add    rbx,0x18
    0x26a826d: mov    rax,rbx
    0x26a8270: add    rsp,0x8
    0x26a8274: pop    rbx
    0x26a8275: pop    rbp
    0x26a8276: ret
    */
    throw "TODO: reconstruct 0x26a8240";
}
// XP2 pending 0x26a8320
std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > & c6::quests::Manager::operator[](int i) {
    /* XP2 assembly
    0x26a8320: push   rbp
    0x26a8321: push   rbx
    0x26a8322: push   rax
    0x26a8323: mov    ebp,esi
    0x26a8325: mov    rbx,rdi
    0x26a8328: test   ebp,ebp
    0x26a832a: js     26a8349
    0x26a832c: mov    rdi,rbx
    0x26a832f: call   1faa170 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26a8334: cmp    eax,ebp
    0x26a8336: jle    26a8349
    0x26a8338: movsxd rsi,ebp
    0x26a833b: mov    rdi,rbx
    0x26a833e: add    rsp,0x8
    0x26a8342: pop    rbx
    0x26a8343: pop    rbp
    0x26a8344: jmp    1f3a670 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26a8349: add    rbx,0x18
    0x26a834d: mov    rax,rbx
    0x26a8350: add    rsp,0x8
    0x26a8354: pop    rbx
    0x26a8355: pop    rbp
    0x26a8356: ret
    */
    throw "TODO: reconstruct 0x26a8320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Quests
// XP2 pending 0x2b341c0
c6::quests::PlayerQuests::~PlayerQuests() {
    /* XP2 assembly
    0x2b341c0: push   rbx
    0x2b341c1: mov    rbx,rdi
    0x2b341c4: lea    rdi,[rbx+0x98]
    0x2b341cb: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b341d0: mov    rdi,rbx
    0x2b341d3: pop    rbx
    0x2b341d4: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x2b341c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::BaseQuest
// XP2 pending 0x2c94c80
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c94c80: push   r15
    0x2c94c82: push   r14
    0x2c94c84: push   rbx
    0x2c94c85: mov    r15,rdi
    0x2c94c88: mov    rax,QWORD PTR [rip+0xe8a5b9]        # 3b1f248 <vtable for GameCore::Quests::Logic::BaseQuest+0x2e2b8>
    0x2c94c8f: add    rax,0x10
    0x2c94c93: mov    QWORD PTR [r15],rax
    0x2c94c96: lea    r14,[r15+0x8]
    0x2c94c9a: mov    rdi,r14
    0x2c94c9d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c94ca2: lea    rbx,[r15+0x18]
    0x2c94ca6: mov    rdi,rbx
    0x2c94ca9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c94cae: mov    rdi,rbx
    0x2c94cb1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c94cb6: mov    rdi,r14
    0x2c94cb9: pop    rbx
    0x2c94cba: pop    r14
    0x2c94cbc: pop    r15
    0x2c94cbe: jmp    1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c94cc3: mov    rbx,rax
    0x2c94cc6: add    r15,0x18
    0x2c94cca: mov    rdi,r15
    0x2c94ccd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c94cd2: mov    rdi,r14
    0x2c94cd5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c94cda: mov    rdi,rbx
    0x2c94cdd: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c94c80";
}
// XP2 pending 0x2c94cf0
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c94cf0: ud2
    */
    throw "TODO: reconstruct 0x2c94cf0";
}
// XP2 pending 0x2c94d50
void c6::quests::Manager::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c94d50: push   r15
    0x2c94d52: push   r14
    0x2c94d54: push   rbx
    0x2c94d55: sub    rsp,0x80
    0x2c94d5c: mov    r14,rdx
    0x2c94d5f: mov    rbx,rdi
    0x2c94d62: lea    rsi,[rip+0x167fe9]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c94d69: mov    rdi,r14
    0x2c94d6c: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c94d71: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c94d76: mov    r15,rax
    0x2c94d79: mov    rax,QWORD PTR [rbx]
    0x2c94d7c: mov    rdi,rbx
    0x2c94d7f: call   QWORD PTR [rax+0x10]
    0x2c94d82: mov    rdi,rax
    0x2c94d85: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c94d8a: mov    rdi,r15
    0x2c94d8d: mov    esi,eax
    0x2c94d8f: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c94d94: test   rax,rax
    0x2c94d97: je     2c94dca
    0x2c94d99: mov    rdi,rax
    0x2c94d9c: call   1f59b70 <GameCore::Definition::Quest::GetName() const@plt>
    0x2c94da1: mov    rbx,rsp
    0x2c94da4: mov    rdi,rbx
    0x2c94da7: mov    rsi,rax
    0x2c94daa: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c94daf: mov    rdi,rbx
    0x2c94db2: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c94db7: mov    rdi,r14
    0x2c94dba: mov    rsi,rax
    0x2c94dbd: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c94dc2: mov    rdi,rsp
    0x2c94dc5: call   1e2f960 <Localization::String::~String()@plt>
    0x2c94dca: add    rsp,0x80
    0x2c94dd1: pop    rbx
    0x2c94dd2: pop    r14
    0x2c94dd4: pop    r15
    0x2c94dd6: ret
    0x2c94dd7: mov    rbx,rax
    0x2c94dda: mov    rdi,rsp
    0x2c94ddd: call   1e2f960 <Localization::String::~String()@plt>
    0x2c94de2: mov    rdi,rbx
    0x2c94de5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c94d50";
}
// XP2 pending 0x2c94df0
void c6::quests::Manager::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c94df0: push   r15
    0x2c94df2: push   r14
    0x2c94df4: push   rbx
    0x2c94df5: sub    rsp,0x80
    0x2c94dfc: mov    r14,rdx
    0x2c94dff: mov    rbx,rdi
    0x2c94e02: lea    rsi,[rip+0x167f49]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c94e09: mov    rdi,r14
    0x2c94e0c: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c94e11: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c94e16: mov    r15,rax
    0x2c94e19: mov    rax,QWORD PTR [rbx]
    0x2c94e1c: mov    rdi,rbx
    0x2c94e1f: call   QWORD PTR [rax+0x10]
    0x2c94e22: mov    rdi,rax
    0x2c94e25: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c94e2a: mov    rdi,r15
    0x2c94e2d: mov    esi,eax
    0x2c94e2f: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c94e34: test   rax,rax
    0x2c94e37: je     2c94e6a
    0x2c94e39: mov    rdi,rax
    0x2c94e3c: call   1e29600 <GameCore::Definition::Quest::GetDescription() const@plt>
    0x2c94e41: mov    rbx,rsp
    0x2c94e44: mov    rdi,rbx
    0x2c94e47: mov    rsi,rax
    0x2c94e4a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c94e4f: mov    rdi,rbx
    0x2c94e52: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c94e57: mov    rdi,r14
    0x2c94e5a: mov    rsi,rax
    0x2c94e5d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c94e62: mov    rdi,rsp
    0x2c94e65: call   1e2f960 <Localization::String::~String()@plt>
    0x2c94e6a: add    rsp,0x80
    0x2c94e71: pop    rbx
    0x2c94e72: pop    r14
    0x2c94e74: pop    r15
    0x2c94e76: ret
    0x2c94e77: mov    rbx,rax
    0x2c94e7a: mov    rdi,rsp
    0x2c94e7d: call   1e2f960 <Localization::String::~String()@plt>
    0x2c94e82: mov    rdi,rbx
    0x2c94e85: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c94df0";
}
// XP2 pending 0x2c94e90
void c6::quests::Manager::GetReward(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c94e90: push   r15
    0x2c94e92: push   r14
    0x2c94e94: push   rbx
    0x2c94e95: sub    rsp,0x80
    0x2c94e9c: mov    r14,rdx
    0x2c94e9f: mov    rbx,rdi
    0x2c94ea2: lea    rsi,[rip+0x167ea9]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c94ea9: mov    rdi,r14
    0x2c94eac: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c94eb1: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c94eb6: mov    r15,rax
    0x2c94eb9: mov    rax,QWORD PTR [rbx]
    0x2c94ebc: mov    rdi,rbx
    0x2c94ebf: call   QWORD PTR [rax+0x10]
    0x2c94ec2: mov    rdi,rax
    0x2c94ec5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c94eca: mov    rdi,r15
    0x2c94ecd: mov    esi,eax
    0x2c94ecf: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c94ed4: mov    rbx,rax
    0x2c94ed7: test   rbx,rbx
    0x2c94eda: je     2c94f4f
    0x2c94edc: mov    rdi,rbx
    0x2c94edf: call   1f658a0 <GameCore::Definition::Quest::GetInstanceReward() const@plt>
    0x2c94ee4: mov    rdi,rbx
    0x2c94ee7: test   rax,rax
    0x2c94eea: je     2c94f21
    0x2c94eec: call   1f658a0 <GameCore::Definition::Quest::GetInstanceReward() const@plt>
    0x2c94ef1: mov    rbx,rsp
    0x2c94ef4: mov    rdi,rbx
    0x2c94ef7: mov    rsi,rax
    0x2c94efa: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c94eff: mov    esi,0x1
    0x2c94f04: mov    rdi,rbx
    0x2c94f07: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2c94f0c: mov    rdi,rsp
    0x2c94f0f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c94f14: mov    rdi,r14
    0x2c94f17: mov    rsi,rax
    0x2c94f1a: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c94f1f: jmp    2c94f47
    0x2c94f21: call   1f7a740 <GameCore::Definition::Quest::GetReward() const@plt>
    0x2c94f26: mov    rbx,rsp
    0x2c94f29: mov    rdi,rbx
    0x2c94f2c: mov    rsi,rax
    0x2c94f2f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c94f34: mov    rdi,rbx
    0x2c94f37: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c94f3c: mov    rdi,r14
    0x2c94f3f: mov    rsi,rax
    0x2c94f42: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c94f47: mov    rdi,rsp
    0x2c94f4a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c94f4f: add    rsp,0x80
    0x2c94f56: pop    rbx
    0x2c94f57: pop    r14
    0x2c94f59: pop    r15
    0x2c94f5b: ret
    0x2c94f5c: jmp    2c94f5e
    0x2c94f5e: mov    rbx,rax
    0x2c94f61: mov    rdi,rsp
    0x2c94f64: call   1e2f960 <Localization::String::~String()@plt>
    0x2c94f69: mov    rdi,rbx
    0x2c94f6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c94e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::ClearBarbarianCamp
// XP2 pending 0x26ab1e0
c6::quests::Manager::Manager() {
    /* XP2 assembly
    0x26ab1e0: push   r14
    0x26ab1e2: push   rbx
    0x26ab1e3: push   rax
    0x26ab1e4: mov    rbx,rdi
    0x26ab1e7: call   1e17530 <GameCore::Quests::Logic::BaseQuest::BaseQuest()@plt>
    0x26ab1ec: mov    rax,QWORD PTR [rip+0x14610bd]        # 3b0c2b0 <vtable for GameCore::Quests::Logic::ClearBarbarianCamp+0x1b0b0>
    0x26ab1f3: add    rax,0x10
    0x26ab1f7: mov    QWORD PTR [rbx],rax
    0x26ab1fa: lea    rdi,[rbx+0x28]
    0x26ab1fe: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x26ab203: add    rsp,0x8
    0x26ab207: pop    rbx
    0x26ab208: pop    r14
    0x26ab20a: ret
    0x26ab20b: mov    r14,rax
    0x26ab20e: mov    rdi,rbx
    0x26ab211: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x26ab216: mov    rdi,r14
    0x26ab219: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26ab1e0";
}
// XP2 pending 0x2c95dd0
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c95dd0: push   r15
    0x2c95dd2: push   r14
    0x2c95dd4: push   rbx
    0x2c95dd5: mov    rbx,rdi
    0x2c95dd8: mov    rax,QWORD PTR [rip+0xe764d1]        # 3b0c2b0 <vtable for GameCore::Quests::Logic::ClearBarbarianCamp+0x1b0b0>
    0x2c95ddf: add    rax,0x10
    0x2c95de3: mov    QWORD PTR [rbx],rax
    0x2c95de6: lea    r14,[rbx+0x28]
    0x2c95dea: mov    rdi,r14
    0x2c95ded: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c95df2: mov    rdi,r14
    0x2c95df5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c95dfa: mov    rdi,rbx
    0x2c95dfd: pop    rbx
    0x2c95dfe: pop    r14
    0x2c95e00: pop    r15
    0x2c95e02: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c95e07: mov    r15,rax
    0x2c95e0a: mov    rdi,r14
    0x2c95e0d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c95e12: mov    rdi,rbx
    0x2c95e15: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c95e1a: mov    rdi,r15
    0x2c95e1d: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c95dd0";
}
// XP2 pending 0x2c95e30
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c95e30: push   rbx
    0x2c95e31: mov    rbx,rdi
    0x2c95e34: call   1f2bc70 <GameCore::Quests::Logic::ClearBarbarianCamp::~ClearBarbarianCamp()@plt>
    0x2c95e39: mov    rdi,rbx
    0x2c95e3c: pop    rbx
    0x2c95e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2c95e30";
}
// XP2 pending 0x2c96350
const char * c6::quests::Manager::GetTypeName() const {
    /* XP2 assembly
    0x2c96350: lea    rax,[rip+0x26d05b]        # 2f033b2 <typeinfo name for GameCore::Quests::Manager+0xf2>
    0x2c96357: ret
    */
    throw "TODO: reconstruct 0x2c96350";
}
// XP2 pending 0x2c96360
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c96360: ret
    */
    throw "TODO: reconstruct 0x2c96360";
}
// XP2 pending 0x2c96370
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c96370: ret
    */
    throw "TODO: reconstruct 0x2c96370";
}
// XP2 pending 0x2c96020
bool c6::quests::Manager::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    /* XP2 assembly
    0x2c96020: jmp    1e19f80 <GameCore::Quests::Logic::ClearBarbarianCamp::IsAnyCampNearClient(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c96020";
}
// XP2 pending 0x2c960f0
void c6::quests::Manager::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) {
    /* XP2 assembly
    0x2c960f0: ret
    */
    throw "TODO: reconstruct 0x2c960f0";
}
// XP2 pending 0x2c96100
void c6::quests::Manager::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c96100: push   rbx
    0x2c96101: mov    rbx,rsi
    0x2c96104: mov    edi,DWORD PTR [rbx+0x8]
    0x2c96107: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2c9610c: mov    rdi,rax
    0x2c9610f: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c96114: mov    esi,DWORD PTR [rbx+0x4]
    0x2c96117: mov    rdi,rax
    0x2c9611a: pop    rbx
    0x2c9611b: jmp    1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2c96100";
}
// XP2 pending 0x2c96120
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c96120: ret
    */
    throw "TODO: reconstruct 0x2c96120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::ConvertCapitalToReligion
// XP2 pending 0x26ab160
c6::quests::Manager::Manager() {
    /* XP2 assembly
    0x26ab160: push   r14
    0x26ab162: push   rbx
    0x26ab163: push   rax
    0x26ab164: mov    rbx,rdi
    0x26ab167: call   1e17530 <GameCore::Quests::Logic::BaseQuest::BaseQuest()@plt>
    0x26ab16c: mov    rax,QWORD PTR [rip+0x1476495]        # 3b21608 <vtable for GameCore::Quests::Logic::ConvertCapitalToReligion+0x30268>
    0x26ab173: add    rax,0x10
    0x26ab177: mov    QWORD PTR [rbx],rax
    0x26ab17a: lea    rdi,[rbx+0x28]
    0x26ab17e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x26ab183: add    rsp,0x8
    0x26ab187: pop    rbx
    0x26ab188: pop    r14
    0x26ab18a: ret
    0x26ab18b: mov    r14,rax
    0x26ab18e: mov    rdi,rbx
    0x26ab191: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x26ab196: mov    rdi,r14
    0x26ab199: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26ab160";
}
// XP2 pending 0x2c964a0
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c964a0: push   r15
    0x2c964a2: push   r14
    0x2c964a4: push   rbx
    0x2c964a5: mov    rbx,rdi
    0x2c964a8: mov    rax,QWORD PTR [rip+0xe8b159]        # 3b21608 <vtable for GameCore::Quests::Logic::ConvertCapitalToReligion+0x30268>
    0x2c964af: add    rax,0x10
    0x2c964b3: mov    QWORD PTR [rbx],rax
    0x2c964b6: lea    r14,[rbx+0x28]
    0x2c964ba: mov    rdi,r14
    0x2c964bd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c964c2: mov    rdi,r14
    0x2c964c5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c964ca: mov    rdi,rbx
    0x2c964cd: pop    rbx
    0x2c964ce: pop    r14
    0x2c964d0: pop    r15
    0x2c964d2: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c964d7: mov    r15,rax
    0x2c964da: mov    rdi,r14
    0x2c964dd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c964e2: mov    rdi,rbx
    0x2c964e5: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c964ea: mov    rdi,r15
    0x2c964ed: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c964a0";
}
// XP2 pending 0x2c96500
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c96500: push   rbx
    0x2c96501: mov    rbx,rdi
    0x2c96504: call   1eb3ed0 <GameCore::Quests::Logic::ConvertCapitalToReligion::~ConvertCapitalToReligion()@plt>
    0x2c96509: mov    rdi,rbx
    0x2c9650c: pop    rbx
    0x2c9650d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2c96500";
}
// XP2 pending 0x2c96810
const char * c6::quests::Manager::GetTypeName() const {
    /* XP2 assembly
    0x2c96810: lea    rax,[rip+0x26cb62]        # 2f03379 <typeinfo name for GameCore::Quests::Manager+0xb9>
    0x2c96817: ret
    */
    throw "TODO: reconstruct 0x2c96810";
}
// XP2 pending 0x2c96520
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c96520: push   r14
    0x2c96522: push   rbx
    0x2c96523: push   rax
    0x2c96524: mov    r14,rdx
    0x2c96527: mov    rbx,rsi
    0x2c9652a: mov    DWORD PTR [rsp+0x4],0x1
    0x2c96532: lea    rsi,[rsp+0x4]
    0x2c96537: mov    rdi,rbx
    0x2c9653a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c9653f: lea    rsi,[r14+0x1c]
    0x2c96543: mov    rdi,rbx
    0x2c96546: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c9654b: add    rsp,0x8
    0x2c9654f: pop    rbx
    0x2c96550: pop    r14
    0x2c96552: ret
    */
    throw "TODO: reconstruct 0x2c96520";
}
// XP2 pending 0x2c96560
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c96560: push   r14
    0x2c96562: push   rbx
    0x2c96563: push   rax
    0x2c96564: mov    r14,rdx
    0x2c96567: mov    rbx,rsi
    0x2c9656a: lea    rsi,[rsp+0x4]
    0x2c9656f: mov    rdi,rbx
    0x2c96572: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c96577: lea    rsi,[r14+0x1c]
    0x2c9657b: mov    rdi,rbx
    0x2c9657e: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c96583: add    rsp,0x8
    0x2c96587: pop    rbx
    0x2c96588: pop    r14
    0x2c9658a: ret
    */
    throw "TODO: reconstruct 0x2c96560";
}
// XP2 pending 0x2c967a0
void c6::quests::Manager::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c967a0: push   rbx
    0x2c967a1: mov    rbx,rsi
    0x2c967a4: mov    edi,DWORD PTR [rbx+0x8]
    0x2c967a7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c967ac: mov    rdi,rax
    0x2c967af: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c967b4: mov    esi,DWORD PTR [rbx+0x4]
    0x2c967b7: mov    rdi,rax
    0x2c967ba: pop    rbx
    0x2c967bb: jmp    1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2c967a0";
}
// XP2 pending 0x2c967c0
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c967c0: ret
    */
    throw "TODO: reconstruct 0x2c967c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::RecruitGreatPersonClass
// XP2 pending 0x26ab3a0
c6::quests::Manager::Manager() {
    /* XP2 assembly
    0x26ab3a0: push   r14
    0x26ab3a2: push   rbx
    0x26ab3a3: push   rax
    0x26ab3a4: mov    rbx,rdi
    0x26ab3a7: call   1e17530 <GameCore::Quests::Logic::BaseQuest::BaseQuest()@plt>
    0x26ab3ac: mov    rax,QWORD PTR [rip+0x14718fd]        # 3b1ccb0 <vtable for GameCore::Quests::Logic::RecruitGreatPersonClass+0x2b7f0>
    0x26ab3b3: add    rax,0x10
    0x26ab3b7: mov    QWORD PTR [rbx],rax
    0x26ab3ba: lea    rdi,[rbx+0x28]
    0x26ab3be: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x26ab3c3: add    rsp,0x8
    0x26ab3c7: pop    rbx
    0x26ab3c8: pop    r14
    0x26ab3ca: ret
    0x26ab3cb: mov    r14,rax
    0x26ab3ce: mov    rdi,rbx
    0x26ab3d1: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x26ab3d6: mov    rdi,r14
    0x26ab3d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26ab3a0";
}
// XP2 pending 0x2c96940
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c96940: push   r15
    0x2c96942: push   r14
    0x2c96944: push   rbx
    0x2c96945: mov    rbx,rdi
    0x2c96948: mov    rax,QWORD PTR [rip+0xe86361]        # 3b1ccb0 <vtable for GameCore::Quests::Logic::RecruitGreatPersonClass+0x2b7f0>
    0x2c9694f: add    rax,0x10
    0x2c96953: mov    QWORD PTR [rbx],rax
    0x2c96956: lea    r14,[rbx+0x28]
    0x2c9695a: mov    rdi,r14
    0x2c9695d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c96962: mov    rdi,r14
    0x2c96965: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9696a: mov    rdi,rbx
    0x2c9696d: pop    rbx
    0x2c9696e: pop    r14
    0x2c96970: pop    r15
    0x2c96972: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c96977: mov    r15,rax
    0x2c9697a: mov    rdi,r14
    0x2c9697d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c96982: mov    rdi,rbx
    0x2c96985: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c9698a: mov    rdi,r15
    0x2c9698d: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c96940";
}
// XP2 pending 0x2c969a0
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c969a0: push   rbx
    0x2c969a1: mov    rbx,rdi
    0x2c969a4: call   1e7c610 <GameCore::Quests::Logic::RecruitGreatPersonClass::~RecruitGreatPersonClass()@plt>
    0x2c969a9: mov    rdi,rbx
    0x2c969ac: pop    rbx
    0x2c969ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2c969a0";
}
// XP2 pending 0x2c97060
const char * c6::quests::Manager::GetTypeName() const {
    /* XP2 assembly
    0x2c97060: lea    rax,[rip+0x26c3c8]        # 2f0342f <typeinfo name for GameCore::Quests::Manager+0x16f>
    0x2c97067: ret
    */
    throw "TODO: reconstruct 0x2c97060";
}
// XP2 pending 0x2c96a50
void c6::quests::Manager::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c96a50: push   r15
    0x2c96a52: push   r14
    0x2c96a54: push   r12
    0x2c96a56: push   rbx
    0x2c96a57: sub    rsp,0x88
    0x2c96a5e: mov    r14,rdx
    0x2c96a61: mov    r15,rsi
    0x2c96a64: mov    rbx,rdi
    0x2c96a67: lea    rsi,[rip+0x1662e4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c96a6e: mov    rdi,r14
    0x2c96a71: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c96a76: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c96a7b: mov    r12,rax
    0x2c96a7e: mov    rdi,rbx
    0x2c96a81: call   1f60810 <GameCore::Quests::Logic::RecruitGreatPersonClass::GetTypeName() const@plt>
    0x2c96a86: mov    rdi,rax
    0x2c96a89: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c96a8e: mov    rdi,r12
    0x2c96a91: mov    esi,eax
    0x2c96a93: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c96a98: mov    rbx,rax
    0x2c96a9b: test   rbx,rbx
    0x2c96a9e: je     2c96b0f
    0x2c96aa0: mov    rdi,rbx
    0x2c96aa3: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c96aa8: test   rax,rax
    0x2c96aab: je     2c96b0f
    0x2c96aad: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c96ab2: mov    esi,DWORD PTR [r15+0x1c]
    0x2c96ab6: mov    rdi,rax
    0x2c96ab9: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x2c96abe: mov    r15,rax
    0x2c96ac1: test   r15,r15
    0x2c96ac4: je     2c96b0f
    0x2c96ac6: mov    rdi,rbx
    0x2c96ac9: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c96ace: lea    rdi,[rsp+0x8]
    0x2c96ad3: mov    rsi,rax
    0x2c96ad6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c96adb: mov    rdi,r15
    0x2c96ade: call   1e88200 <GameCore::Definition::GreatPersonClass::GetName() const@plt>
    0x2c96ae3: lea    rdi,[rsp+0x8]
    0x2c96ae8: mov    rsi,rax
    0x2c96aeb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c96af0: lea    rdi,[rsp+0x8]
    0x2c96af5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c96afa: mov    rdi,r14
    0x2c96afd: mov    rsi,rax
    0x2c96b00: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c96b05: lea    rdi,[rsp+0x8]
    0x2c96b0a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c96b0f: add    rsp,0x88
    0x2c96b16: pop    rbx
    0x2c96b17: pop    r12
    0x2c96b19: pop    r14
    0x2c96b1b: pop    r15
    0x2c96b1d: ret
    0x2c96b1e: mov    rbx,rax
    0x2c96b21: lea    rdi,[rsp+0x8]
    0x2c96b26: call   1e2f960 <Localization::String::~String()@plt>
    0x2c96b2b: mov    rdi,rbx
    0x2c96b2e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c96a50";
}
// XP2 pending 0x2c96b40
void c6::quests::Manager::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c96b40: push   r15
    0x2c96b42: push   r14
    0x2c96b44: push   r12
    0x2c96b46: push   rbx
    0x2c96b47: sub    rsp,0x88
    0x2c96b4e: mov    r14,rdx
    0x2c96b51: mov    r15,rsi
    0x2c96b54: mov    rbx,rdi
    0x2c96b57: lea    rsi,[rip+0x1661f4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c96b5e: mov    rdi,r14
    0x2c96b61: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c96b66: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c96b6b: mov    r12,rax
    0x2c96b6e: mov    rdi,rbx
    0x2c96b71: call   1f60810 <GameCore::Quests::Logic::RecruitGreatPersonClass::GetTypeName() const@plt>
    0x2c96b76: mov    rdi,rax
    0x2c96b79: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c96b7e: mov    rdi,r12
    0x2c96b81: mov    esi,eax
    0x2c96b83: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c96b88: mov    rbx,rax
    0x2c96b8b: test   rbx,rbx
    0x2c96b8e: je     2c96c18
    0x2c96b94: mov    rdi,rbx
    0x2c96b97: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c96b9c: test   rax,rax
    0x2c96b9f: je     2c96c18
    0x2c96ba1: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c96ba6: mov    esi,DWORD PTR [r15+0x1c]
    0x2c96baa: mov    rdi,rax
    0x2c96bad: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x2c96bb2: mov    r15,rax
    0x2c96bb5: test   r15,r15
    0x2c96bb8: je     2c96c18
    0x2c96bba: mov    rdi,rbx
    0x2c96bbd: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c96bc2: lea    rdi,[rsp+0x8]
    0x2c96bc7: mov    rsi,rax
    0x2c96bca: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c96bcf: mov    rdi,r15
    0x2c96bd2: call   1fa6cf0 <GameCore::Definition::GreatPersonClass::GetIconString() const@plt>
    0x2c96bd7: lea    rdi,[rsp+0x8]
    0x2c96bdc: mov    rsi,rax
    0x2c96bdf: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c96be4: mov    rdi,r15
    0x2c96be7: call   1e88200 <GameCore::Definition::GreatPersonClass::GetName() const@plt>
    0x2c96bec: lea    rdi,[rsp+0x8]
    0x2c96bf1: mov    rsi,rax
    0x2c96bf4: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c96bf9: lea    rdi,[rsp+0x8]
    0x2c96bfe: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c96c03: mov    rdi,r14
    0x2c96c06: mov    rsi,rax
    0x2c96c09: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c96c0e: lea    rdi,[rsp+0x8]
    0x2c96c13: call   1e2f960 <Localization::String::~String()@plt>
    0x2c96c18: add    rsp,0x88
    0x2c96c1f: pop    rbx
    0x2c96c20: pop    r12
    0x2c96c22: pop    r14
    0x2c96c24: pop    r15
    0x2c96c26: ret
    0x2c96c27: mov    rbx,rax
    0x2c96c2a: lea    rdi,[rsp+0x8]
    0x2c96c2f: call   1e2f960 <Localization::String::~String()@plt>
    0x2c96c34: mov    rdi,rbx
    0x2c96c37: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c96b40";
}
// XP2 pending 0x2c969c0
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c969c0: push   rbp
    0x2c969c1: push   r14
    0x2c969c3: push   rbx
    0x2c969c4: sub    rsp,0x10
    0x2c969c8: mov    r14,rdx
    0x2c969cb: mov    rbx,rsi
    0x2c969ce: mov    DWORD PTR [rsp+0xc],0x1
    0x2c969d6: lea    rsi,[rsp+0xc]
    0x2c969db: mov    rdi,rbx
    0x2c969de: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c969e3: mov    ebp,DWORD PTR [r14+0x1c]
    0x2c969e7: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c969ec: mov    rdi,rbx
    0x2c969ef: mov    esi,ebp
    0x2c969f1: mov    rdx,rax
    0x2c969f4: call   1f4ff40 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x2c969f9: add    rsp,0x10
    0x2c969fd: pop    rbx
    0x2c969fe: pop    r14
    0x2c96a00: pop    rbp
    0x2c96a01: ret
    */
    throw "TODO: reconstruct 0x2c969c0";
}
// XP2 pending 0x2c96a10
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c96a10: push   r14
    0x2c96a12: push   rbx
    0x2c96a13: push   rax
    0x2c96a14: mov    r14,rdx
    0x2c96a17: mov    rbx,rsi
    0x2c96a1a: lea    rsi,[rsp+0x4]
    0x2c96a1f: mov    rdi,rbx
    0x2c96a22: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c96a27: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c96a2c: mov    rdi,rbx
    0x2c96a2f: mov    rsi,rax
    0x2c96a32: call   1f551e0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x2c96a37: mov    DWORD PTR [r14+0x1c],eax
    0x2c96a3b: add    rsp,0x8
    0x2c96a3f: pop    rbx
    0x2c96a40: pop    r14
    0x2c96a42: ret
    */
    throw "TODO: reconstruct 0x2c96a10";
}
// XP2 pending 0x2c96dc0
bool c6::quests::Manager::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    /* XP2 assembly
    0x2c96dc0: mov    esi,edx
    0x2c96dc2: jmp    1f7ce60 <GameCore::Quests::Logic::RecruitGreatPersonClass::IsAnyClassValid(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c96dc0";
}
// XP2 pending 0x2c96f70
void c6::quests::Manager::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c96f70: push   rbx
    0x2c96f71: mov    rbx,rsi
    0x2c96f74: mov    edi,DWORD PTR [rbx+0x8]
    0x2c96f77: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c96f7c: mov    rdi,rax
    0x2c96f7f: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c96f84: mov    esi,DWORD PTR [rbx+0x4]
    0x2c96f87: mov    rdi,rax
    0x2c96f8a: pop    rbx
    0x2c96f8b: jmp    1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2c96f70";
}
// XP2 pending 0x2c96f90
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c96f90: ret
    */
    throw "TODO: reconstruct 0x2c96f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::SendTradeRoute
// XP2 pending 0x26ab1a0
c6::quests::Manager::Manager() {
    /* XP2 assembly
    0x26ab1a0: push   r14
    0x26ab1a2: push   rbx
    0x26ab1a3: push   rax
    0x26ab1a4: mov    rbx,rdi
    0x26ab1a7: call   1e17530 <GameCore::Quests::Logic::BaseQuest::BaseQuest()@plt>
    0x26ab1ac: mov    rax,QWORD PTR [rip+0x1464e95]        # 3b10048 <vtable for GameCore::Quests::Logic::SendTradeRoute+0x1ea68>
    0x26ab1b3: add    rax,0x10
    0x26ab1b7: mov    QWORD PTR [rbx],rax
    0x26ab1ba: lea    rdi,[rbx+0x28]
    0x26ab1be: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x26ab1c3: add    rsp,0x8
    0x26ab1c7: pop    rbx
    0x26ab1c8: pop    r14
    0x26ab1ca: ret
    0x26ab1cb: mov    r14,rax
    0x26ab1ce: mov    rdi,rbx
    0x26ab1d1: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x26ab1d6: mov    rdi,r14
    0x26ab1d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26ab1a0";
}
// XP2 pending 0x2c97820
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c97820: push   r15
    0x2c97822: push   r14
    0x2c97824: push   rbx
    0x2c97825: mov    rbx,rdi
    0x2c97828: mov    rax,QWORD PTR [rip+0xe78819]        # 3b10048 <vtable for GameCore::Quests::Logic::SendTradeRoute+0x1ea68>
    0x2c9782f: add    rax,0x10
    0x2c97833: mov    QWORD PTR [rbx],rax
    0x2c97836: lea    r14,[rbx+0x28]
    0x2c9783a: mov    rdi,r14
    0x2c9783d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c97842: mov    rdi,r14
    0x2c97845: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9784a: mov    rdi,rbx
    0x2c9784d: pop    rbx
    0x2c9784e: pop    r14
    0x2c97850: pop    r15
    0x2c97852: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c97857: mov    r15,rax
    0x2c9785a: mov    rdi,r14
    0x2c9785d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c97862: mov    rdi,rbx
    0x2c97865: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c9786a: mov    rdi,r15
    0x2c9786d: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c97820";
}
// XP2 pending 0x2c97880
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c97880: push   rbx
    0x2c97881: mov    rbx,rdi
    0x2c97884: call   1ea4680 <GameCore::Quests::Logic::SendTradeRoute::~SendTradeRoute()@plt>
    0x2c97889: mov    rdi,rbx
    0x2c9788c: pop    rbx
    0x2c9788d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2c97880";
}
// XP2 pending 0x2c97ae0
const char * c6::quests::Manager::GetTypeName() const {
    /* XP2 assembly
    0x2c97ae0: lea    rax,[rip+0x26b8b4]        # 2f0339b <typeinfo name for GameCore::Quests::Manager+0xdb>
    0x2c97ae7: ret
    */
    throw "TODO: reconstruct 0x2c97ae0";
}
// XP2 pending 0x2c97af0
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c97af0: ret
    */
    throw "TODO: reconstruct 0x2c97af0";
}
// XP2 pending 0x2c97b00
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c97b00: ret
    */
    throw "TODO: reconstruct 0x2c97b00";
}
// XP2 pending 0x2c97a60
void c6::quests::Manager::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) {
    /* XP2 assembly
    0x2c97a60: ret
    */
    throw "TODO: reconstruct 0x2c97a60";
}
// XP2 pending 0x2c97a90
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c97a90: ret
    */
    throw "TODO: reconstruct 0x2c97a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::TrainUnitType
// XP2 pending 0x2c97c30
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c97c30: push   r15
    0x2c97c32: push   r14
    0x2c97c34: push   r12
    0x2c97c36: push   rbx
    0x2c97c37: push   rax
    0x2c97c38: mov    r12,rdi
    0x2c97c3b: mov    rax,QWORD PTR [rip+0xe6ec1e]        # 3b06860 <vtable for GameCore::Quests::Logic::TrainUnitType+0x15160>
    0x2c97c42: add    rax,0x10
    0x2c97c46: mov    QWORD PTR [r12],rax
    0x2c97c4a: lea    r14,[r12+0x28]
    0x2c97c4f: mov    rdi,r14
    0x2c97c52: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c97c57: lea    r15,[r12+0x38]
    0x2c97c5c: mov    rdi,r15
    0x2c97c5f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c97c64: lea    rbx,[r12+0x48]
    0x2c97c69: mov    rdi,rbx
    0x2c97c6c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c97c71: mov    rdi,rbx
    0x2c97c74: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c97c79: mov    rdi,r15
    0x2c97c7c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c97c81: mov    rdi,r14
    0x2c97c84: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c97c89: mov    rdi,r12
    0x2c97c8c: add    rsp,0x8
    0x2c97c90: pop    rbx
    0x2c97c91: pop    r12
    0x2c97c93: pop    r14
    0x2c97c95: pop    r15
    0x2c97c97: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c97c9c: mov    rbx,rax
    0x2c97c9f: lea    rdi,[r12+0x48]
    0x2c97ca4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c97ca9: lea    rdi,[r12+0x38]
    0x2c97cae: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c97cb3: mov    rdi,r14
    0x2c97cb6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c97cbb: mov    rdi,r12
    0x2c97cbe: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c97cc3: mov    rdi,rbx
    0x2c97cc6: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c97c30";
}
// XP2 pending 0x2c97cd0
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c97cd0: push   rbx
    0x2c97cd1: mov    rbx,rdi
    0x2c97cd4: call   1f940a0 <GameCore::Quests::Logic::TrainUnitType::~TrainUnitType()@plt>
    0x2c97cd9: mov    rdi,rbx
    0x2c97cdc: pop    rbx
    0x2c97cdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2c97cd0";
}
// XP2 pending 0x2c986e0
const char * c6::quests::Manager::GetTypeName() const {
    /* XP2 assembly
    0x2c986e0: lea    rax,[rip+0x26ace6]        # 2f033cd <typeinfo name for GameCore::Quests::Manager+0x10d>
    0x2c986e7: ret
    */
    throw "TODO: reconstruct 0x2c986e0";
}
// XP2 pending 0x2c97d80
void c6::quests::Manager::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c97d80: push   r15
    0x2c97d82: push   r14
    0x2c97d84: push   r12
    0x2c97d86: push   rbx
    0x2c97d87: sub    rsp,0x88
    0x2c97d8e: mov    r14,rdx
    0x2c97d91: mov    r15,rsi
    0x2c97d94: mov    rbx,rdi
    0x2c97d97: lea    rsi,[rip+0x164fb4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c97d9e: mov    rdi,r14
    0x2c97da1: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c97da6: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c97dab: mov    r12,rax
    0x2c97dae: mov    rdi,rbx
    0x2c97db1: call   1f55f40 <GameCore::Quests::Logic::TrainUnitType::GetTypeName() const@plt>
    0x2c97db6: mov    rdi,rax
    0x2c97db9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c97dbe: mov    rdi,r12
    0x2c97dc1: mov    esi,eax
    0x2c97dc3: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c97dc8: mov    rbx,rax
    0x2c97dcb: test   rbx,rbx
    0x2c97dce: je     2c97e3f
    0x2c97dd0: mov    rdi,rbx
    0x2c97dd3: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c97dd8: test   rax,rax
    0x2c97ddb: je     2c97e3f
    0x2c97ddd: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c97de2: mov    esi,DWORD PTR [r15+0x1c]
    0x2c97de6: mov    rdi,rax
    0x2c97de9: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2c97dee: mov    r15,rax
    0x2c97df1: test   r15,r15
    0x2c97df4: je     2c97e3f
    0x2c97df6: mov    rdi,rbx
    0x2c97df9: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c97dfe: lea    rdi,[rsp+0x8]
    0x2c97e03: mov    rsi,rax
    0x2c97e06: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c97e0b: mov    rdi,r15
    0x2c97e0e: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x2c97e13: lea    rdi,[rsp+0x8]
    0x2c97e18: mov    rsi,rax
    0x2c97e1b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c97e20: lea    rdi,[rsp+0x8]
    0x2c97e25: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c97e2a: mov    rdi,r14
    0x2c97e2d: mov    rsi,rax
    0x2c97e30: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c97e35: lea    rdi,[rsp+0x8]
    0x2c97e3a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c97e3f: add    rsp,0x88
    0x2c97e46: pop    rbx
    0x2c97e47: pop    r12
    0x2c97e49: pop    r14
    0x2c97e4b: pop    r15
    0x2c97e4d: ret
    0x2c97e4e: mov    rbx,rax
    0x2c97e51: lea    rdi,[rsp+0x8]
    0x2c97e56: call   1e2f960 <Localization::String::~String()@plt>
    0x2c97e5b: mov    rdi,rbx
    0x2c97e5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c97d80";
}
// XP2 pending 0x2c97e70
void c6::quests::Manager::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c97e70: push   r15
    0x2c97e72: push   r14
    0x2c97e74: push   r12
    0x2c97e76: push   rbx
    0x2c97e77: sub    rsp,0x88
    0x2c97e7e: mov    r14,rdx
    0x2c97e81: mov    r15,rsi
    0x2c97e84: mov    rbx,rdi
    0x2c97e87: lea    rsi,[rip+0x164ec4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c97e8e: mov    rdi,r14
    0x2c97e91: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c97e96: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c97e9b: mov    r12,rax
    0x2c97e9e: mov    rdi,rbx
    0x2c97ea1: call   1f55f40 <GameCore::Quests::Logic::TrainUnitType::GetTypeName() const@plt>
    0x2c97ea6: mov    rdi,rax
    0x2c97ea9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c97eae: mov    rdi,r12
    0x2c97eb1: mov    esi,eax
    0x2c97eb3: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c97eb8: mov    rbx,rax
    0x2c97ebb: test   rbx,rbx
    0x2c97ebe: je     2c97f2f
    0x2c97ec0: mov    rdi,rbx
    0x2c97ec3: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c97ec8: test   rax,rax
    0x2c97ecb: je     2c97f2f
    0x2c97ecd: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c97ed2: mov    esi,DWORD PTR [r15+0x1c]
    0x2c97ed6: mov    rdi,rax
    0x2c97ed9: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2c97ede: mov    r15,rax
    0x2c97ee1: test   r15,r15
    0x2c97ee4: je     2c97f2f
    0x2c97ee6: mov    rdi,rbx
    0x2c97ee9: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c97eee: lea    rdi,[rsp+0x8]
    0x2c97ef3: mov    rsi,rax
    0x2c97ef6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c97efb: mov    rdi,r15
    0x2c97efe: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x2c97f03: lea    rdi,[rsp+0x8]
    0x2c97f08: mov    rsi,rax
    0x2c97f0b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c97f10: lea    rdi,[rsp+0x8]
    0x2c97f15: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c97f1a: mov    rdi,r14
    0x2c97f1d: mov    rsi,rax
    0x2c97f20: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c97f25: lea    rdi,[rsp+0x8]
    0x2c97f2a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c97f2f: add    rsp,0x88
    0x2c97f36: pop    rbx
    0x2c97f37: pop    r12
    0x2c97f39: pop    r14
    0x2c97f3b: pop    r15
    0x2c97f3d: ret
    0x2c97f3e: mov    rbx,rax
    0x2c97f41: lea    rdi,[rsp+0x8]
    0x2c97f46: call   1e2f960 <Localization::String::~String()@plt>
    0x2c97f4b: mov    rdi,rbx
    0x2c97f4e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c97e70";
}
// XP2 pending 0x2c97cf0
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c97cf0: push   rbp
    0x2c97cf1: push   r14
    0x2c97cf3: push   rbx
    0x2c97cf4: sub    rsp,0x10
    0x2c97cf8: mov    r14,rdx
    0x2c97cfb: mov    rbx,rsi
    0x2c97cfe: mov    DWORD PTR [rsp+0xc],0x1
    0x2c97d06: lea    rsi,[rsp+0xc]
    0x2c97d0b: mov    rdi,rbx
    0x2c97d0e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c97d13: mov    ebp,DWORD PTR [r14+0x1c]
    0x2c97d17: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c97d1c: mov    rdi,rbx
    0x2c97d1f: mov    esi,ebp
    0x2c97d21: mov    rdx,rax
    0x2c97d24: call   1f21600 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2c97d29: add    rsp,0x10
    0x2c97d2d: pop    rbx
    0x2c97d2e: pop    r14
    0x2c97d30: pop    rbp
    0x2c97d31: ret
    */
    throw "TODO: reconstruct 0x2c97cf0";
}
// XP2 pending 0x2c97d40
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c97d40: push   r14
    0x2c97d42: push   rbx
    0x2c97d43: push   rax
    0x2c97d44: mov    r14,rdx
    0x2c97d47: mov    rbx,rsi
    0x2c97d4a: lea    rsi,[rsp+0x4]
    0x2c97d4f: mov    rdi,rbx
    0x2c97d52: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c97d57: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c97d5c: mov    rdi,rbx
    0x2c97d5f: mov    rsi,rax
    0x2c97d62: call   1f816b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2c97d67: mov    DWORD PTR [r14+0x1c],eax
    0x2c97d6b: add    rsp,0x8
    0x2c97d6f: pop    rbx
    0x2c97d70: pop    r14
    0x2c97d72: ret
    */
    throw "TODO: reconstruct 0x2c97d40";
}
// XP2 pending 0x2c982e0
bool c6::quests::Manager::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    /* XP2 assembly
    0x2c982e0: mov    esi,edx
    0x2c982e2: jmp    1ee8210 <GameCore::Quests::Logic::TrainUnitType::IsAnyUnitValid(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c982e0";
}
// XP2 pending 0x2c98480
void c6::quests::Manager::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c98480: push   rbx
    0x2c98481: mov    rbx,rsi
    0x2c98484: mov    edi,DWORD PTR [rbx+0x8]
    0x2c98487: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2c9848c: mov    rdi,rax
    0x2c9848f: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c98494: mov    esi,DWORD PTR [rbx+0x4]
    0x2c98497: mov    rdi,rax
    0x2c9849a: pop    rbx
    0x2c9849b: jmp    1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2c98480";
}
// XP2 pending 0x2c984a0
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c984a0: ret
    */
    throw "TODO: reconstruct 0x2c984a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::TriggerCivicBoost
// XP2 pending 0x2c98cc0
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c98cc0: push   r15
    0x2c98cc2: push   r14
    0x2c98cc4: push   rbx
    0x2c98cc5: mov    r15,rdi
    0x2c98cc8: mov    rax,QWORD PTR [rip+0xe786f9]        # 3b113c8 <vtable for GameCore::Quests::Logic::TriggerCivicBoost+0x1faa8>
    0x2c98ccf: add    rax,0x10
    0x2c98cd3: mov    QWORD PTR [r15],rax
    0x2c98cd6: lea    r14,[r15+0x28]
    0x2c98cda: mov    rdi,r14
    0x2c98cdd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c98ce2: lea    rbx,[r15+0x38]
    0x2c98ce6: mov    rdi,rbx
    0x2c98ce9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c98cee: mov    rdi,rbx
    0x2c98cf1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c98cf6: mov    rdi,r14
    0x2c98cf9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c98cfe: mov    rdi,r15
    0x2c98d01: pop    rbx
    0x2c98d02: pop    r14
    0x2c98d04: pop    r15
    0x2c98d06: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c98d0b: mov    rbx,rax
    0x2c98d0e: lea    rdi,[r15+0x38]
    0x2c98d12: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c98d17: mov    rdi,r14
    0x2c98d1a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c98d1f: mov    rdi,r15
    0x2c98d22: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c98d27: mov    rdi,rbx
    0x2c98d2a: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c98cc0";
}
// XP2 pending 0x2c98d30
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c98d30: push   rbx
    0x2c98d31: mov    rbx,rdi
    0x2c98d34: call   1eda5e0 <GameCore::Quests::Logic::TriggerCivicBoost::~TriggerCivicBoost()@plt>
    0x2c98d39: mov    rdi,rbx
    0x2c98d3c: pop    rbx
    0x2c98d3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2c98d30";
}
// XP2 pending 0x2c99440
const char * c6::quests::Manager::GetTypeName() const {
    /* XP2 assembly
    0x2c99440: lea    rax,[rip+0x269fce]        # 2f03415 <typeinfo name for GameCore::Quests::Manager+0x155>
    0x2c99447: ret
    */
    throw "TODO: reconstruct 0x2c99440";
}
// XP2 pending 0x2c98de0
void c6::quests::Manager::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c98de0: push   r15
    0x2c98de2: push   r14
    0x2c98de4: push   r12
    0x2c98de6: push   rbx
    0x2c98de7: sub    rsp,0x88
    0x2c98dee: mov    r14,rdx
    0x2c98df1: mov    r15,rsi
    0x2c98df4: mov    rbx,rdi
    0x2c98df7: lea    rsi,[rip+0x163f54]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c98dfe: mov    rdi,r14
    0x2c98e01: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c98e06: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c98e0b: mov    r12,rax
    0x2c98e0e: mov    rdi,rbx
    0x2c98e11: call   1f79db0 <GameCore::Quests::Logic::TriggerCivicBoost::GetTypeName() const@plt>
    0x2c98e16: mov    rdi,rax
    0x2c98e19: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c98e1e: mov    rdi,r12
    0x2c98e21: mov    esi,eax
    0x2c98e23: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c98e28: mov    rbx,rax
    0x2c98e2b: test   rbx,rbx
    0x2c98e2e: je     2c98e9f
    0x2c98e30: mov    rdi,rbx
    0x2c98e33: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c98e38: test   rax,rax
    0x2c98e3b: je     2c98e9f
    0x2c98e3d: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2c98e42: mov    esi,DWORD PTR [r15+0x1c]
    0x2c98e46: mov    rdi,rax
    0x2c98e49: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2c98e4e: mov    r15,rax
    0x2c98e51: test   r15,r15
    0x2c98e54: je     2c98e9f
    0x2c98e56: mov    rdi,rbx
    0x2c98e59: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c98e5e: lea    rdi,[rsp+0x8]
    0x2c98e63: mov    rsi,rax
    0x2c98e66: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c98e6b: mov    rdi,r15
    0x2c98e6e: call   1e33710 <GameCore::Definition::Civic::GetName() const@plt>
    0x2c98e73: lea    rdi,[rsp+0x8]
    0x2c98e78: mov    rsi,rax
    0x2c98e7b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c98e80: lea    rdi,[rsp+0x8]
    0x2c98e85: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c98e8a: mov    rdi,r14
    0x2c98e8d: mov    rsi,rax
    0x2c98e90: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c98e95: lea    rdi,[rsp+0x8]
    0x2c98e9a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c98e9f: add    rsp,0x88
    0x2c98ea6: pop    rbx
    0x2c98ea7: pop    r12
    0x2c98ea9: pop    r14
    0x2c98eab: pop    r15
    0x2c98ead: ret
    0x2c98eae: mov    rbx,rax
    0x2c98eb1: lea    rdi,[rsp+0x8]
    0x2c98eb6: call   1e2f960 <Localization::String::~String()@plt>
    0x2c98ebb: mov    rdi,rbx
    0x2c98ebe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c98de0";
}
// XP2 pending 0x2c98ed0
void c6::quests::Manager::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c98ed0: push   r15
    0x2c98ed2: push   r14
    0x2c98ed4: push   r12
    0x2c98ed6: push   rbx
    0x2c98ed7: sub    rsp,0x88
    0x2c98ede: mov    r14,rdx
    0x2c98ee1: mov    r15,rsi
    0x2c98ee4: mov    rbx,rdi
    0x2c98ee7: lea    rsi,[rip+0x163e64]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c98eee: mov    rdi,r14
    0x2c98ef1: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c98ef6: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c98efb: mov    r12,rax
    0x2c98efe: mov    rdi,rbx
    0x2c98f01: call   1f79db0 <GameCore::Quests::Logic::TriggerCivicBoost::GetTypeName() const@plt>
    0x2c98f06: mov    rdi,rax
    0x2c98f09: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c98f0e: mov    rdi,r12
    0x2c98f11: mov    esi,eax
    0x2c98f13: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c98f18: mov    rbx,rax
    0x2c98f1b: test   rbx,rbx
    0x2c98f1e: je     2c98f8f
    0x2c98f20: mov    rdi,rbx
    0x2c98f23: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c98f28: test   rax,rax
    0x2c98f2b: je     2c98f8f
    0x2c98f2d: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2c98f32: mov    esi,DWORD PTR [r15+0x1c]
    0x2c98f36: mov    rdi,rax
    0x2c98f39: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2c98f3e: mov    r15,rax
    0x2c98f41: test   r15,r15
    0x2c98f44: je     2c98f8f
    0x2c98f46: mov    rdi,rbx
    0x2c98f49: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c98f4e: lea    rdi,[rsp+0x8]
    0x2c98f53: mov    rsi,rax
    0x2c98f56: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c98f5b: mov    rdi,r15
    0x2c98f5e: call   1e33710 <GameCore::Definition::Civic::GetName() const@plt>
    0x2c98f63: lea    rdi,[rsp+0x8]
    0x2c98f68: mov    rsi,rax
    0x2c98f6b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c98f70: lea    rdi,[rsp+0x8]
    0x2c98f75: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c98f7a: mov    rdi,r14
    0x2c98f7d: mov    rsi,rax
    0x2c98f80: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c98f85: lea    rdi,[rsp+0x8]
    0x2c98f8a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c98f8f: add    rsp,0x88
    0x2c98f96: pop    rbx
    0x2c98f97: pop    r12
    0x2c98f99: pop    r14
    0x2c98f9b: pop    r15
    0x2c98f9d: ret
    0x2c98f9e: mov    rbx,rax
    0x2c98fa1: lea    rdi,[rsp+0x8]
    0x2c98fa6: call   1e2f960 <Localization::String::~String()@plt>
    0x2c98fab: mov    rdi,rbx
    0x2c98fae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c98ed0";
}
// XP2 pending 0x2c98d50
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c98d50: push   rbp
    0x2c98d51: push   r14
    0x2c98d53: push   rbx
    0x2c98d54: sub    rsp,0x10
    0x2c98d58: mov    r14,rdx
    0x2c98d5b: mov    rbx,rsi
    0x2c98d5e: mov    DWORD PTR [rsp+0xc],0x1
    0x2c98d66: lea    rsi,[rsp+0xc]
    0x2c98d6b: mov    rdi,rbx
    0x2c98d6e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c98d73: mov    ebp,DWORD PTR [r14+0x1c]
    0x2c98d77: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2c98d7c: mov    rdi,rbx
    0x2c98d7f: mov    esi,ebp
    0x2c98d81: mov    rdx,rax
    0x2c98d84: call   1eff2d0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x2c98d89: add    rsp,0x10
    0x2c98d8d: pop    rbx
    0x2c98d8e: pop    r14
    0x2c98d90: pop    rbp
    0x2c98d91: ret
    */
    throw "TODO: reconstruct 0x2c98d50";
}
// XP2 pending 0x2c98da0
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c98da0: push   r14
    0x2c98da2: push   rbx
    0x2c98da3: push   rax
    0x2c98da4: mov    r14,rdx
    0x2c98da7: mov    rbx,rsi
    0x2c98daa: lea    rsi,[rsp+0x4]
    0x2c98daf: mov    rdi,rbx
    0x2c98db2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c98db7: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2c98dbc: mov    rdi,rbx
    0x2c98dbf: mov    rsi,rax
    0x2c98dc2: call   1eff870 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x2c98dc7: mov    DWORD PTR [r14+0x1c],eax
    0x2c98dcb: add    rsp,0x8
    0x2c98dcf: pop    rbx
    0x2c98dd0: pop    r14
    0x2c98dd2: ret
    */
    throw "TODO: reconstruct 0x2c98da0";
}
// XP2 pending 0x2c991e0
bool c6::quests::Manager::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    /* XP2 assembly
    0x2c991e0: mov    esi,edx
    0x2c991e2: jmp    1ec32d0 <GameCore::Quests::Logic::TriggerCivicBoost::IsAnyBoostValid(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c991e0";
}
// XP2 pending 0x2c99380
void c6::quests::Manager::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c99380: push   rbx
    0x2c99381: mov    rbx,rsi
    0x2c99384: mov    edi,DWORD PTR [rbx+0x8]
    0x2c99387: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2c9938c: mov    rdi,rax
    0x2c9938f: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c99394: mov    esi,DWORD PTR [rbx+0x4]
    0x2c99397: mov    rdi,rax
    0x2c9939a: pop    rbx
    0x2c9939b: jmp    1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2c99380";
}
// XP2 pending 0x2c993a0
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c993a0: ret
    */
    throw "TODO: reconstruct 0x2c993a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::TriggerTechBoost
// XP2 pending 0x2c995f0
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c995f0: push   r15
    0x2c995f2: push   r14
    0x2c995f4: push   rbx
    0x2c995f5: mov    r15,rdi
    0x2c995f8: mov    rax,QWORD PTR [rip+0xe75e69]        # 3b0f468 <vtable for GameCore::Quests::Logic::TriggerTechBoost+0x1da28>
    0x2c995ff: add    rax,0x10
    0x2c99603: mov    QWORD PTR [r15],rax
    0x2c99606: lea    r14,[r15+0x28]
    0x2c9960a: mov    rdi,r14
    0x2c9960d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c99612: lea    rbx,[r15+0x38]
    0x2c99616: mov    rdi,rbx
    0x2c99619: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c9961e: mov    rdi,rbx
    0x2c99621: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c99626: mov    rdi,r14
    0x2c99629: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9962e: mov    rdi,r15
    0x2c99631: pop    rbx
    0x2c99632: pop    r14
    0x2c99634: pop    r15
    0x2c99636: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c9963b: mov    rbx,rax
    0x2c9963e: lea    rdi,[r15+0x38]
    0x2c99642: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c99647: mov    rdi,r14
    0x2c9964a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c9964f: mov    rdi,r15
    0x2c99652: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c99657: mov    rdi,rbx
    0x2c9965a: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c995f0";
}
// XP2 pending 0x2c99660
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c99660: push   rbx
    0x2c99661: mov    rbx,rdi
    0x2c99664: call   1f8dc40 <GameCore::Quests::Logic::TriggerTechBoost::~TriggerTechBoost()@plt>
    0x2c99669: mov    rdi,rbx
    0x2c9966c: pop    rbx
    0x2c9966d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2c99660";
}
// XP2 pending 0x2c99da0
const char * c6::quests::Manager::GetTypeName() const {
    /* XP2 assembly
    0x2c99da0: lea    rax,[rip+0x269655]        # 2f033fc <typeinfo name for GameCore::Quests::Manager+0x13c>
    0x2c99da7: ret
    */
    throw "TODO: reconstruct 0x2c99da0";
}
// XP2 pending 0x2c99710
void c6::quests::Manager::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c99710: push   r15
    0x2c99712: push   r14
    0x2c99714: push   r12
    0x2c99716: push   rbx
    0x2c99717: sub    rsp,0x88
    0x2c9971e: mov    r14,rdx
    0x2c99721: mov    r15,rsi
    0x2c99724: mov    rbx,rdi
    0x2c99727: lea    rsi,[rip+0x163624]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c9972e: mov    rdi,r14
    0x2c99731: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c99736: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c9973b: mov    r12,rax
    0x2c9973e: mov    rdi,rbx
    0x2c99741: call   1f35b90 <GameCore::Quests::Logic::TriggerTechBoost::GetTypeName() const@plt>
    0x2c99746: mov    rdi,rax
    0x2c99749: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c9974e: mov    rdi,r12
    0x2c99751: mov    esi,eax
    0x2c99753: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c99758: mov    rbx,rax
    0x2c9975b: test   rbx,rbx
    0x2c9975e: je     2c997cf
    0x2c99760: mov    rdi,rbx
    0x2c99763: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c99768: test   rax,rax
    0x2c9976b: je     2c997cf
    0x2c9976d: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c99772: mov    esi,DWORD PTR [r15+0x1c]
    0x2c99776: mov    rdi,rax
    0x2c99779: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2c9977e: mov    r15,rax
    0x2c99781: test   r15,r15
    0x2c99784: je     2c997cf
    0x2c99786: mov    rdi,rbx
    0x2c99789: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c9978e: lea    rdi,[rsp+0x8]
    0x2c99793: mov    rsi,rax
    0x2c99796: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c9979b: mov    rdi,r15
    0x2c9979e: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2c997a3: lea    rdi,[rsp+0x8]
    0x2c997a8: mov    rsi,rax
    0x2c997ab: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c997b0: lea    rdi,[rsp+0x8]
    0x2c997b5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c997ba: mov    rdi,r14
    0x2c997bd: mov    rsi,rax
    0x2c997c0: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c997c5: lea    rdi,[rsp+0x8]
    0x2c997ca: call   1e2f960 <Localization::String::~String()@plt>
    0x2c997cf: add    rsp,0x88
    0x2c997d6: pop    rbx
    0x2c997d7: pop    r12
    0x2c997d9: pop    r14
    0x2c997db: pop    r15
    0x2c997dd: ret
    0x2c997de: mov    rbx,rax
    0x2c997e1: lea    rdi,[rsp+0x8]
    0x2c997e6: call   1e2f960 <Localization::String::~String()@plt>
    0x2c997eb: mov    rdi,rbx
    0x2c997ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c99710";
}
// XP2 pending 0x2c99800
void c6::quests::Manager::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c99800: push   r15
    0x2c99802: push   r14
    0x2c99804: push   r12
    0x2c99806: push   rbx
    0x2c99807: sub    rsp,0x88
    0x2c9980e: mov    r14,rdx
    0x2c99811: mov    r15,rsi
    0x2c99814: mov    rbx,rdi
    0x2c99817: lea    rsi,[rip+0x163534]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c9981e: mov    rdi,r14
    0x2c99821: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c99826: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c9982b: mov    r12,rax
    0x2c9982e: mov    rdi,rbx
    0x2c99831: call   1f35b90 <GameCore::Quests::Logic::TriggerTechBoost::GetTypeName() const@plt>
    0x2c99836: mov    rdi,rax
    0x2c99839: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c9983e: mov    rdi,r12
    0x2c99841: mov    esi,eax
    0x2c99843: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c99848: mov    rbx,rax
    0x2c9984b: test   rbx,rbx
    0x2c9984e: je     2c998bf
    0x2c99850: mov    rdi,rbx
    0x2c99853: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c99858: test   rax,rax
    0x2c9985b: je     2c998bf
    0x2c9985d: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c99862: mov    esi,DWORD PTR [r15+0x1c]
    0x2c99866: mov    rdi,rax
    0x2c99869: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2c9986e: mov    r15,rax
    0x2c99871: test   r15,r15
    0x2c99874: je     2c998bf
    0x2c99876: mov    rdi,rbx
    0x2c99879: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c9987e: lea    rdi,[rsp+0x8]
    0x2c99883: mov    rsi,rax
    0x2c99886: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c9988b: mov    rdi,r15
    0x2c9988e: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2c99893: lea    rdi,[rsp+0x8]
    0x2c99898: mov    rsi,rax
    0x2c9989b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c998a0: lea    rdi,[rsp+0x8]
    0x2c998a5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c998aa: mov    rdi,r14
    0x2c998ad: mov    rsi,rax
    0x2c998b0: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c998b5: lea    rdi,[rsp+0x8]
    0x2c998ba: call   1e2f960 <Localization::String::~String()@plt>
    0x2c998bf: add    rsp,0x88
    0x2c998c6: pop    rbx
    0x2c998c7: pop    r12
    0x2c998c9: pop    r14
    0x2c998cb: pop    r15
    0x2c998cd: ret
    0x2c998ce: mov    rbx,rax
    0x2c998d1: lea    rdi,[rsp+0x8]
    0x2c998d6: call   1e2f960 <Localization::String::~String()@plt>
    0x2c998db: mov    rdi,rbx
    0x2c998de: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c99800";
}
// XP2 pending 0x2c99680
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c99680: push   rbp
    0x2c99681: push   r14
    0x2c99683: push   rbx
    0x2c99684: sub    rsp,0x10
    0x2c99688: mov    r14,rdx
    0x2c9968b: mov    rbx,rsi
    0x2c9968e: mov    DWORD PTR [rsp+0xc],0x1
    0x2c99696: lea    rsi,[rsp+0xc]
    0x2c9969b: mov    rdi,rbx
    0x2c9969e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c996a3: mov    ebp,DWORD PTR [r14+0x1c]
    0x2c996a7: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c996ac: mov    rdi,rbx
    0x2c996af: mov    esi,ebp
    0x2c996b1: mov    rdx,rax
    0x2c996b4: call   1e4f5c0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2c996b9: add    rsp,0x10
    0x2c996bd: pop    rbx
    0x2c996be: pop    r14
    0x2c996c0: pop    rbp
    0x2c996c1: ret
    */
    throw "TODO: reconstruct 0x2c99680";
}
// XP2 pending 0x2c996d0
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c996d0: push   r14
    0x2c996d2: push   rbx
    0x2c996d3: push   rax
    0x2c996d4: mov    r14,rdx
    0x2c996d7: mov    rbx,rsi
    0x2c996da: lea    rsi,[rsp+0x4]
    0x2c996df: mov    rdi,rbx
    0x2c996e2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c996e7: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c996ec: mov    rdi,rbx
    0x2c996ef: mov    rsi,rax
    0x2c996f2: call   1f874b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x2c996f7: mov    DWORD PTR [r14+0x1c],eax
    0x2c996fb: add    rsp,0x8
    0x2c996ff: pop    rbx
    0x2c99700: pop    r14
    0x2c99702: ret
    */
    throw "TODO: reconstruct 0x2c996d0";
}
// XP2 pending 0x2c99b40
bool c6::quests::Manager::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    /* XP2 assembly
    0x2c99b40: mov    esi,edx
    0x2c99b42: jmp    1e8a7e0 <GameCore::Quests::Logic::TriggerTechBoost::IsAnyBoostValid(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c99b40";
}
// XP2 pending 0x2c99ce0
void c6::quests::Manager::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c99ce0: push   rbx
    0x2c99ce1: mov    rbx,rsi
    0x2c99ce4: mov    edi,DWORD PTR [rbx+0x8]
    0x2c99ce7: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2c99cec: mov    rdi,rax
    0x2c99cef: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c99cf4: mov    esi,DWORD PTR [rbx+0x4]
    0x2c99cf7: mov    rdi,rax
    0x2c99cfa: pop    rbx
    0x2c99cfb: jmp    1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2c99ce0";
}
// XP2 pending 0x2c99d00
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c99d00: ret
    */
    throw "TODO: reconstruct 0x2c99d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::ZoneDistrictType
// XP2 pending 0x26ab2a0
c6::quests::Manager::Manager() {
    /* XP2 assembly
    0x26ab2a0: push   r14
    0x26ab2a2: push   rbx
    0x26ab2a3: push   rax
    0x26ab2a4: mov    rbx,rdi
    0x26ab2a7: call   1e17530 <GameCore::Quests::Logic::BaseQuest::BaseQuest()@plt>
    0x26ab2ac: mov    rax,QWORD PTR [rip+0x145dc35]        # 3b08ee8 <vtable for GameCore::Quests::Logic::ZoneDistrictType+0x17388>
    0x26ab2b3: add    rax,0x10
    0x26ab2b7: mov    QWORD PTR [rbx],rax
    0x26ab2ba: lea    rdi,[rbx+0x28]
    0x26ab2be: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x26ab2c3: add    rsp,0x8
    0x26ab2c7: pop    rbx
    0x26ab2c8: pop    r14
    0x26ab2ca: ret
    0x26ab2cb: mov    r14,rax
    0x26ab2ce: mov    rdi,rbx
    0x26ab2d1: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x26ab2d6: mov    rdi,r14
    0x26ab2d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26ab2a0";
}
// XP2 pending 0x2c99f50
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c99f50: push   r15
    0x2c99f52: push   r14
    0x2c99f54: push   rbx
    0x2c99f55: mov    rbx,rdi
    0x2c99f58: mov    rax,QWORD PTR [rip+0xe6ef89]        # 3b08ee8 <vtable for GameCore::Quests::Logic::ZoneDistrictType+0x17388>
    0x2c99f5f: add    rax,0x10
    0x2c99f63: mov    QWORD PTR [rbx],rax
    0x2c99f66: lea    r14,[rbx+0x28]
    0x2c99f6a: mov    rdi,r14
    0x2c99f6d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c99f72: mov    rdi,r14
    0x2c99f75: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c99f7a: mov    rdi,rbx
    0x2c99f7d: pop    rbx
    0x2c99f7e: pop    r14
    0x2c99f80: pop    r15
    0x2c99f82: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c99f87: mov    r15,rax
    0x2c99f8a: mov    rdi,r14
    0x2c99f8d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c99f92: mov    rdi,rbx
    0x2c99f95: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c99f9a: mov    rdi,r15
    0x2c99f9d: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c99f50";
}
// XP2 pending 0x2c99fb0
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x2c99fb0: push   rbx
    0x2c99fb1: mov    rbx,rdi
    0x2c99fb4: call   1f8a7a0 <GameCore::Quests::Logic::ZoneDistrictType::~ZoneDistrictType()@plt>
    0x2c99fb9: mov    rdi,rbx
    0x2c99fbc: pop    rbx
    0x2c99fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2c99fb0";
}
// XP2 pending 0x2c9a640
const char * c6::quests::Manager::GetTypeName() const {
    /* XP2 assembly
    0x2c9a640: lea    rax,[rip+0x268d9c]        # 2f033e3 <typeinfo name for GameCore::Quests::Manager+0x123>
    0x2c9a647: ret
    */
    throw "TODO: reconstruct 0x2c9a640";
}
// XP2 pending 0x2c9a060
void c6::quests::Manager::GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c9a060: push   r15
    0x2c9a062: push   r14
    0x2c9a064: push   r12
    0x2c9a066: push   rbx
    0x2c9a067: sub    rsp,0x88
    0x2c9a06e: mov    r14,rdx
    0x2c9a071: mov    r15,rsi
    0x2c9a074: mov    rbx,rdi
    0x2c9a077: lea    rsi,[rip+0x162cd4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c9a07e: mov    rdi,r14
    0x2c9a081: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c9a086: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c9a08b: mov    r12,rax
    0x2c9a08e: mov    rdi,rbx
    0x2c9a091: call   1e47ea0 <GameCore::Quests::Logic::ZoneDistrictType::GetTypeName() const@plt>
    0x2c9a096: mov    rdi,rax
    0x2c9a099: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c9a09e: mov    rdi,r12
    0x2c9a0a1: mov    esi,eax
    0x2c9a0a3: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c9a0a8: mov    rbx,rax
    0x2c9a0ab: test   rbx,rbx
    0x2c9a0ae: je     2c9a11f
    0x2c9a0b0: mov    rdi,rbx
    0x2c9a0b3: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c9a0b8: test   rax,rax
    0x2c9a0bb: je     2c9a11f
    0x2c9a0bd: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c9a0c2: mov    esi,DWORD PTR [r15+0x1c]
    0x2c9a0c6: mov    rdi,rax
    0x2c9a0c9: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2c9a0ce: mov    r15,rax
    0x2c9a0d1: test   r15,r15
    0x2c9a0d4: je     2c9a11f
    0x2c9a0d6: mov    rdi,rbx
    0x2c9a0d9: call   1f803a0 <GameCore::Definition::Quest::GetInstanceName() const@plt>
    0x2c9a0de: lea    rdi,[rsp+0x8]
    0x2c9a0e3: mov    rsi,rax
    0x2c9a0e6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c9a0eb: mov    rdi,r15
    0x2c9a0ee: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2c9a0f3: lea    rdi,[rsp+0x8]
    0x2c9a0f8: mov    rsi,rax
    0x2c9a0fb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c9a100: lea    rdi,[rsp+0x8]
    0x2c9a105: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c9a10a: mov    rdi,r14
    0x2c9a10d: mov    rsi,rax
    0x2c9a110: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c9a115: lea    rdi,[rsp+0x8]
    0x2c9a11a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c9a11f: add    rsp,0x88
    0x2c9a126: pop    rbx
    0x2c9a127: pop    r12
    0x2c9a129: pop    r14
    0x2c9a12b: pop    r15
    0x2c9a12d: ret
    0x2c9a12e: mov    rbx,rax
    0x2c9a131: lea    rdi,[rsp+0x8]
    0x2c9a136: call   1e2f960 <Localization::String::~String()@plt>
    0x2c9a13b: mov    rdi,rbx
    0x2c9a13e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c9a060";
}
// XP2 pending 0x2c9a150
void c6::quests::Manager::GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const {
    /* XP2 assembly
    0x2c9a150: push   r15
    0x2c9a152: push   r14
    0x2c9a154: push   r12
    0x2c9a156: push   rbx
    0x2c9a157: sub    rsp,0x88
    0x2c9a15e: mov    r14,rdx
    0x2c9a161: mov    r15,rsi
    0x2c9a164: mov    rbx,rdi
    0x2c9a167: lea    rsi,[rip+0x162be4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c9a16e: mov    rdi,r14
    0x2c9a171: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c9a176: call   1f86cd0 <GameCore::Definitions::GetQuestDefinitions()@plt>
    0x2c9a17b: mov    r12,rax
    0x2c9a17e: mov    rdi,rbx
    0x2c9a181: call   1e47ea0 <GameCore::Quests::Logic::ZoneDistrictType::GetTypeName() const@plt>
    0x2c9a186: mov    rdi,rax
    0x2c9a189: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c9a18e: mov    rdi,r12
    0x2c9a191: mov    esi,eax
    0x2c9a193: call   1fac810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>::Find(unsigned int) const@plt>
    0x2c9a198: mov    rbx,rax
    0x2c9a19b: test   rbx,rbx
    0x2c9a19e: je     2c9a20f
    0x2c9a1a0: mov    rdi,rbx
    0x2c9a1a3: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c9a1a8: test   rax,rax
    0x2c9a1ab: je     2c9a20f
    0x2c9a1ad: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c9a1b2: mov    esi,DWORD PTR [r15+0x1c]
    0x2c9a1b6: mov    rdi,rax
    0x2c9a1b9: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2c9a1be: mov    r15,rax
    0x2c9a1c1: test   r15,r15
    0x2c9a1c4: je     2c9a20f
    0x2c9a1c6: mov    rdi,rbx
    0x2c9a1c9: call   1ed93f0 <GameCore::Definition::Quest::GetInstanceDescription() const@plt>
    0x2c9a1ce: lea    rdi,[rsp+0x8]
    0x2c9a1d3: mov    rsi,rax
    0x2c9a1d6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c9a1db: mov    rdi,r15
    0x2c9a1de: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2c9a1e3: lea    rdi,[rsp+0x8]
    0x2c9a1e8: mov    rsi,rax
    0x2c9a1eb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c9a1f0: lea    rdi,[rsp+0x8]
    0x2c9a1f5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c9a1fa: mov    rdi,r14
    0x2c9a1fd: mov    rsi,rax
    0x2c9a200: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c9a205: lea    rdi,[rsp+0x8]
    0x2c9a20a: call   1e2f960 <Localization::String::~String()@plt>
    0x2c9a20f: add    rsp,0x88
    0x2c9a216: pop    rbx
    0x2c9a217: pop    r12
    0x2c9a219: pop    r14
    0x2c9a21b: pop    r15
    0x2c9a21d: ret
    0x2c9a21e: mov    rbx,rax
    0x2c9a221: lea    rdi,[rsp+0x8]
    0x2c9a226: call   1e2f960 <Localization::String::~String()@plt>
    0x2c9a22b: mov    rdi,rbx
    0x2c9a22e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c9a150";
}
// XP2 pending 0x2c99fd0
void c6::quests::Manager::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c99fd0: push   rbp
    0x2c99fd1: push   r14
    0x2c99fd3: push   rbx
    0x2c99fd4: sub    rsp,0x10
    0x2c99fd8: mov    r14,rdx
    0x2c99fdb: mov    rbx,rsi
    0x2c99fde: mov    DWORD PTR [rsp+0xc],0x1
    0x2c99fe6: lea    rsi,[rsp+0xc]
    0x2c99feb: mov    rdi,rbx
    0x2c99fee: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c99ff3: mov    ebp,DWORD PTR [r14+0x1c]
    0x2c99ff7: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c99ffc: mov    rdi,rbx
    0x2c99fff: mov    esi,ebp
    0x2c9a001: mov    rdx,rax
    0x2c9a004: call   1f009f0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x2c9a009: add    rsp,0x10
    0x2c9a00d: pop    rbx
    0x2c9a00e: pop    r14
    0x2c9a010: pop    rbp
    0x2c9a011: ret
    */
    throw "TODO: reconstruct 0x2c99fd0";
}
// XP2 pending 0x2c9a020
void c6::quests::Manager::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c9a020: push   r14
    0x2c9a022: push   rbx
    0x2c9a023: push   rax
    0x2c9a024: mov    r14,rdx
    0x2c9a027: mov    rbx,rsi
    0x2c9a02a: lea    rsi,[rsp+0x4]
    0x2c9a02f: mov    rdi,rbx
    0x2c9a032: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c9a037: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c9a03c: mov    rdi,rbx
    0x2c9a03f: mov    rsi,rax
    0x2c9a042: call   1f84e50 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x2c9a047: mov    DWORD PTR [r14+0x1c],eax
    0x2c9a04b: add    rsp,0x8
    0x2c9a04f: pop    rbx
    0x2c9a050: pop    r14
    0x2c9a052: ret
    */
    throw "TODO: reconstruct 0x2c9a020";
}
// XP2 pending 0x2c9a380
bool c6::quests::Manager::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    /* XP2 assembly
    0x2c9a380: mov    esi,edx
    0x2c9a382: jmp    1e068d0 <GameCore::Quests::Logic::ZoneDistrictType::IsAnyDistrictValid(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c9a380";
}
// XP2 pending 0x2c9a520
void c6::quests::Manager::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c9a520: push   rbx
    0x2c9a521: mov    rbx,rsi
    0x2c9a524: mov    edi,DWORD PTR [rbx+0x8]
    0x2c9a527: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2c9a52c: mov    rdi,rax
    0x2c9a52f: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c9a534: mov    esi,DWORD PTR [rbx+0x4]
    0x2c9a537: mov    rdi,rax
    0x2c9a53a: pop    rbx
    0x2c9a53b: jmp    1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2c9a520";
}
// XP2 pending 0x2c9a540
void c6::quests::Manager::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c9a540: ret
    */
    throw "TODO: reconstruct 0x2c9a540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Manager
// XP2 pending 0x26a6f10
GameCore::Quests::Manager * c6::quests::Manager::CreateComponent() {
    /* XP2 assembly
    0x26a6f10: push   rbp
    0x26a6f11: push   r14
    0x26a6f13: push   rbx
    0x26a6f14: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x26a6f19: mov    ebp,eax
    0x26a6f1b: lea    rdx,[rip+0x85c3b9]        # 2f032db <typeinfo name for GameCore::Quests::Manager+0x1b>
    0x26a6f22: mov    edi,0x178
    0x26a6f27: mov    ecx,0x6b
    0x26a6f2c: mov    r8d,0x33
    0x26a6f32: xor    r9d,r9d
    0x26a6f35: mov    esi,ebp
    0x26a6f37: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x26a6f3c: mov    rbx,rax
    0x26a6f3f: mov    rdi,rbx
    0x26a6f42: call   1e8d3b0 <GameCore::Quests::Manager::Manager()@plt>
    0x26a6f47: mov    rax,rbx
    0x26a6f4a: pop    rbx
    0x26a6f4b: pop    r14
    0x26a6f4d: pop    rbp
    0x26a6f4e: ret
    0x26a6f4f: mov    r14,rax
    0x26a6f52: lea    rdx,[rip+0x85c382]        # 2f032db <typeinfo name for GameCore::Quests::Manager+0x1b>
    0x26a6f59: mov    ecx,0x6b
    0x26a6f5e: mov    r8d,0x33
    0x26a6f64: xor    r9d,r9d
    0x26a6f67: mov    rdi,rbx
    0x26a6f6a: mov    esi,ebp
    0x26a6f6c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x26a6f71: mov    rdi,r14
    0x26a6f74: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26a6f10";
}
// XP2 pending 0x26a71e0
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x26a71e0: push   rbx
    0x26a71e1: mov    rbx,rdi
    0x26a71e4: mov    rax,QWORD PTR [rip+0x1477d2d]        # 3b1ef18 <vtable for GameCore::Quests::Manager+0x6c278>
    0x26a71eb: add    rax,0x10
    0x26a71ef: mov    QWORD PTR [rbx],rax
    0x26a71f2: lea    rdi,[rbx+0x168]
    0x26a71f9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26a71fe: lea    rdi,[rbx+0x158]
    0x26a7205: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26a720a: lea    rdi,[rbx+0x148]
    0x26a7211: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26a7216: lea    rdi,[rbx+0x128]
    0x26a721d: call   1e97f30 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::~IndexList()@plt>
    0x26a7222: lea    rdi,[rbx+0xf8]
    0x26a7229: call   1efafe0 <FAutoVariable<eastl::vector<GameCore::Quests::QuestData, eastl::allocator>, GameCore::Quests::Manager>::~FAutoVariable()@plt>
    0x26a722e: lea    rdi,[rbx+0xc8]
    0x26a7235: call   1efafe0 <FAutoVariable<eastl::vector<GameCore::Quests::QuestData, eastl::allocator>, GameCore::Quests::Manager>::~FAutoVariable()@plt>
    0x26a723a: lea    rdi,[rbx+0xb0]
    0x26a7241: call   1e24480 <FAutoVariable<int, GameCore::Quests::Manager>::~FAutoVariable()@plt>
    0x26a7246: lea    rdi,[rbx+0x18]
    0x26a724a: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x26a724f: mov    rdi,rbx
    0x26a7252: pop    rbx
    0x26a7253: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x26a71e0";
}
// XP2 pending 0x26a7260
c6::quests::Manager::~Manager() {
    /* XP2 assembly
    0x26a7260: push   rbx
    0x26a7261: mov    rbx,rdi
    0x26a7264: call   1ef37d0 <GameCore::Quests::Manager::~Manager()@plt>
    0x26a7269: mov    rdi,rbx
    0x26a726c: pop    rbx
    0x26a726d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26a7260";
}
// XP2 pending 0x26a78c0
void c6::quests::Manager::GetActiveQuestName(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const {
    /* XP2 assembly
    0x26a78c0: push   rbp
    0x26a78c1: push   r15
    0x26a78c3: push   r14
    0x26a78c5: push   r13
    0x26a78c7: push   r12
    0x26a78c9: push   rbx
    0x26a78ca: push   rax
    0x26a78cb: mov    r12d,ecx
    0x26a78ce: mov    r13d,edx
    0x26a78d1: mov    ebp,esi
    0x26a78d3: mov    r15,rdi
    0x26a78d6: lea    rsi,[rip+0x755475]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26a78dd: mov    QWORD PTR [rsp],r8
    0x26a78e1: mov    rdi,r8
    0x26a78e4: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26a78e9: lea    r14,[r15+0xd8]
    0x26a78f0: mov    rdi,r14
    0x26a78f3: call   1f70b50 <eastl::vector<GameCore::Quests::QuestData, eastl::allocator>::begin() const@plt>
    0x26a78f8: mov    rbx,rax
    0x26a78fb: mov    rdi,r14
    0x26a78fe: call   1eaccb0 <eastl::vector<GameCore::Quests::QuestData, eastl::allocator>::end() const@plt>
    0x26a7903: cmp    rbx,rax
    0x26a7906: je     26a7939
    0x26a7908: nop    DWORD PTR [rax+rax*1+0x0]
    0x26a7910: cmp    DWORD PTR [rbx],0x1
    0x26a7913: jne    26a7930
    0x26a7915: cmp    DWORD PTR [rbx+0x8],ebp
    0x26a7918: jne    26a7930
    0x26a791a: cmp    DWORD PTR [rbx+0x4],r13d
    0x26a791e: jne    26a7930
    0x26a7920: cmp    DWORD PTR [rbx+0xc],r12d
    0x26a7924: je     26a7948
    0x26a7926: cs nop WORD PTR [rax+rax*1+0x0]
    0x26a7930: add    rbx,0x24
    0x26a7934: cmp    rax,rbx
    0x26a7937: jne    26a7910
    0x26a7939: add    rsp,0x8
    0x26a793d: pop    rbx
    0x26a793e: pop    r12
    0x26a7940: pop    r13
    0x26a7942: pop    r14
    0x26a7944: pop    r15
    0x26a7946: pop    rbp
    0x26a7947: ret
    0x26a7948: add    r15,0x128
    0x26a794f: mov    rdi,r15
    0x26a7952: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a7957: mov    rdi,rax
    0x26a795a: call   1f8a820 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26a795f: mov    rbp,rax
    0x26a7962: mov    rdi,r15
    0x26a7965: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a796a: mov    rdi,rax
    0x26a796d: call   1eda480 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26a7972: mov    rdi,rbp
    0x26a7975: mov    rsi,rax
    0x26a7978: mov    edx,r12d
    0x26a797b: call   26a79c0 <std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const* eastl::find_if<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, GameCore::Quests::Manager::GetActiveQuestName(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const::$_0>(std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, GameCore::Quests::Manager::GetActiveQuestName(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const::$_0)>
    0x26a7980: mov    rbp,rax
    0x26a7983: mov    rdi,r15
    0x26a7986: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a798b: mov    rdi,rax
    0x26a798e: call   1eda480 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26a7993: cmp    rbp,rax
    0x26a7996: je     26a7939
    0x26a7998: mov    rdi,QWORD PTR [rbp+0x0]
    0x26a799c: test   rdi,rdi
    0x26a799f: je     26a7939
    0x26a79a1: mov    rax,QWORD PTR [rdi]
    0x26a79a4: mov    rax,QWORD PTR [rax+0x18]
    0x26a79a8: mov    rsi,rbx
    0x26a79ab: mov    rdx,QWORD PTR [rsp]
    0x26a79af: add    rsp,0x8
    0x26a79b3: pop    rbx
    0x26a79b4: pop    r12
    0x26a79b6: pop    r13
    0x26a79b8: pop    r14
    0x26a79ba: pop    r15
    0x26a79bc: pop    rbp
    0x26a79bd: jmp    rax
    */
    throw "TODO: reconstruct 0x26a78c0";
}
// XP2 pending 0x26a7a10
void c6::quests::Manager::GetActiveQuestDescription(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const {
    /* XP2 assembly
    0x26a7a10: push   rbp
    0x26a7a11: push   r15
    0x26a7a13: push   r14
    0x26a7a15: push   r13
    0x26a7a17: push   r12
    0x26a7a19: push   rbx
    0x26a7a1a: push   rax
    0x26a7a1b: mov    r12d,ecx
    0x26a7a1e: mov    r13d,edx
    0x26a7a21: mov    ebp,esi
    0x26a7a23: mov    r15,rdi
    0x26a7a26: lea    rsi,[rip+0x755325]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26a7a2d: mov    QWORD PTR [rsp],r8
    0x26a7a31: mov    rdi,r8
    0x26a7a34: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26a7a39: lea    r14,[r15+0xd8]
    0x26a7a40: mov    rdi,r14
    0x26a7a43: call   1f70b50 <eastl::vector<GameCore::Quests::QuestData, eastl::allocator>::begin() const@plt>
    0x26a7a48: mov    rbx,rax
    0x26a7a4b: mov    rdi,r14
    0x26a7a4e: call   1eaccb0 <eastl::vector<GameCore::Quests::QuestData, eastl::allocator>::end() const@plt>
    0x26a7a53: cmp    rbx,rax
    0x26a7a56: je     26a7a89
    0x26a7a58: nop    DWORD PTR [rax+rax*1+0x0]
    0x26a7a60: cmp    DWORD PTR [rbx],0x1
    0x26a7a63: jne    26a7a80
    0x26a7a65: cmp    DWORD PTR [rbx+0x8],ebp
    0x26a7a68: jne    26a7a80
    0x26a7a6a: cmp    DWORD PTR [rbx+0x4],r13d
    0x26a7a6e: jne    26a7a80
    0x26a7a70: cmp    DWORD PTR [rbx+0xc],r12d
    0x26a7a74: je     26a7a98
    0x26a7a76: cs nop WORD PTR [rax+rax*1+0x0]
    0x26a7a80: add    rbx,0x24
    0x26a7a84: cmp    rax,rbx
    0x26a7a87: jne    26a7a60
    0x26a7a89: add    rsp,0x8
    0x26a7a8d: pop    rbx
    0x26a7a8e: pop    r12
    0x26a7a90: pop    r13
    0x26a7a92: pop    r14
    0x26a7a94: pop    r15
    0x26a7a96: pop    rbp
    0x26a7a97: ret
    0x26a7a98: add    r15,0x128
    0x26a7a9f: mov    rdi,r15
    0x26a7aa2: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a7aa7: mov    rdi,rax
    0x26a7aaa: call   1f8a820 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26a7aaf: mov    rbp,rax
    0x26a7ab2: mov    rdi,r15
    0x26a7ab5: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a7aba: mov    rdi,rax
    0x26a7abd: call   1eda480 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26a7ac2: mov    rdi,rbp
    0x26a7ac5: mov    rsi,rax
    0x26a7ac8: mov    edx,r12d
    0x26a7acb: call   26a7b10 <std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const* eastl::find_if<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, GameCore::Quests::Manager::GetActiveQuestDescription(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const::$_1>(std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, GameCore::Quests::Manager::GetActiveQuestDescription(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const::$_1)>
    0x26a7ad0: mov    rbp,rax
    0x26a7ad3: mov    rdi,r15
    0x26a7ad6: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a7adb: mov    rdi,rax
    0x26a7ade: call   1eda480 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26a7ae3: cmp    rbp,rax
    0x26a7ae6: je     26a7a89
    0x26a7ae8: mov    rdi,QWORD PTR [rbp+0x0]
    0x26a7aec: test   rdi,rdi
    0x26a7aef: je     26a7a89
    0x26a7af1: mov    rax,QWORD PTR [rdi]
    0x26a7af4: mov    rax,QWORD PTR [rax+0x20]
    0x26a7af8: mov    rsi,rbx
    0x26a7afb: mov    rdx,QWORD PTR [rsp]
    0x26a7aff: add    rsp,0x8
    0x26a7b03: pop    rbx
    0x26a7b04: pop    r12
    0x26a7b06: pop    r13
    0x26a7b08: pop    r14
    0x26a7b0a: pop    r15
    0x26a7b0c: pop    rbp
    0x26a7b0d: jmp    rax
    */
    throw "TODO: reconstruct 0x26a7a10";
}
// XP2 pending 0x26a7b60
void c6::quests::Manager::GetActiveQuestReward(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const {
    /* XP2 assembly
    0x26a7b60: push   rbp
    0x26a7b61: push   r15
    0x26a7b63: push   r14
    0x26a7b65: push   r13
    0x26a7b67: push   r12
    0x26a7b69: push   rbx
    0x26a7b6a: push   rax
    0x26a7b6b: mov    r12d,ecx
    0x26a7b6e: mov    r13d,edx
    0x26a7b71: mov    ebp,esi
    0x26a7b73: mov    r15,rdi
    0x26a7b76: lea    rsi,[rip+0x7551d5]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26a7b7d: mov    QWORD PTR [rsp],r8
    0x26a7b81: mov    rdi,r8
    0x26a7b84: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26a7b89: lea    r14,[r15+0xd8]
    0x26a7b90: mov    rdi,r14
    0x26a7b93: call   1f70b50 <eastl::vector<GameCore::Quests::QuestData, eastl::allocator>::begin() const@plt>
    0x26a7b98: mov    rbx,rax
    0x26a7b9b: mov    rdi,r14
    0x26a7b9e: call   1eaccb0 <eastl::vector<GameCore::Quests::QuestData, eastl::allocator>::end() const@plt>
    0x26a7ba3: cmp    rbx,rax
    0x26a7ba6: je     26a7bd9
    0x26a7ba8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26a7bb0: cmp    DWORD PTR [rbx],0x1
    0x26a7bb3: jne    26a7bd0
    0x26a7bb5: cmp    DWORD PTR [rbx+0x8],ebp
    0x26a7bb8: jne    26a7bd0
    0x26a7bba: cmp    DWORD PTR [rbx+0x4],r13d
    0x26a7bbe: jne    26a7bd0
    0x26a7bc0: cmp    DWORD PTR [rbx+0xc],r12d
    0x26a7bc4: je     26a7be8
    0x26a7bc6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26a7bd0: add    rbx,0x24
    0x26a7bd4: cmp    rax,rbx
    0x26a7bd7: jne    26a7bb0
    0x26a7bd9: add    rsp,0x8
    0x26a7bdd: pop    rbx
    0x26a7bde: pop    r12
    0x26a7be0: pop    r13
    0x26a7be2: pop    r14
    0x26a7be4: pop    r15
    0x26a7be6: pop    rbp
    0x26a7be7: ret
    0x26a7be8: add    r15,0x128
    0x26a7bef: mov    rdi,r15
    0x26a7bf2: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a7bf7: mov    rdi,rax
    0x26a7bfa: call   1f8a820 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26a7bff: mov    rbp,rax
    0x26a7c02: mov    rdi,r15
    0x26a7c05: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a7c0a: mov    rdi,rax
    0x26a7c0d: call   1eda480 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26a7c12: mov    rdi,rbp
    0x26a7c15: mov    rsi,rax
    0x26a7c18: mov    edx,r12d
    0x26a7c1b: call   26a7c60 <std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const* eastl::find_if<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, GameCore::Quests::Manager::GetActiveQuestReward(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const::$_2>(std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > const*, GameCore::Quests::Manager::GetActiveQuestReward(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const::$_2)>
    0x26a7c20: mov    rbp,rax
    0x26a7c23: mov    rdi,r15
    0x26a7c26: call   1f72170 <GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::get() const@plt>
    0x26a7c2b: mov    rdi,rax
    0x26a7c2e: call   1eda480 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26a7c33: cmp    rbp,rax
    0x26a7c36: je     26a7bd9
    0x26a7c38: mov    rdi,QWORD PTR [rbp+0x0]
    0x26a7c3c: test   rdi,rdi
    0x26a7c3f: je     26a7bd9
    0x26a7c41: mov    rax,QWORD PTR [rdi]
    0x26a7c44: mov    rax,QWORD PTR [rax+0x28]
    0x26a7c48: mov    rsi,rbx
    0x26a7c4b: mov    rdx,QWORD PTR [rsp]
    0x26a7c4f: add    rsp,0x8
    0x26a7c53: pop    rbx
    0x26a7c54: pop    r12
    0x26a7c56: pop    r13
    0x26a7c58: pop    r14
    0x26a7c5a: pop    r15
    0x26a7c5c: pop    rbp
    0x26a7c5d: jmp    rax
    */
    throw "TODO: reconstruct 0x26a7b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::QuestData
// XP2 pending 0x2c9aa80
AutoVariableString GameCore::Quests::QuestData::toString() const {
    /* XP2 assembly
    0x2c9aa80: push   r15
    0x2c9aa82: push   r14
    0x2c9aa84: push   r12
    0x2c9aa86: push   rbx
    0x2c9aa87: push   rax
    0x2c9aa88: mov    rbx,rsi
    0x2c9aa8b: mov    r14,rdi
    0x2c9aa8e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c9aa93: mov    esi,0x100
    0x2c9aa98: mov    rdi,r14
    0x2c9aa9b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c9aaa0: mov    edx,DWORD PTR [rbx]
    0x2c9aaa2: mov    ecx,DWORD PTR [rbx+0x4]
    0x2c9aaa5: mov    r8d,DWORD PTR [rbx+0x8]
    0x2c9aaa9: mov    r9d,DWORD PTR [rbx+0xc]
    0x2c9aaad: mov    r10d,DWORD PTR [rbx+0x10]
    0x2c9aab1: mov    r11d,DWORD PTR [rbx+0x14]
    0x2c9aab5: mov    r15d,DWORD PTR [rbx+0x18]
    0x2c9aab9: mov    r12d,DWORD PTR [rbx+0x1c]
    0x2c9aabd: mov    ebx,DWORD PTR [rbx+0x20]
    0x2c9aac0: sub    rsp,0x8
    0x2c9aac4: lea    rsi,[rip+0x2de749]        # 2f79214 <Serialization::CurrentVersion+0x4>
    0x2c9aacb: mov    eax,0x0
    0x2c9aad0: mov    rdi,r14
    0x2c9aad3: push   rbx
    0x2c9aad4: push   r12
    0x2c9aad6: push   r15
    0x2c9aad8: push   r11
    0x2c9aada: push   r10
    0x2c9aadc: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c9aae1: add    rsp,0x30
    0x2c9aae5: mov    rax,r14
    0x2c9aae8: add    rsp,0x8
    0x2c9aaec: pop    rbx
    0x2c9aaed: pop    r12
    0x2c9aaef: pop    r14
    0x2c9aaf1: pop    r15
    0x2c9aaf3: ret
    0x2c9aaf4: mov    rbx,rax
    0x2c9aaf7: mov    rdi,r14
    0x2c9aafa: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c9aaff: mov    rdi,rbx
    0x2c9ab02: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c9aa80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CommemorationAvailable
// XP2 pending 0x2d2ad80
c6::quests::CommemorationAvailable::~CommemorationAvailable() {
    /* XP2 assembly
    0x2d2ad80: push   rbx
    0x2d2ad81: mov    rbx,rdi
    0x2d2ad84: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2ad89: mov    rdi,rbx
    0x2d2ad8c: pop    rbx
    0x2d2ad8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2ad80";
}
// XP2 pending 0x2d2abf0
c6::quests::CommemorationAvailable::CommemorationAvailable() {
    /* XP2 assembly
    0x2d2abf0: push   rbx
    0x2d2abf1: mov    rbx,rdi
    0x2d2abf4: mov    esi,0x403ba153
    0x2d2abf9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2abfe: mov    rax,QWORD PTR [rip+0xdede23]        # 3b18a28 <vtable for GameCore::Reporting::Notification::CommemorationAvailable+0x235c8>
    0x2d2ac05: add    rax,0x10
    0x2d2ac09: mov    QWORD PTR [rbx],rax
    0x2d2ac0c: pop    rbx
    0x2d2ac0d: ret
    */
    throw "TODO: reconstruct 0x2d2abf0";
}
// XP2 pending 0x2d2acc0
void c6::quests::CommemorationAvailable::Register() {
    /* XP2 assembly
    0x2d2acc0: push   rax
    0x2d2acc1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2acc6: mov    rcx,QWORD PTR [rax]
    0x2d2acc9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2acd0: mov    rdx,QWORD PTR [rip+0xde84e9]        # 3b131c0 <GameCore::Reporting::Notification::CommemorationAvailable::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde8520>
    0x2d2acd7: mov    esi,0x403ba153
    0x2d2acdc: mov    rdi,rax
    0x2d2acdf: pop    rax
    0x2d2ace0: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2acc0";
}
// XP2 pending 0x2d2aca0
GameCore::Reporting::Notification::Instance * c6::quests::CommemorationAvailable::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2aca0: mov    eax,edx
    0x2d2aca2: mov    ecx,esi
    0x2d2aca4: mov    edx,edi
    0x2d2aca6: lea    rdi,[rip+0x53]        # 2d2ad00 <GameCore::Reporting::Notification::CommemorationAvailable::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2acad: lea    rsi,[rip+0xedc8cc]        # 3c07580 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2acb4: xor    r9d,r9d
    0x2d2acb7: mov    r8d,eax
    0x2d2acba: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2aca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement
// XP2 pending 0x26ab970
GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x26ab970: mov    QWORD PTR [rdi],0x0
    0x26ab977: ret
    */
    throw "TODO: reconstruct 0x26ab970";
}
// XP2 pending 0x26abaf0
GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement & source) {
    /* XP2 assembly
    0x26abaf0: mov    eax,DWORD PTR [rsi]
    0x26abaf2: mov    DWORD PTR [rdi],eax
    0x26abaf4: mov    eax,DWORD PTR [rsi+0x4]
    0x26abaf7: mov    DWORD PTR [rdi+0x4],eax
    0x26abafa: ret
    */
    throw "TODO: reconstruct 0x26abaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount
// XP2 pending 0x2435f90
c6::quests::AdjustPlayerAlwaysAllowCommemorationQuestCount::~AdjustPlayerAlwaysAllowCommemorationQuestCount() {
    /* XP2 assembly
    0x2435f90: push   rbx
    0x2435f91: mov    rbx,rdi
    0x2435f94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435f99: mov    rdi,rbx
    0x2435f9c: pop    rbx
    0x2435f9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435f90";
}
// XP2 pending 0x2586010
c6::quests::AdjustPlayerAlwaysAllowCommemorationQuestCount::AdjustPlayerAlwaysAllowCommemorationQuestCount() {
    /* XP2 assembly
    0x2586010: push   rbx
    0x2586011: mov    rbx,rdi
    0x2586014: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2586019: mov    rax,QWORD PTR [rip+0x1586a20]        # 3b0ca40 <vtable for GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount+0xbaa28>
    0x2586020: add    rax,0x10
    0x2586024: mov    QWORD PTR [rbx],rax
    0x2586027: pop    rbx
    0x2586028: ret
    */
    throw "TODO: reconstruct 0x2586010";
}
// XP2 pending 0x23a5a70
const char * c6::quests::AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeName() {
    /* XP2 assembly
    0x23a5a70: lea    rax,[rip+0xaf8a59]        # 2e9e4d0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8da0>
    0x23a5a77: ret
    */
    throw "TODO: reconstruct 0x23a5a70";
}
// XP2 pending 0x23a5a80
void c6::quests::AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5a80: ret
    */
    throw "TODO: reconstruct 0x23a5a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest
// XP2 pending 0x23b7240
c6::requirements::PlayerAlwaysAllowedCommemorationQuest::~PlayerAlwaysAllowedCommemorationQuest() {
    /* XP2 assembly
    0x23b7240: push   r15
    0x23b7242: push   r14
    0x23b7244: push   rbx
    0x23b7245: mov    rbx,rdi
    0x23b7248: mov    rax,QWORD PTR [rip+0x1762731]        # 3b19980 <vtable for GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest+0xe6ec0>
    0x23b724f: add    rax,0x10
    0x23b7253: mov    QWORD PTR [rbx],rax
    0x23b7256: lea    r14,[rbx+0x88]
    0x23b725d: mov    rdi,r14
    0x23b7260: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b7265: mov    rdi,r14
    0x23b7268: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b726d: mov    rdi,rbx
    0x23b7270: pop    rbx
    0x23b7271: pop    r14
    0x23b7273: pop    r15
    0x23b7275: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b727a: mov    r15,rax
    0x23b727d: mov    rdi,r14
    0x23b7280: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7285: mov    rdi,rbx
    0x23b7288: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b728d: mov    rdi,r15
    0x23b7290: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b7240";
}
// XP2 pending 0x23b72a0
c6::requirements::PlayerAlwaysAllowedCommemorationQuest::~PlayerAlwaysAllowedCommemorationQuest() {
    /* XP2 assembly
    0x23b72a0: push   rbx
    0x23b72a1: mov    rbx,rdi
    0x23b72a4: call   1e62760 <GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest::~PlayerAlwaysAllowedCommemorationQuest()@plt>
    0x23b72a9: mov    rdi,rbx
    0x23b72ac: pop    rbx
    0x23b72ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b72a0";
}
// XP2 pending 0x23b7170
const char * c6::requirements::PlayerAlwaysAllowedCommemorationQuest::GetTypeName() {
    /* XP2 assembly
    0x23b7170: lea    rax,[rip+0xae8cde]        # 2e9fe55 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa725>
    0x23b7177: ret
    */
    throw "TODO: reconstruct 0x23b7170";
}
// XP2 pending 0x23b7180
void c6::requirements::PlayerAlwaysAllowedCommemorationQuest::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b7180: ret
    */
    throw "TODO: reconstruct 0x23b7180";
}
#endif // XP2 scaffold
