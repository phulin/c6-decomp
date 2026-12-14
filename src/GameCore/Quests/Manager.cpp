#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Quests/Manager.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/WorldTurn.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace Simulation::Quests {
namespace {

constexpr std::array names{
    "QUEST_CONVERT_CAPITAL_TO_RELIGION", "QUEST_SEND_TRADE_ROUTE",
    "QUEST_CLEAR_BARBARIAN_CAMP", "QUEST_TRAIN_UNIT_TYPE", "QUEST_ZONE_DISTRICT_TYPE",
    "QUEST_TRIGGER_TECH_BOOST", "QUEST_TRIGGER_CIVIC_BOOST", "QUEST_RECRUIT_GREAT_PERSON_CLASS"
};

Hash quest_hash(Kind kind) {
    return GameCore::Utilities::MakeHash(names.at(static_cast<std::size_t>(kind)));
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

Id select_target(std::vector<Id> choices, GameCore::Random& gameplay) {
    return choices.empty() ? none : RemoveAtRandom(choices, gameplay);
}

bool matches(const Quest& q, Id type, Id actor, Id target) {
    return q.type == type && q.actor == actor && q.primary == target;
}

} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b5ccc0
Quests::Quests() = default;

// Linux XP2 RVA 0x2b5cc30
void Quests::Initialize(const Simulation::Influence::Player& owner, bool participant) {
    parent = &owner;
    archive_id = participant ? 0x1e0000u | static_cast<std::uint16_t>(GetPlayer().id) : 0xffffffffu;
}

// Linux XP2 RVA 0x2b5cd20
void Quests::Reset() {}

// Linux XP2 RVA 0x2b5cd30
void Quests::Uninitialize() {
    archive_id = 0xffffffffu;
}

// Linux XP2 RVA 0x2b5cdb0
const Simulation::Influence::Player& Quests::GetPlayer() const {
    if (!parent) throw std::logic_error("unbound player quests");
    return *parent;
}

// Linux XP2 RVA 0x2b5cd40
void Quests::DoTurn() {}

// Linux XP2 RVA 0x2b5cd50
bool Quests::CanProposeQuests() const {
    return Simulation::Influence::CanReceiveInfluence(GetPlayer());
}

// Linux XP2 RVA 0x2b5cd70
bool Quests::CanCompleteQuests() const {
    return Simulation::Influence::CanGiveInfluence(GetPlayer());
}

} // namespace GameCore::Player

namespace Simulation::Quests {

// Linux XP2 RVA 0x2c9aa60
Quest NewQuest() {
    return {0, none, none, none, none, none, none, none, none};
}

// Linux XP2 RVA 0x26a8d20
Id RemoveAtRandom(std::vector<Id>& choices, GameCore::Random& gameplay) {
    if (choices.empty()) throw std::invalid_argument("empty quest choices");
    return GameCore::Utilities::WeightedVector<Id, 1>::RemoveAtRandom(choices, gameplay);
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

}

namespace GameCore::Quests {

// Linux XP2 RVA 0x26a6f80
Manager::Manager(Simulation::World::Quests& storage, GameCore::Random& random, Simulation::Influence::EnvoyEffects& effects)
    : records(storage), gameplay(random), envoys(effects) {
    records.current.clear();
    records.completed.clear();
}

// Linux XP2 RVA 0x26a6e50
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    const auto* slot = dynamic_cast<const Simulation::Components::QuestsComponent*>(
        game.GetComponentByIndex(game.quests_index));
    return slot ? &slot->manager : nullptr;
}

// Linux XP2 RVA 0x26a8d10
Simulation::Components::Game* Manager::EditParent() { return parent; }

// Linux XP2 RVA 0x2c958b0
std::vector<Simulation::World::Quest>& Manager::GetCurrentQuestData() { return records.current; }

// Linux XP2 RVA 0x22f5950
std::uint32_t Manager::size() const { return static_cast<std::uint32_t>(definitions.size()); }

// Linux XP2 RVA 0x26ab520
std::uint32_t Manager::GetCount() const { return size(); }

GameCore::Game::Signals* Manager::game_signals() {
    auto* game = EditParent();
    return game && game->state ? game->state->game.signals.get() : nullptr;
}

// Convenience input for fixtures with a known collection order.
void Manager::Initialize(std::vector<Simulation::Quests::Kind> collection) {
    std::vector<Simulation::Quests::Hash> hashes;
    for (const auto kind : collection) hashes.push_back(Simulation::Quests::quest_hash(kind));
    Initialize(std::move(hashes), game_present, parent);
}

// Linux XP2 RVA 0x26a7280
void Manager::Initialize(std::vector<Simulation::Quests::Hash> collection, bool present, Simulation::Components::Game* owner) {
    parent = owner;
    game_present = present;
    definitions = std::move(collection);
    Reset();
    std::array<Simulation::Quests::Id, Simulation::Quests::names.size()> types;
    for (std::size_t i = 0; i < types.size(); ++i)
        types[i] = GetIndex(GameCore::Utilities::MakeHash(Simulation::Quests::names[i]));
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

Simulation::Quests::Id Manager::GetIndex(Simulation::Quests::Hash type) const {
    return GetTypeIndex(type);
}

// Linux XP2 RVA 0x2958ff0
Simulation::Quests::Id Manager::GetTypeIndex(Simulation::Quests::Hash type) const {
    if (type < size()) return static_cast<Simulation::Quests::Id>(type);
    if (!Simulation::IsHash(type)) return Simulation::Quests::none;
    const auto* found = Find(type);
    return found ? static_cast<Simulation::Quests::Id>(found - definitions.data()) : Simulation::Quests::none;
}

// Linux XP2 RVA 0x295cda0
const Simulation::Quests::Hash* Manager::Find(Simulation::Quests::Hash type) const {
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

void Manager::register_quest(Simulation::Quests::Id type, Simulation::Quests::Kind kind) {
    if (type < 0 || static_cast<std::size_t>(type) > logic.size()) return;
    // IndexList has a separate default element for out-of-range indices.
    auto& slot = static_cast<std::size_t>(type) == logic.size() ? fallback : logic[type];
    switch (kind) {
    case Simulation::Quests::Kind::train_unit: slot = std::make_unique<Simulation::Quests::TrainUnitType>(); break;
    case Simulation::Quests::Kind::tech_boost: slot = std::make_unique<Simulation::Quests::TriggerTechBoost>(); break;
    case Simulation::Quests::Kind::civic_boost: slot = std::make_unique<Simulation::Quests::TriggerCivicBoost>(); break;
    default: slot = std::make_unique<Simulation::Quests::Registration>(kind); break;
    }
    SubscribeQuest(*slot);
}

// Linux XP2 RVA 0x26a8510
void Manager::AllocateAndRegisterConversion(Simulation::Quests::Id type) { register_quest(type, Simulation::Quests::Kind::conversion); }

// Linux XP2 RVA 0x26a85e0
void Manager::AllocateAndRegisterTradeRoute(Simulation::Quests::Id type) { register_quest(type, Simulation::Quests::Kind::trade_route); }

// Linux XP2 RVA 0x26a86b0
void Manager::AllocateAndRegisterCamp(Simulation::Quests::Id type) { register_quest(type, Simulation::Quests::Kind::clear_camp); }

// Linux XP2 RVA 0x26a8780
void Manager::AllocateAndRegisterUnit(Simulation::Quests::Id type) { register_quest(type, Simulation::Quests::Kind::train_unit); }

// Linux XP2 RVA 0x26a8850
void Manager::AllocateAndRegisterDistrict(Simulation::Quests::Id type) { register_quest(type, Simulation::Quests::Kind::district); }

// Linux XP2 RVA 0x26a8920
void Manager::AllocateAndRegisterTechBoost(Simulation::Quests::Id type) { register_quest(type, Simulation::Quests::Kind::tech_boost); }

// Linux XP2 RVA 0x26a89f0
void Manager::AllocateAndRegisterCivicBoost(Simulation::Quests::Id type) { register_quest(type, Simulation::Quests::Kind::civic_boost); }

// Linux XP2 RVA 0x26a8ac0
void Manager::AllocateAndRegisterGreatPerson(Simulation::Quests::Id type) { register_quest(type, Simulation::Quests::Kind::great_person); }

// Linux XP2 RVA 0x2c94f80
void Manager::SubscribeQuest(Simulation::Quests::Registration& quest) {
    quest.Clear();
    auto* live = game_signals();
    if (live) {
        quest.handles[0] = live->war_declared.Subscribe(
            [this, kind = quest.kind](Simulation::Quests::Id a, Simulation::Quests::Id b, Simulation::Quests::Hash, bool) { OnWarDeclared(kind, a, b); });
    } else {
        quest.handles[0] = signals.war.Subscribe(
            [this, kind = quest.kind](Simulation::Quests::Id a, Simulation::Quests::Id b) { OnWarDeclared(kind, a, b); });
    }
    quest.handles[1] = (live ? live->player_destroyed : signals.destroyed).Subscribe(
        [this, kind = quest.kind](Simulation::Quests::Id player) { OnPlayerDestroyed(kind, player); });
    switch (quest.kind) {
    case Simulation::Quests::Kind::conversion: SubscribeConversion(quest); break;
    case Simulation::Quests::Kind::trade_route: SubscribeTradeRoute(quest); break;
    case Simulation::Quests::Kind::clear_camp: SubscribeCamp(quest); break;
    case Simulation::Quests::Kind::train_unit: SubscribeUnit(quest); break;
    case Simulation::Quests::Kind::district: SubscribeDistrict(quest); break;
    case Simulation::Quests::Kind::tech_boost: SubscribeTechBoost(quest); break;
    case Simulation::Quests::Kind::civic_boost: SubscribeCivicBoost(quest); break;
    case Simulation::Quests::Kind::great_person: SubscribeGreatPerson(quest); break;
    }
}

// Linux XP2 RVA 0x2c96590
void Manager::SubscribeConversion(Simulation::Quests::Registration& quest) {
    quest.Clear(2);
    quest.handles[2] = signals.religion.Subscribe(
        [this](Simulation::Quests::Id owner, bool capital, Simulation::Quests::Id religion) { OnCityChangesReligion(owner, capital, religion); });
}

// Linux XP2 RVA 0x2c978a0
void Manager::SubscribeTradeRoute(Simulation::Quests::Registration& quest) {
    quest.Clear(2);
    if (auto* live = game_signals()) {
        quest.handles[2] = live->route_started.Subscribe(
            [this](Simulation::WorkerCityID from, Simulation::WorkerCityID to) { OnTradeRouteStarted(from.owner, to.owner); });
        return;
    }
    quest.handles[2] = signals.trade_route.Subscribe(
        [this](Simulation::Quests::Id from, Simulation::Quests::Id to) { OnTradeRouteStarted(from, to); });
}

// Linux XP2 RVA 0x2c95e50
void Manager::SubscribeCamp(Simulation::Quests::Registration& quest) {
    quest.Clear(2);
    if (auto* live = game_signals()) {
        quest.handles[2] = live->improvement_destroyed_by_unit.Subscribe(
            [this](Simulation::Quests::Id type, const GameCore::Unit::Instance* unit) {
                if (unit) OnImprovementDestroyedByUnit(type, unit->GetOwner(), unit->GetLocation());
            });
        return;
    }
    quest.handles[2] = signals.improvement.Subscribe(
        [this](Simulation::Quests::Id type, Simulation::Quests::Id owner, Simulation::PlotCoord location) { OnImprovementDestroyedByUnit(type, owner, location); });
}

// Linux XP2 RVA 0x2c97f60
void Manager::SubscribeUnit(Simulation::Quests::Registration& quest) {
    quest.Clear(2);
    auto* live = game_signals();
    if (live) {
        quest.handles[2] = live->unit_created.Subscribe(
            [this](const GameCore::Unit::Instance* unit, const GameCore::City::Instance*) {
                if (unit) OnUnitCreated(unit->GetOwner(), unit->GetType());
            });
    } else {
        quest.handles[2] = signals.unit.Subscribe([this](Simulation::Quests::Id actor, Simulation::Quests::Id unit) { OnUnitCreated(actor, unit); });
    }
    quest.handles[3] = (live ? live->tech_researched : signals.technology).Subscribe(
        [this](Simulation::Quests::Id actor, Simulation::Quests::Id tech) { OnTrainUnitTechnologyResearched(actor, tech); });
    quest.handles[4] = (live ? live->civic_culturevated : signals.civic).Subscribe(
        [this](Simulation::Quests::Id actor, Simulation::Quests::Id civic) { OnTrainUnitCivicCulturevated(actor, civic); });
}

// Linux XP2 RVA 0x2c9a240
void Manager::SubscribeDistrict(Simulation::Quests::Registration& quest) {
    quest.Clear(2);
    if (auto* live = game_signals(); live && live->build) {
        quest.handles[2] = live->district_constructed.Subscribe(
            [this, live](const Simulation::DistrictWork* district, bool) {
                if (district) OnDistrictConstructed(district->GetOwner(live->build->yields),
                                                     district->GetType());
            });
        return;
    }
    quest.handles[2] = signals.district.Subscribe(
        [this](Simulation::Quests::Id actor, Simulation::Quests::Id district) { OnDistrictConstructed(actor, district); });
}

// Linux XP2 RVA 0x2c998f0
void Manager::SubscribeTechBoost(Simulation::Quests::Registration& quest) {
    quest.Clear(2);
    auto* live = game_signals();
    quest.handles[2] = (live ? live->tech_researched : signals.technology).Subscribe(
        [this](Simulation::Quests::Id actor, Simulation::Quests::Id tech) { OnTechnologyResearched(actor, tech); });
    quest.handles[3] = signals.tech_boost.Subscribe(
        [this](Simulation::Quests::Id actor, Simulation::Quests::Id tech) { OnTechnologyBoosted(actor, tech); });
}

// Linux XP2 RVA 0x2c98fc0
void Manager::SubscribeCivicBoost(Simulation::Quests::Registration& quest) {
    quest.Clear(2);
    auto* live = game_signals();
    quest.handles[2] = (live ? live->civic_culturevated : signals.civic).Subscribe(
        [this](Simulation::Quests::Id actor, Simulation::Quests::Id civic) { OnCivicCulturevated(actor, civic); });
    quest.handles[3] = signals.civic_boost.Subscribe(
        [this](Simulation::Quests::Id actor, Simulation::Quests::Id civic) { OnCivicBoosted(actor, civic); });
}

// Linux XP2 RVA 0x2c96c40
void Manager::SubscribeGreatPerson(Simulation::Quests::Registration& quest) {
    quest.Clear(2);
    auto* live = game_signals();
    if (!live && people && people->parent) live = people->parent->signals.get();
    if (live) {
        quest.handles[2] = live->great_person_created.Subscribe(
            [this](const GameCore::Unit::Instance* unit, Simulation::Quests::Id, Simulation::Quests::Id, Simulation::Quests::Id) {
                if (unit) OnGreatPersonCreated(unit->GetOwner(), unit->IsGreatPerson(),
                                                unit->GetGreatPerson().person_class);
            });
    } else {
        quest.handles[2] = signals.great_person.Subscribe(
            [this](Simulation::Quests::Id owner, bool person, Simulation::Quests::Id type) { OnGreatPersonCreated(owner, person, type); });
    }
}

// Linux XP2 RVA 0x26a7460
void Manager::SubscribeToSignals() {
    if (world_builder || !game_present) return;
    manager_listeners.Clear();
    auto* live = game_signals();
    manager_listeners.handles[0] = (live ? live->players_met : signals.met).Subscribe(
        [this](Simulation::Quests::Id a, Simulation::Quests::Id b) { OnPlayersMet(a, b); });
    if (parent) game_eras = parent->GetComponentByName("GameEras") != nullptr;
    meeting_signal = true;
    era_signal = game_eras ? Simulation::Quests::EraSignal::game : Simulation::Quests::EraSignal::player;
    if (game_eras) {
        manager_listeners.handles[2] = (live ? live->game_era_changed : signals.game_era).Subscribe(
            [this](Simulation::Quests::Id previous, Simulation::Quests::Id next) { OnGameEraChanged(previous, next); });
    } else {
        manager_listeners.handles[1] = (live ? live->player_era_changed : signals.player_era).Subscribe(
            [this](Simulation::Quests::Id actor, Simulation::Quests::Id previous, Simulation::Quests::Id next) { OnPlayerChangeEra(actor, previous, next); });
    }
}

// Linux XP2 RVA 0x26a76c0
void Manager::UnsubscribeFromSignals() {
    if (world_builder) return;
    manager_listeners.Clear();
    meeting_signal = false;
    era_signal = Simulation::Quests::EraSignal::disabled;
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
Simulation::Quests::Id Manager::GetType(Simulation::Quests::Kind kind) const {
    const auto* found = Find(Simulation::Quests::quest_hash(kind));
    return found ? static_cast<Simulation::Quests::Id>(found - definitions.data()) : Simulation::Quests::none;
}

// Linux XP2 RVA 0x26a77d0
bool Manager::HasActiveQuestFromPlayer(Simulation::Quests::Id actor, Simulation::Quests::Id client, Simulation::Quests::Id type) const {
    return std::ranges::any_of(records.current, [&](const Simulation::World::Quest& q) {
        return q.state == 1 && q.actor == actor && q.client == client && q.type == type;
    });
}

// Linux XP2 RVA 0x26a7850
Simulation::Quests::Id Manager::CountActiveQuestsFromPlayer(Simulation::Quests::Id actor, Simulation::Quests::Id client) const {
    return static_cast<Simulation::Quests::Id>(std::ranges::count_if(records.current, [&](const Simulation::World::Quest& q) {
        return q.state == 1 && q.actor == actor && q.client == client;
    }));
}

// Linux XP2 RVA 0x26a81b0
bool Manager::MatchesType(Simulation::Quests::Id type, const std::unique_ptr<Simulation::Quests::Registration>& quest) const {
    return quest && GetType(quest->kind) == type;
}

// Linux XP2 RVA 0x26a7cb0
void Manager::AttemptNewQuests(Simulation::Quests::Id client, Simulation::Quests::Id actor) {
    if (CountActiveQuestsFromPlayer(actor, client) >= 1) return;
    Simulation::Quests::Id latest = std::numeric_limits<Simulation::Quests::Id>::min();
    Simulation::Quests::Id previous = Simulation::Quests::none;
    for (const auto& q : records.completed) {
        if (q.client == client && q.actor == actor && q.completed > latest) {
            latest = q.completed;
            previous = q.type;
        }
    }
    std::vector<Simulation::Quests::Id> choices;
    for (const auto& quest : logic) {
        if (!quest) throw std::logic_error("unregistered quest definition");
        const auto kind = quest->kind;
        const auto type = GetType(kind);
        if (type != previous && IsValidToStartQuest(kind, client, actor)) choices.push_back(type);
    }
    if (choices.empty()) return;
    const auto type = Simulation::Quests::RemoveAtRandom(choices, gameplay);
    const auto it = std::ranges::find_if(logic, [&](const auto& quest) { return MatchesType(type, quest); });
    if (it == logic.end()) return;
    auto q = Simulation::Quests::NewQuest();
    const auto id = assigned;
    assigned = static_cast<Simulation::Quests::Id>(static_cast<std::uint32_t>(assigned) + 1u);
    StartQuest((*it)->kind, q, client, actor, id);
    GetCurrentQuestData().push_back(q);
}

// Linux XP2 RVA 0x26a7fc0
void Manager::OnPlayersMet(Simulation::Quests::Id first, Simulation::Quests::Id second) {
    if (first == Simulation::Quests::none || second == Simulation::Quests::none) return;
    AttemptNewQuests(first, second);
    AttemptNewQuests(second, first);
}

// Linux XP2 RVA 0x26a8030
void Manager::OnGameEraChanged(Simulation::Quests::Id, Simulation::Quests::Id) {
    const auto& roster = parent && parent->state ? parent->state->game.GetWasEverAliveIDs() : ever_alive;
    for (const auto client : roster)
        for (const auto actor : roster) AttemptNewQuests(client, actor);
}

// Linux XP2 RVA 0x26a80e0
void Manager::OnPlayerChangeEra(Simulation::Quests::Id actor, Simulation::Quests::Id, Simulation::Quests::Id) {
    const auto& roster = parent && parent->state ? parent->state->game.GetWasEverAliveIDs() : ever_alive;
    for (const auto client : roster) AttemptNewQuests(client, actor);
}

// Linux XP2 RVA 0x2c95230
bool Manager::IsValidToStartQuest(Simulation::Quests::Kind kind, Simulation::Quests::Id client, Simulation::Quests::Id actor) const {
    if (GetType(kind) == Simulation::Quests::none || client == actor || client == Simulation::Quests::none || actor == Simulation::Quests::none) return false;
    const auto& giver = players.at(client);
    const auto& receiver = players.at(actor);
    if (!giver.quests.GetPlayer().alive || !receiver.quests.GetPlayer().alive ||
        !giver.quests.CanProposeQuests() || !receiver.quests.CanCompleteQuests() ||
        !giver.met.test(actor) || giver.at_war.test(actor)) return false;
    switch (kind) {
    case Simulation::Quests::Kind::conversion: return IsConversionValid(client, actor);
    case Simulation::Quests::Kind::trade_route: return IsTradeRouteValid(client, actor);
    case Simulation::Quests::Kind::clear_camp: return IsAnyCampNearClient(client);
    case Simulation::Quests::Kind::train_unit: return IsAnyUnitValid(actor);
    case Simulation::Quests::Kind::district: return IsAnyDistrictValid(actor);
    case Simulation::Quests::Kind::tech_boost: return IsAnyTechBoostValid(actor);
    case Simulation::Quests::Kind::civic_boost: return IsAnyCivicBoostValid(actor);
    case Simulation::Quests::Kind::great_person: return IsAnyClassValid(actor);
    }
    return false;
}

// Linux XP2 RVA 0x2c95310
void Manager::StartQuest(Simulation::Quests::Kind kind, Simulation::World::Quest& q, Simulation::Quests::Id client, Simulation::Quests::Id actor, Simulation::Quests::Id id) {
    if (q.state != 0 || !IsValidToStartQuest(kind, client, actor)) return;
    q.state = 1;
    q.client = client;
    q.actor = actor;
    q.type = GetType(kind);
    q.id = id;
    q.started = parent && parent->state ? parent->state->game.GetCurrentGameTurn() : turn;
    switch (kind) {
    case Simulation::Quests::Kind::conversion: StartConversion(q, actor); break;
    case Simulation::Quests::Kind::trade_route:
    case Simulation::Quests::Kind::clear_camp: break;
    case Simulation::Quests::Kind::train_unit: StartTrainUnit(q, actor); break;
    case Simulation::Quests::Kind::district: StartDistrict(q, actor); break;
    case Simulation::Quests::Kind::tech_boost: StartTechBoost(q, actor); break;
    case Simulation::Quests::Kind::civic_boost: StartCivicBoost(q, actor); break;
    case Simulation::Quests::Kind::great_person: StartGreatPerson(q, actor); break;
    }
    if (report) report(q);
    if (notify) notify(q);
}

// All eight CompleteQuest_Impl methods give one free token through the actor.
// Linux XP2 RVA 0x2c97a70
void Manager::GiveQuestReward(const Simulation::World::Quest& q) {
    const auto& actor = players.at(q.actor);
    const auto& client = players.at(q.client);
    if (!actor.influence) throw std::logic_error("missing quest actor influence");
    const Simulation::Influence::Recipient recipient{
        client.quests.GetPlayer(), client.blocked_from, actor.met.test(q.client)};
    (void)actor.influence->GiveFreeTokenToPlayer(actor.quests.GetPlayer(), recipient, envoys);
}

// Linux XP2 RVA 0x2c95530
bool Manager::CompleteQuest(Simulation::World::Quest& q) {
    if (q.state != 1) return false;
    q.state = 2;
    q.completed = parent && parent->state ? parent->state->game.GetCurrentGameTurn() : turn;
    if (report) report(q);
    if (notify) notify(q);
    GiveQuestReward(q);
    return true;
}

// Linux XP2 RVA 0x2c95710
void Manager::CancelQuest(Simulation::World::Quest& q) {
    if (q.state != 1) return;
    q.state = 3;
    // Each registered CancelQuest_Impl immediately returns.
    if (report) report(q);
}

// Linux XP2 RVA 0x2c950f0
void Manager::OnWarDeclared(Simulation::Quests::Kind kind, Simulation::Quests::Id first, Simulation::Quests::Id second) {
    const auto type = GetType(kind);
    for (auto& q : GetCurrentQuestData()) {
        if (q.type == type && ((q.actor == first && q.client == second) ||
                               (q.client == first && q.actor == second))) CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c951a0
void Manager::OnPlayerDestroyed(Simulation::Quests::Kind kind, Simulation::Quests::Id player) {
    const auto type = GetType(kind);
    for (auto& q : GetCurrentQuestData())
        if (q.type == type && (q.actor == player || q.client == player)) CancelQuest(q);
}

// Linux XP2 RVA 0x2c97a20
bool Manager::IsTradeRouteValid(Simulation::Quests::Id client, Simulation::Quests::Id actor) const {
    return game_present && (!outgoing_routes || outgoing_routes(actor, client) == 0);
}

// Linux XP2 RVA 0x2c97960
void Manager::OnTradeRouteStarted(Simulation::Quests::Id origin_owner, Simulation::Quests::Id destination_owner) {
    if (origin_owner == Simulation::Quests::none || destination_owner == Simulation::Quests::none) return;
    const auto type = GetType(Simulation::Quests::Kind::trade_route);
    for (auto& q : GetCurrentQuestData())
        if (q.type == type && q.actor == origin_owner && q.client == destination_owner)
            CompleteQuest(q);
}

// Linux XP2 RVA 0x2c966f0
bool Manager::IsConversionValid(Simulation::Quests::Id client, Simulation::Quests::Id actor) const {
    const auto& p = players.at(actor);
    const auto& capital = players.at(client).capital;
    return p.created_religion && p.religion != Simulation::Quests::none && capital && capital->majority != p.religion;
}

// Linux XP2 RVA 0x2c96770
void Manager::StartConversion(Simulation::World::Quest& q, Simulation::Quests::Id actor) const {
    const auto religion = players.at(actor).religion;
    if (religion != Simulation::Quests::none) q.primary = religion;
}

// Linux XP2 RVA 0x2c96650
void Manager::OnCityChangesReligion(Simulation::Quests::Id owner, bool capital, Simulation::Quests::Id religion) {
    const auto type = GetType(Simulation::Quests::Kind::conversion);
    for (auto& q : GetCurrentQuestData())
        if (q.type == type && q.client == owner && capital && q.primary == religion)
            CompleteQuest(q);
}

// Linux XP2 RVA 0x2c961a0
Simulation::Quests::Id Manager::GetMaximumCampDistance() const {
    return 5;
}

// Linux XP2 RVA 0x2c961b0
Simulation::PlotCoord Manager::GetClientLocation(Simulation::Quests::Id client) const {
    const auto& capital = players.at(client).capital;
    return capital ? capital->location : Simulation::PlotCoord{-9999, -9999};
}

// Linux XP2 RVA 0x2c96030
bool Manager::IsAnyCampNearClient(Simulation::Quests::Id client) const {
    if (!map || camp == Simulation::Quests::none) return false;
    const auto center = GetClientLocation(client);
    if (!center.IsValid()) return false;
    bool found = false;
    map->IterateNeighbors(center.x, center.y, GetMaximumCampDistance(), [&](const GameCore::Map::IInstance::Plot* plot) {
        if (Simulation::Quests::valid(improvements, plot->index) && improvements[plot->index] == camp) found = true;
    });
    return found;
}

// Linux XP2 RVA 0x2c96130
bool Manager::IsCampNearClient(Simulation::Quests::Id client, Simulation::PlotCoord location) const {
    if (!map || camp == Simulation::Quests::none) return false;
    const auto center = GetClientLocation(client);
    return center.IsValid() && map->GetPlotDistance(map->GetPlotIndex(center),
        map->GetPlotIndex(location)) <= GetMaximumCampDistance();
}

// Linux XP2 RVA 0x2c95ef0
void Manager::OnImprovementDestroyedByUnit(Simulation::Quests::Id improvement, Simulation::Quests::Id owner, Simulation::PlotCoord location) {
    if (camp == Simulation::Quests::none || improvement != camp || !location.IsValid()) return;
    const auto type = GetType(Simulation::Quests::Kind::clear_camp);
    for (auto& q : GetCurrentQuestData()) {
        if (q.type != type) continue;
        if (q.actor == owner && IsCampNearClient(q.client, location)) CompleteQuest(q);
        else if (!IsAnyCampNearClient(q.client)) CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c99d10
bool Manager::IsTechBoostValid(Simulation::Quests::Id actor, Simulation::Quests::Id technology) const {
    const auto& p = players.at(actor);
    if (!techs || !p.techs || p.techs->HasTech(*techs, technology) ||
        p.techs->HasBoostBeenTriggered(*techs, technology) ||
        !Simulation::Quests::valid(techs->definitions, technology) ||
        std::ranges::find(techs->boosts, technology, &GameCore::Definition::Boost::technology) ==
            techs->boosts.end()) return false;
    const auto era = techs->definitions[technology].era;
    return era != Simulation::Quests::none && era == p.era;
}

// Linux XP2 RVA 0x2c99b50
bool Manager::IsAnyTechBoostValid(Simulation::Quests::Id actor) const {
    return techs && Simulation::Quests::any_valid(techs->definitions.size(),
        [&](Simulation::Quests::Id id) { return IsTechBoostValid(actor, id); });
}

// Linux XP2 RVA 0x2c99c50
std::vector<Simulation::Quests::Id> Manager::FindValidTechBoosts(Simulation::Quests::Id actor) const {
    return Simulation::Quests::collect(techs ? techs->definitions.size() : 0,
        [&](Simulation::Quests::Id id) { return IsTechBoostValid(actor, id); });
}

// Linux XP2 RVA 0x2c99bb0
void Manager::StartTechBoost(Simulation::World::Quest& q, Simulation::Quests::Id actor) {
    q.primary = Simulation::Quests::select_target(FindValidTechBoosts(actor), gameplay);
}

// Linux XP2 RVA 0x2c99a80
void Manager::OnTechnologyBoosted(Simulation::Quests::Id actor, Simulation::Quests::Id technology) {
    const auto type = GetType(Simulation::Quests::Kind::tech_boost);
    // This subscriber reacquires the current list after each successful award.
    std::size_t i = 0;
    while (i < GetCurrentQuestData().size()) {
        auto& q = GetCurrentQuestData()[i];
        if (Simulation::Quests::matches(q, type, actor, technology) && CompleteQuest(q)) i = 0;
        else ++i;
    }
}

// Linux XP2 RVA 0x2c999f0
void Manager::OnTechnologyResearched(Simulation::Quests::Id actor, Simulation::Quests::Id technology) {
    const auto type = GetType(Simulation::Quests::Kind::tech_boost);
    for (auto& q : GetCurrentQuestData())
        if (Simulation::Quests::matches(q, type, actor, technology)) CancelQuest(q);
}

// Linux XP2 RVA 0x2c993b0
bool Manager::IsCivicBoostValid(Simulation::Quests::Id actor, Simulation::Quests::Id civic) const {
    const auto& p = players.at(actor);
    if (!culture || !p.culture || p.culture->HasCivic(*culture, civic) ||
        p.culture->HasBoostBeenTriggered(*culture, civic) ||
        !Simulation::Quests::valid(culture->definitions, civic) ||
        std::ranges::find(culture->boosts, civic, &Simulation::Civics::Boost::civic) ==
            culture->boosts.end()) return false;
    const auto era = culture->definitions[civic].era;
    return era != Simulation::Quests::none && era == p.era;
}

// Linux XP2 RVA 0x2c991f0
bool Manager::IsAnyCivicBoostValid(Simulation::Quests::Id actor) const {
    return culture && Simulation::Quests::any_valid(culture->definitions.size(),
        [&](Simulation::Quests::Id id) { return IsCivicBoostValid(actor, id); });
}

// Linux XP2 RVA 0x2c992f0
std::vector<Simulation::Quests::Id> Manager::FindValidCivicBoosts(Simulation::Quests::Id actor) const {
    return Simulation::Quests::collect(culture ? culture->definitions.size() : 0,
        [&](Simulation::Quests::Id id) { return IsCivicBoostValid(actor, id); });
}

// Linux XP2 RVA 0x2c99250
void Manager::StartCivicBoost(Simulation::World::Quest& q, Simulation::Quests::Id actor) {
    q.primary = Simulation::Quests::select_target(FindValidCivicBoosts(actor), gameplay);
}

// Linux XP2 RVA 0x2c99150
void Manager::OnCivicBoosted(Simulation::Quests::Id actor, Simulation::Quests::Id civic) {
    const auto type = GetType(Simulation::Quests::Kind::civic_boost);
    for (auto& q : GetCurrentQuestData())
        if (Simulation::Quests::matches(q, type, actor, civic)) CompleteQuest(q);
}

// Linux XP2 RVA 0x2c990c0
void Manager::OnCivicCulturevated(Simulation::Quests::Id actor, Simulation::Quests::Id civic) {
    const auto type = GetType(Simulation::Quests::Kind::civic_boost);
    for (auto& q : GetCurrentQuestData())
        if (Simulation::Quests::matches(q, type, actor, civic)) CancelQuest(q);
}

// Linux XP2 RVA 0x2c984b0
bool Manager::IsUnitUpgradeAvailable(Simulation::Quests::Id actor, Simulation::Quests::Id unit) const {
    if (!Simulation::Quests::valid(units, unit)) return false;
    const auto& p = players.at(actor);
    for (const auto upgrade : units[unit].upgrades) {
        if (!Simulation::Quests::valid(units, upgrade)) continue;
        const auto& u = units[upgrade];
        const bool has_tech = u.tech == Simulation::Quests::none || (p.techs && techs && p.techs->HasTech(*techs, u.tech));
        const bool has_civic = u.civic == Simulation::Quests::none ||
            (p.culture && culture && p.culture->HasCivic(*culture, u.civic));
        if (has_tech && has_civic && Simulation::Quests::valid(p.trainable, upgrade) && p.trainable[upgrade])
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c98630
bool Manager::IsUnitValid(Simulation::Quests::Id actor, Simulation::Quests::Id unit) const {
    const auto& p = players.at(actor);
    if (!Simulation::Quests::valid(p.trainable, unit) || !p.trainable[unit] || !Simulation::Quests::valid(units, unit)) return false;
    const auto& u = units[unit];
    return u.can_train && (u.combat > 0 || u.ranged > 0 || u.bombard > 0) &&
        !IsUnitUpgradeAvailable(actor, unit) && u.prereq_era == p.era;
}

// Linux XP2 RVA 0x2c982f0
bool Manager::IsAnyUnitValid(Simulation::Quests::Id actor) const {
    return Simulation::Quests::any_valid(units.size(), [&](Simulation::Quests::Id id) { return IsUnitValid(actor, id); });
}

// Linux XP2 RVA 0x2c983f0
std::vector<Simulation::Quests::Id> Manager::FindValidUnits(Simulation::Quests::Id actor) const {
    return Simulation::Quests::collect(units.size(), [&](Simulation::Quests::Id id) { return IsUnitValid(actor, id); });
}

// Linux XP2 RVA 0x2c98350
void Manager::StartTrainUnit(Simulation::World::Quest& q, Simulation::Quests::Id actor) {
    q.primary = Simulation::Quests::select_target(FindValidUnits(actor), gameplay);
}

// Linux XP2 RVA 0x2c980e0
void Manager::OnUnitCreated(Simulation::Quests::Id actor, Simulation::Quests::Id unit) {
    const auto type = GetType(Simulation::Quests::Kind::train_unit);
    for (auto& q : GetCurrentQuestData())
        if (Simulation::Quests::matches(q, type, actor, unit)) CompleteQuest(q);
}

void Manager::cancel_upgraded_units(Simulation::Quests::Id actor) {
    if (actor == Simulation::Quests::none) return;
    const auto type = GetType(Simulation::Quests::Kind::train_unit);
    for (auto& q : GetCurrentQuestData())
        if (q.type == type && q.actor == actor && IsUnitUpgradeAvailable(actor, q.primary))
            CancelQuest(q);
}

// Linux XP2 RVA 0x2c98180
void Manager::OnTrainUnitTechnologyResearched(Simulation::Quests::Id actor, Simulation::Quests::Id) {
    cancel_upgraded_units(actor);
}

// Linux XP2 RVA 0x2c98230
void Manager::OnTrainUnitCivicCulturevated(Simulation::Quests::Id actor, Simulation::Quests::Id) {
    cancel_upgraded_units(actor);
}

// Linux XP2 RVA 0x2c9a550
bool Manager::IsDistrictValid(Simulation::Quests::Id actor, Simulation::Quests::Id district) const {
    const auto& p = players.at(actor);
    if (!Simulation::Quests::valid(p.zoneable, district) || !p.zoneable[district] || !Simulation::Quests::valid(districts, district))
        return false;
    const auto& d = districts[district];
    if (!d.specialty || d.prereq_era == Simulation::Quests::none ||
        Simulation::GreatPeople::GetMaxEra(eras, d.prereq_era, p.era) != p.era) return false;
    return d.max_per_player < 0 ||
        static_cast<float>(p.district_counts.at(district)) < d.max_per_player;
}

// Linux XP2 RVA 0x2c9a390
bool Manager::IsAnyDistrictValid(Simulation::Quests::Id actor) const {
    return Simulation::Quests::any_valid(districts.size(), [&](Simulation::Quests::Id id) { return IsDistrictValid(actor, id); });
}

// Linux XP2 RVA 0x2c9a490
std::vector<Simulation::Quests::Id> Manager::FindValidDistricts(Simulation::Quests::Id actor) const {
    return Simulation::Quests::collect(districts.size(), [&](Simulation::Quests::Id id) { return IsDistrictValid(actor, id); });
}

// Linux XP2 RVA 0x2c9a3f0
void Manager::StartDistrict(Simulation::World::Quest& q, Simulation::Quests::Id actor) {
    q.primary = Simulation::Quests::select_target(FindValidDistricts(actor), gameplay);
}

// Linux XP2 RVA 0x2c9a2e0
void Manager::OnDistrictConstructed(Simulation::Quests::Id actor, Simulation::Quests::Id district) {
    const auto type = GetType(Simulation::Quests::Kind::district);
    for (auto& q : GetCurrentQuestData())
        if (Simulation::Quests::matches(q, type, actor, district)) CompleteQuest(q);
}

// Linux XP2 RVA 0x2c96fa0
bool Manager::IsClassValid(Simulation::Quests::Id actor, Simulation::Quests::Id person_class) const {
    const auto& p = players.at(actor);
    if (!game_present || !people || !Simulation::Quests::valid(people->classes, person_class) || !p.points ||
        !people->CanEverEarnClass(*p.points, person_class, true)) return false;
    const auto era = people->GetAvailablePersonEraByClass(person_class);
    return p.era != Simulation::Quests::none && era != Simulation::Quests::none &&
        (Simulation::GreatPeople::GetMaxEra(people->eras, p.era, era) == p.era ||
         people->GetNextEra(p.era) == era);
}

// Linux XP2 RVA 0x2c96dd0
bool Manager::IsAnyClassValid(Simulation::Quests::Id actor) const {
    return people && Simulation::Quests::any_valid(people->classes.size(),
        [&](Simulation::Quests::Id id) { return IsClassValid(actor, id); });
}

// Linux XP2 RVA 0x2c96ed0
std::vector<Simulation::Quests::Id> Manager::FindValidClasses(Simulation::Quests::Id actor) const {
    return Simulation::Quests::collect(people ? people->classes.size() : 0,
        [&](Simulation::Quests::Id id) { return IsClassValid(actor, id); });
}

// Linux XP2 RVA 0x2c96e30
void Manager::StartGreatPerson(Simulation::World::Quest& q, Simulation::Quests::Id actor) {
    q.primary = Simulation::Quests::select_target(FindValidClasses(actor), gameplay);
}

// Linux XP2 RVA 0x2c96ce0
void Manager::OnGreatPersonCreated(Simulation::Quests::Id owner, bool great_person, Simulation::Quests::Id person_class) {
    if (owner == Simulation::Quests::none || !great_person || !game_present || !people) return;
    const auto type = GetType(Simulation::Quests::Kind::great_person);
    for (auto& q : GetCurrentQuestData()) {
        if (q.type != type) continue;
        if (q.actor == owner && q.primary == person_class) CompleteQuest(q);
        else if (!people->IsClassAvailable(q.primary)) CancelQuest(q);
    }
}

} // namespace GameCore::Quests

namespace Simulation::Quests {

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
Modifiers::Object CommemorationEffects::MakeObject(Id player, Id type) const {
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
    std::vector<Modifiers::Definition> selected;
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

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5a90
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Initialize(Simulation::Quests::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a5b10
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Apply(GameCore::Game::Eras& world, Simulation::Quests::Id player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerAlwaysAllowedCommemorationQuestCount(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a5b50
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Remove(GameCore::Game::Eras& world, Simulation::Quests::Id player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerAlwaysAllowedCommemorationQuestCount(player, static_cast<Simulation::Quests::Id>(0u - amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2acf0
void CommemorationAvailable::Unregister(PoolType& pool) {
    pool.Clear();
}

// Linux XP2 RVA 0x2d2ac40
bool CommemorationAvailable::IsExpired(const GameCore::Game::Eras& world) const {
    return !world.game.game_attached || world.GetPlayerNumAllowedCommemorations(player) <= 0;
}

// Linux XP2 RVA 0x2d2ac90
bool CommemorationAvailable::IsValidForPhase(const GameCore::Phase::Processor& turns) const {
    return turns.IsAllowTacticalCommands(player);
}

} // namespace GameCore::Reporting::Notification

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b7190
bool PlayerAlwaysAllowedCommemorationQuest::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = begun_.Subscribe(
        // Linux XP2 RVA 0x24117d0
        [this](std::int32_t type, std::int32_t player) { OnCommemorationBegun(type, player); });
    return true;
}

// Linux XP2 RVA 0x23b72c0
GameEffects::RequirementState PlayerAlwaysAllowedCommemorationQuest::Test() {
    const auto* player = ResolvePlayer(GetContext());
    const auto* game = queries_.game ? queries_.game(GetContext()) : nullptr;
    return player && game && game->game.game_attached &&
        game->IsPlayerAlwaysAllowedCommemorationQuest(player->player.id) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b7340
void PlayerAlwaysAllowedCommemorationQuest::OnCommemorationBegun(std::int32_t, std::int32_t player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && context->player.id == player) Invalidate();
}

} // namespace GameEffects::Requirements

namespace GameCore::Player {

// XP2 pending 0x2b341c0
void Quests::Destruct() {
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

} // namespace GameCore::Player

namespace GameCore::Quests {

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

} // namespace GameCore::Quests

namespace GameCore::Reporting::Notification {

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
GameCore::Reporting::Notification::Instance * CommemorationAvailable::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters) {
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

} // namespace GameCore::Reporting::Notification

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5a70
const char* AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALWAYS_ALLOW_COMMEMORATION_QUEST_COUNT"; }

// Linux XP2 RVA 0x23a5a80
void AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeInfo(GameEffects::TypeInfo&) {}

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

} // namespace GameEffects::Effects

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b7170
const char* PlayerAlwaysAllowedCommemorationQuest::GetTypeName() { return "REQUIREMENT_PLAYER_ALWAYS_ALLOWED_COMMEMORATION_QUEST"; }

// Linux XP2 RVA 0x23b7180
void PlayerAlwaysAllowedCommemorationQuest::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
