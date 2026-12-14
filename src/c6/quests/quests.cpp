#include "c6/weighted/utilities_weighted_vector.hpp"
#include "GameCore/index_list.hpp"
#include "c6/quests/quests.hpp"

#include "c6/builder/builder.hpp"
#include "c6/civics/civics.hpp"
#include "c6/eras/eras.hpp"
#include "c6/initialization/game_instance.hpp"
#include "c6/pillage.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/research/research.hpp"
#include "c6/initialization/starting_grants.hpp"
#include "c6/components/world_turn.hpp"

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
    return weighted::WeightedVector<Id, 1>::RemoveAtRandom(choices, gameplay);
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
    GameCore::IndexList<decltype(fallback)>::Reset(logic, fallback, [this] { return GetCount(); });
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

namespace c6::quests {

// XP2 pending 0x2b341c0
void PlayerQuests::Destruct() {
    /* XP2 assembly
    0x2b341c0: push   rbx
    0x2b341c1: mov    rbx,rdi
    0x2b341c4: lea    rdi,[rbx+0x98]
    0x2b341cb: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b341d0: mov    rdi,rbx
    0x2b341d3: pop    rbx
    0x2b341d4: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    ::xp2::unimplemented(0x2b341c0);
}

} // namespace c6::quests

namespace c6::quests {

// XP2 pending 0x26a6f10
GameCore::Quests::Manager * Manager::CreateComponent() {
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
    ::xp2::unimplemented(0x26a6f10);
}

// XP2 pending 0x26a71e0
// XP2 pending 0x26a7260
void Manager::Destruct() {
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
    /* XP2 assembly
    0x26a7260: push   rbx
    0x26a7261: mov    rbx,rdi
    0x26a7264: call   1ef37d0 <GameCore::Quests::Manager::~Manager()@plt>
    0x26a7269: mov    rdi,rbx
    0x26a726c: pop    rbx
    0x26a726d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x26a71e0);
}

// XP2 pending 0x26a78c0
void Manager::GetActiveQuestName(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const {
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
    ::xp2::unimplemented(0x26a78c0);
}

// XP2 pending 0x26a7a10
void Manager::GetActiveQuestDescription(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const {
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
    ::xp2::unimplemented(0x26a7a10);
}

// XP2 pending 0x26a7b60
void Manager::GetActiveQuestReward(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest, String::Basic & sText) const {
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
    ::xp2::unimplemented(0x26a7b60);
}

} // namespace c6::quests

namespace c6::quests {

// XP2 pending 0x2d2abf0
void CommemorationAvailable::Construct() {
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
    ::xp2::unimplemented(0x2d2abf0);
}

// XP2 pending 0x2d2aca0
GameCore::Reporting::Notification::Instance * CommemorationAvailable::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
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
    ::xp2::unimplemented(0x2d2aca0);
}

// XP2 pending 0x2d2acc0
void CommemorationAvailable::Register() {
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
    ::xp2::unimplemented(0x2d2acc0);
}

// XP2 pending 0x2d2ad80
void CommemorationAvailable::Destruct() {
    /* XP2 assembly
    0x2d2ad80: push   rbx
    0x2d2ad81: mov    rbx,rdi
    0x2d2ad84: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2ad89: mov    rdi,rbx
    0x2d2ad8c: pop    rbx
    0x2d2ad8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d2ad80);
}

} // namespace c6::quests

namespace c6::quests {

// XP2 pending 0x23a5a70
const char * AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeName() {
    /* XP2 assembly
    0x23a5a70: lea    rax,[rip+0xaf8a59]        # 2e9e4d0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8da0>
    0x23a5a77: ret
    */
    ::xp2::unimplemented(0x23a5a70);
}

// XP2 pending 0x23a5a80
void AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5a80: ret
    */
    ::xp2::unimplemented(0x23a5a80);
}

// XP2 pending 0x2435f90
void AdjustPlayerAlwaysAllowCommemorationQuestCount::Destruct() {
    /* XP2 assembly
    0x2435f90: push   rbx
    0x2435f91: mov    rbx,rdi
    0x2435f94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435f99: mov    rdi,rbx
    0x2435f9c: pop    rbx
    0x2435f9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2435f90);
}

// XP2 pending 0x2586010
void AdjustPlayerAlwaysAllowCommemorationQuestCount::Construct() {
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
    ::xp2::unimplemented(0x2586010);
}

} // namespace c6::quests

namespace c6::requirements {

// XP2 pending 0x23b7170
const char * PlayerAlwaysAllowedCommemorationQuest::GetTypeName() {
    /* XP2 assembly
    0x23b7170: lea    rax,[rip+0xae8cde]        # 2e9fe55 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa725>
    0x23b7177: ret
    */
    ::xp2::unimplemented(0x23b7170);
}

// XP2 pending 0x23b7180
void PlayerAlwaysAllowedCommemorationQuest::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b7180: ret
    */
    ::xp2::unimplemented(0x23b7180);
}

// XP2 pending 0x23b7240
// XP2 pending 0x23b72a0
void PlayerAlwaysAllowedCommemorationQuest::Destruct() {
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
    /* XP2 assembly
    0x23b72a0: push   rbx
    0x23b72a1: mov    rbx,rdi
    0x23b72a4: call   1e62760 <GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest::~PlayerAlwaysAllowedCommemorationQuest()@plt>
    0x23b72a9: mov    rdi,rbx
    0x23b72ac: pop    rbx
    0x23b72ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23b7240);
}

} // namespace c6::requirements
