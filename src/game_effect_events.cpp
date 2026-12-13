#include "c6/game_effect_events.hpp"

#include "c6/city_requirements.hpp"
#include "c6/diplomatic_collections.hpp"
#include "c6/effect_owners.hpp"
#include "c6/fortify.hpp"
#include "c6/great_activation.hpp"
#include "c6/player_events.hpp"
#include "c6/relations.hpp"

#include <set>

namespace c6::modifiers {

// Linux XP2 RVA 0x2335030
ObjectPool::ObjectPool() : live_{1}, temporary_{-1} {}

// Linux XP2 RVA 0x23350c0
Id ObjectPool::GetNextInstanceId() const { return live_.next; }

// Linux XP2 RVA 0x23350d0
void ObjectPool::SetNextInstanceId(Id id) { live_.next = id; }

// Linux XP2 RVA 0x23289f0
void ObjectPool::ClearObjects() {
    for (auto* index : {&live_, &temporary_}) {
        index->entries.clear();
        index->types.clear();
    }
}

// Linux XP2 RVA 0x23350e0
void ObjectPool::Trim() {
    for (auto* index : {&live_, &temporary_}) {
        for (auto& [_, objects] : index->types) {
            std::erase_if(objects,
                // Linux XP2 RVA 0x23f94b0
                [](const Weak& entry) { return entry.expired(); });
        }
    }
    for (auto* index : {&live_, &temporary_}) {
        std::erase_if(index->entries,
            // Linux XP2 RVA 0x23f94d0
            [](const auto& entry) { return entry.second.expired(); });
    }
}

// Linux XP2 RVA 0x23353a0
Object ObjectPool::Share(Object object) {
    auto& types = object->temporary ? temporary_.types : live_.types;
    if (const auto it = types.find(object->GetTypeId()); it != types.end()) {
        for (const auto& weak : it->second) {
            if (auto found = weak.lock(); found && found->Equal(*object)) return found;
        }
    }
    Append(object);
    return object;
}

// Linux XP2 RVA 0x2335530
void ObjectPool::Append(Object object) {
    auto& index = object->temporary ? temporary_ : live_;
    auto& entries = index.entries;
    auto& objects = index.types[object->GetTypeId()];
    if (entries.size() == entries.capacity() || objects.size() == objects.capacity()) Trim();
    const auto next = std::uint32_t(index.next);
    object->SetInstanceId(index.next);
    entries.emplace_back(Id(object->temporary ? 0u - next : next), object);
    objects.emplace_back(object);
    index.next = Id(object->temporary ? next - 1 : next + 1);
}

// Linux XP2 RVA 0x2335770
Object ObjectPool::FindObject(Id id) const {
    if (id == 0) return {};
    const auto& entries = (id < 0 ? temporary_ : live_).entries;
    const auto key = id < 0 ? Id(0u - std::uint32_t(id)) : id;
    const auto it = std::ranges::lower_bound(entries, key, {}, &Entries::value_type::first);
    return it == entries.end() || it->first != key ? Object{} : it->second.lock();
}

// Linux XP2 RVA 0x23357e0
const ObjectPool::Entries& ObjectPool::GetObjects() const { return live_.entries; }

// Linux XP2 RVA 0x23dfe20
void GameEventHandler::Listen(Unsubscribe handle) {
    handles_.push_back(std::move(handle));
}

GameEventHandler::~GameEventHandler() {
    for (auto it = handles_.rbegin(); it != handles_.rend(); ++it) (*it)();
}

// Linux XP2 RVA 0x238c0a0
Unsubscribe GameEventHandler::WhenUnitMoves(NotificationTarget key, Movement::Callback callback) {
    return unit_events_[key.GetBits()].Subscribe(std::move(callback));
}

// Linux XP2 RVA 0x23e7dd0
Unsubscribe GameEventHandler::WhenPlayerUnitMoves(Id player, Movement::Callback callback) {
    return player_events_[player].Subscribe(std::move(callback));
}

void GameEventHandler::BindMovement(Movement& moved) {
    Listen(moved.Subscribe(
        // Linux XP2 RVA 0x2419f20
        [this](const Unit& unit, PlotCoord from, PlotCoord to) {
            const auto key = unit_lifetime::GetComponentID(unit).GetBits();
            if (auto it = unit_events_.find(key); it != unit_events_.end()) it->second.Emit(unit, from, to);
        }));
    Listen(moved.Subscribe(
        // Linux XP2 RVA 0x241a060
        [this](const Unit& unit, PlotCoord from, PlotCoord to) {
            if (auto it = player_events_.find(unit.GetOwner()); it != player_events_.end())
                it->second.Emit(unit, from, to);
        }));
}

namespace {

std::vector<Definition> Definitions(ModifierSystem& system, EventRules::Names names) {
    std::ranges::sort(names);
    std::vector<Definition> result;
    for (const auto& name : names) {
        if (auto def = system.GetModifierDefinition(name)) result.push_back(std::move(def));
    }
    return result;
}

void Attach(ModifierSystem& system, const Object& owner, const std::vector<Definition>& definitions) {
    for (const auto& def : definitions) system.AttachModifier(owner, def, true);
}

Object ActionTarget(events::Objects& objects, const great_people::GreatActivation& activation,
                    const initialization::StartingUnit& unit, Id person, EventRules::Target target) {
    using Target = EventRules::Target;
    auto& grants = activation.world.grants;
    if (target == Target::player) return objects.MakeObject(grants.game.GetPlayer(unit.GetOwner()));
    if (target == Target::unit) return objects.MakeObject(&unit);
    if (target == Target::military) {
        const auto domain = activation.actions.at(person).military_domain.value_or(2);
        if (!grants.game.map) return {};
        const auto location = unit.GetLayeredLocation(grants.occupants);
        for (const auto key : grants.occupants.GetUnits(location)) {
            auto owner = grants.players.find(key.owner);
            if (owner == grants.players.end()) continue;
            auto* other = owner->second.FindByID(key.id);
            if (!other) continue;
            const auto& move = owner->second.movement.units.at(key.id);
            if (fortify::IsCombat(move) && move.domain == domain) return objects.MakeObject(other);
        }
        return {};
    }
    if (!grants.game.map) return {};
    const auto* plot = unit.GetPlot(*grants.game.map);
    if (!plot) return {};
    if (target == Target::city) {
        const auto key = activation.world.plots.at(plot->index).purchased;
        if (!key) return {};
        NotificationTarget component{-1, 2, key->id};
        component.SetOwner(key->owner);
        return component.IsValid() ? objects.MakeObject(objects.FindCity(component)) : Object{};
    }
    const auto it = activation.sites.find(plot->index);
    if (it == activation.sites.end() || !it->second.district) return {};
    const auto* placed = it->second.district;
    if (target == Target::wonder) {
        if (it->second.wonder_complete || placed->GetType() != activation.wonder_district) return {};
    } else {
        auto required = activation.actions.at(person).district;
        if (required == -1) return {};
        const auto districts = activation.districts.find(unit.GetOwner());
        if (districts != activation.districts.end()) required = districts->second->GetBuildDistrict(required);
        if (required != placed->GetType()) return {};
    }
    return objects.MakeObject(placed);
}

} // namespace

void GameEventHandler::OnRelationSignal(AllianceEffects& effects, diplomacy::RelationSignal signal,
                                        Id first, Id second, Id value) {
    using enum diplomacy::RelationSignal;
    if (signal == alliance_started) OnAllianceStarted_AttachGameEffects(effects, {first, second, value});
    if (signal == alliance_ended) OnAllianceEnded_DetachGameEffects(effects, {first, second, value});
    if (signal == alliance_level) OnAllianceLeveled_ReapplyGameEffects(effects, first, second, value);
}

// Linux XP2 RVA 0x23e6580
void GameEventHandler::OnAllianceStarted_AttachGameEffects(
        AllianceEffects& effects, const collections::AllianceReference& ref) {
    if (ref.second == -1 || ref.first == -1 || ref.type == -1) return;
    const auto& relations = effects.relations;
    const auto level = relations.player(ref.first).GetAllianceLevelWithPlayer(ref.second, relations);
    EventRules::Names names;
    for (const auto& row : effects.rows) {
        if (row.type == ref.type && row.minimum_level <= level) names.push_back(row.modifier);
    }
    const auto definitions = Definitions(effects.system, std::move(names));
    if (!definitions.empty()) Attach(effects.system, effects.make_object(ref), definitions);
}

// Linux XP2 RVA 0x23e68c0
void GameEventHandler::OnAllianceEnded_DetachGameEffects(
        AllianceEffects& effects, const collections::AllianceReference& ref) {
    if (ref.second == -1 || ref.first == -1 || ref.type == -1) return;
    effects.system.ObjectDestroyed(effects.make_object(ref));
}

// Linux XP2 RVA 0x23e6aa0
void GameEventHandler::OnAllianceLeveled_ReapplyGameEffects(AllianceEffects& effects, Id first, Id second, Id) {
    const auto type = effects.relations.GetAllianceType(first, second);
    if (type == -1) return;
    const auto ref = collections::MakeAllianceReference({{}, first}, {{}, second}, type);
    OnAllianceEnded_DetachGameEffects(effects, ref);
    OnAllianceStarted_AttachGameEffects(effects, ref);
}

void GameEventHandler::BindPlayerInitialization(EventRules& rules, collections::Roster& roster) {
    Listen(roster.player_initialized.Subscribe([this, &rules](const collections::Player& player) {
        OnPlayerInitialized_AttachGameEffects(rules, rules.objects.world.grants.game.GetPlayer(player.id));
    }));
}

// Linux XP2 RVA 0x23e2a80
void GameEventHandler::OnPlayerInitialized_AttachGameEffects(EventRules& rules, const initialization::Player* player) {
    if (!player || !player->WasEverAlive()) return;
    const auto& game = rules.objects.world.grants.game;
    const auto& config = game.GetConfiguration(player->GetID());
    const auto& leaders = game.config.leaders;
    auto leader = config.level == initialization::barbarian
        ? rules.barbarian_leader.value_or(initialization::none) : config.leader;
    if (config.level != initialization::barbarian && leader < leaders.size()) {
        const auto it = std::ranges::find(leaders, Id(leader), &std::pair<const EventRules::Hash, Id>::second);
        leader = it == leaders.end() ? initialization::none : it->first;
    }
    std::set<EventRules::Hash> tree;
    if (leader != initialization::none && leaders.contains(leader)) {
        while (tree.insert(leader).second) {
            const auto parent = rules.inherit_from.find(leader);
            if (parent == rules.inherit_from.end()) break;
            leader = parent->second;
        }
    }
    const bool known_civ = game.config.civilizations.contains(config.civilization);
    EventRules::Names names;
    for (const auto& row : rules.traits) {
        if ((row.leader && tree.contains(*row.leader)) || (known_civ && row.civilization == config.civilization))
            names.push_back(row.modifier);
    }
    const auto definitions = Definitions(rules.system, std::move(names));
    Attach(rules.system, rules.objects.MakeObject(player), definitions);
}

// Linux XP2 RVA 0x23e3490
void GameEventHandler::OnGameStarted_AttachGameEffects(EventRules& rules) {
    const auto definitions = Definitions(rules.system, rules.game);
    if (!definitions.empty()) Attach(rules.system, rules.game_object(0, 0), definitions);
}

void GameEventHandler::BindAnnexation(EventRules& rules, requirements::CitySignals& signals) {
    Listen(signals.plot_annexed.Subscribe([this, &rules](Id, const requirements::CityView*,
                                                         const Map::Plot* plot, WorkerCityID old_city) {
        if (plot) OnPlotAnnexed_ReapplyGameEffects(rules, *plot, old_city);
    }));
}

// Linux XP2 RVA 0x23e72c0
void GameEventHandler::OnPlotAnnexed_ReapplyGameEffects(EventRules& rules, const Map::Plot& plot,
                                                       WorkerCityID old_city) {
    auto& objects = rules.objects;
    const auto type = objects.plots.plots.at(plot.index).GetImprovementType();
    if (type == -1) return;
    events::ImprovementReference old{objects.world, &plot, type};
    old.city.Set(old_city.owner, old_city.id);
    rules.system.ObjectDestroyed(objects.pool.Share(std::make_shared<events::ImprovementObject>(old)));
    if (std::uint32_t(type) >= objects.plots.defs.improvements.size()) return;
    const auto row = objects.rules.find({events::Source::improvement, type});
    if (row == objects.rules.end()) return;
    const auto definitions = Definitions(rules.system, row->second.modifiers);
    if (definitions.empty()) return;
    const events::ImprovementReference current{objects.world, &plot, type};
    Attach(rules.system, objects.pool.Share(std::make_shared<events::ImprovementObject>(current)), definitions);
}

void GameEventHandler::BindActivation(EventRules& rules, const great_people::GreatActivation& activation) {
    auto& signals = activation.world.grants.game.GetSignals();
    Listen(signals.great_person_activated.Subscribe([this, &rules, &activation](const Unit* unit, Id person) {
        OnGreatPersonActivated_AttachGameEffects(rules, activation, unit, person);
    }));
}

// Linux XP2 RVA 0x23e5370
void GameEventHandler::OnGreatPersonActivated_AttachGameEffects(
        EventRules& rules, const great_people::GreatActivation& activation, const Unit* unit, Id person) {
    if (!unit || person == -1 || !activation.people.IndividualAt(person)) return;
    using Target = EventRules::Target;
    for (auto target : {Target::player, Target::district, Target::wonder, Target::unit, Target::military, Target::city}) {
        const auto row = rules.actions.find({person, target});
        if (row == rules.actions.end()) continue;
        const auto definitions = Definitions(rules.system, row->second);
        if (definitions.empty()) continue;
        if (auto object = ActionTarget(rules.objects, activation, *unit, person, target))
            Attach(rules.system, object, definitions);
    }
}

} // namespace c6::modifiers

#if 0 // XP2 scaffold
// GameEffects::GameEventHandler
// XP2 pending 0x23de2b0
c6::modifiers::GameEventHandler::GameEventHandler(GameEffects::Instance & gameEffects) {
    throw "TODO: reconstruct 0x23de2b0";
}
// XP2 pending 0x23e7cf0
c6::modifiers::GameEventHandler::~GameEventHandler() {
    throw "TODO: reconstruct 0x23e7cf0";
}
// XP2 pending 0x23e2db0
void c6::modifiers::GameEventHandler::OnPlayerAgendaAdded_AttachGameEffects(const GameEffects::PlayerReference & player, GameCore::AgendaTypes agenda, GameCore::DiplomaticVisibilityTypes visibility) {
    throw "TODO: reconstruct 0x23e2db0";
}
// XP2 pending 0x23e6ff0
void c6::modifiers::GameEventHandler::OnPrideMomentComplimented_AttachGameEffects(int momentID, GameCore::MomentTypes momentType, GameCore::PlayerTypes player, GameCore::PlayerTypes recipient) {
    throw "TODO: reconstruct 0x23e6ff0";
}
// XP2 pending 0x23e77a0
void c6::modifiers::GameEventHandler::OnGreatWorkAdded_AttachGameEffects(GameCore::City::Instance * pkCity, GameCore::GreatWorkTypes eGreatWork) {
    throw "TODO: reconstruct 0x23e77a0";
}
// XP2 pending 0x23e7a70
void c6::modifiers::GameEventHandler::OnGreatWorkRemoved_DetachGameEffects(GameCore::City::Instance * pkCity, GameCore::GreatWorkTypes eGreatWork) {
    throw "TODO: reconstruct 0x23e7a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ObjectPool
// XP2 pending 0x2335090
c6::modifiers::ObjectPool::~ObjectPool() {
    throw "TODO: reconstruct 0x2335090";
}
#endif // XP2 scaffold
