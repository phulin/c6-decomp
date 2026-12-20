#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ObjectPoolComparer.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameEffects/GameEvents.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameEffects/Requirements/City.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/UnitGoodyHutReference.hpp"
#include "GameEffects/PlotGoodyHutReference.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/ExternalTypes.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/GreatPerson/Activation.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"

#include <set>

namespace GameEffects {

void GameEventHandler::OnAllianceStarted_AttachGameEffects(const AllianceReference& ref) {
    const auto& [first, second, type] = ref;
    if (alliance_effects) Simulation::Modifiers::GameEventHandler::OnAllianceStarted_AttachGameEffects(
        *alliance_effects, {int(first), int(second), int(type)});
}

void GameEventHandler::OnAllianceEnded_DetachGameEffects(const AllianceReference& ref) {
    const auto& [first, second, type] = ref;
    if (alliance_effects) Simulation::Modifiers::GameEventHandler::OnAllianceEnded_DetachGameEffects(
        *alliance_effects, {int(first), int(second), int(type)});
}

void GameEventHandler::BindGoodyHuts() {
    auto& signals = objects.world.grants.game.GetSignals();
    Listen(signals.unit_hut_effect.Subscribe(Slot(
        this, &GameEventHandler::OnUnitGoodyHutTriggered_AttachGameEffects,
        &UnitGoodyHutReference::Create, "OnUnitGoodyHutTriggered_AttachGameEffects")));
    Listen(signals.plot_hut_effect.Subscribe(Slot(
        this, &GameEventHandler::OnPlotGoodyHutTriggered_AttachGameEffects,
        &PlotGoodyHutReference::Create, "OnPlotGoodyHutTriggered_AttachGameEffects")));
}

// Linux XP2 RVA 0x2335030
ObjectPool::ObjectPool() : live_{1}, temporary_{-1} {}

// Linux XP2 RVA 0x23350c0
Simulation::Modifiers::Id ObjectPool::GetNextInstanceId() const { return live_.next; }

// Linux XP2 RVA 0x23350d0
void ObjectPool::SetNextInstanceId(Simulation::Modifiers::Id id) { live_.next = id; }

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
Simulation::Modifiers::Object ObjectPool::Share(Simulation::Modifiers::Object object) {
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
void ObjectPool::Append(Simulation::Modifiers::Object object) {
    auto& index = object->temporary ? temporary_ : live_;
    auto& entries = index.entries;
    auto& objects = index.types[object->GetTypeId()];
    if (entries.size() == entries.capacity() || objects.size() == objects.capacity()) Trim();
    const auto next = std::uint32_t(index.next);
    object->SetInstanceId(index.next);
    entries.emplace_back(Simulation::Modifiers::Id(object->temporary ? 0u - next : next), object);
    objects.emplace_back(object);
    index.next = Simulation::Modifiers::Id(object->temporary ? next - 1 : next + 1);
}

// Linux XP2 RVA 0x2335770
Simulation::Modifiers::Object ObjectPool::FindObject(Simulation::Modifiers::Id id) const {
    if (id == 0) return {};
    const auto& entries = (id < 0 ? temporary_ : live_).entries;
    const auto key = id < 0 ? Simulation::Modifiers::Id(0u - std::uint32_t(id)) : id;
    const auto [it, end] = std::equal_range(entries.begin(), entries.end(), key, ObjectPoolComparer{});
    return it == end ? Simulation::Modifiers::Object{} : it->second.lock();
}

// Linux XP2 RVA 0x23357e0
const ObjectPool::Entries& ObjectPool::GetObjects() const { return live_.entries; }

} // namespace GameEffects

namespace Simulation::Modifiers {

void Events::GameplayEvents::BindUnitEffects() {
    auto& signals = objects.world.grants.game.GetSignals();
    auto listen = [this](auto& signal, auto method) {
        Listen(signal.Subscribe([this, method](const Unit* unit, Id type) { (this->*method)(unit, type); }));
    };
    listen(signals.unit_ability_earned, &GameplayEvents::OnUnitAbilityEarned_AttachGameEffects);
    listen(signals.unit_ability_revoked, &GameplayEvents::OnUnitAbilityRevoked_DetachGameEffects);
    listen(signals.unit_promotion_earned, &GameplayEvents::OnUnitPromotionEarned_AttachGameEffects);
    listen(signals.unit_promotion_revoked, &GameplayEvents::OnUnitPromotionRevoked_DetachGameEffects);
}

// Linux XP2 RVA 0x23de2b0
Events::GameplayEvents::GameplayEvents(EventRules& rules, Movement& moved, Collections::Roster& roster,
        Requirements::CitySignals& cities, const GreatPeople::GreatActivation& activation,
        AllianceEffects& alliances, Quests::CommemorationEffects& commemorations)
    : GameEffects::GameEventHandler(rules.objects, rules.system) {
    auto& game = objects.world.grants.game;
    if (game.config.IsWorldBuilderEditor()) return;
    auto& signals = game.GetSignals();
    auto listen = [this](auto& signal, auto method) {
        Listen(signal.Subscribe([this, method](auto... args) { (this->*method)(args...); }));
    };
    auto player_event = [this, &game](auto& signal, auto method) {
        Listen(signal.Subscribe([this, &game, method](Id player, Id type) {
            (this->*method)(game.GetPlayer(player), type);
        }));
    };

    BindMovement(moved);
    using Handler = GameEffects::GameEventHandler;
    Handler* handler = this;
    auto belief_event = [&](auto& signal, auto method, const char* name) {
        auto slot = GameEffects::Slot(handler, method, &GameEffects::MakeBeliefReference, name);
        Listen(signal.Subscribe([slot](Id player, Id religion, Id belief) {
            slot(GameCore::PlayerTypes(player), GameCore::ReligionTypes(religion), GameCore::BeliefTypes(belief));
        }));
    };
    belief_event(signals.belief_added_to_religion, &Handler::OnBeliefAddedToReligion_AttachGameEffects,
                 "OnBeliefAddedToReligion_AttachGameEffects");
    belief_event(signals.belief_added_to_pantheon, &Handler::OnBeliefChosenForPantheon_AttachGameEffects,
                 "OnBeliefChosenForPantheon_AttachGameEffects");
    listen(signals.building_constructed, &GameplayEvents::OnBuildingConstructed_AttachGameEffects);
    listen(signals.building_destroyed, &GameplayEvents::OnBuildingDestroyed_DetachGameEffects);
    listen(signals.building_pillage_changed, &GameplayEvents::OnBuildingPillageChanged_UpdateGameEffects);
    listen(signals.project_completed, &GameplayEvents::OnProjectCompleted_AttachGameEffects);
    player_event(signals.civic_culturevated, &GameplayEvents::OnCivicCulturevated_AttachGameEffects);
    using Plot = GameCore::Map::Plot::Instance;
    using Params = GameCore::ImprovementInitializationParameters;
    GameEffects::ImprovementReference (*create)(Plot*, const Params&) = &GameEffects::ImprovementReference::Create;
    auto constructed = GameEffects::Slot(handler, &Handler::OnImprovementConstructed_AttachGameEffects,
                                         create, "OnImprovementConstructed_AttachGameEffects");
    Listen(signals.improvement_constructed.Subscribe([this, constructed](const GameCore::Map::IInstance::Plot* plot,
                                                                        const Params& params) {
        if (!plot) return;
        auto* map = objects.world.grants.game.map_instance;
        auto* terrain = map ? &map->GetTerrainBuilder() : objects.world.terrain_builder;
        if (!terrain) {
            OnImprovementConstructed_AttachGameEffects(GameEffects::ImprovementReference::Create(objects.world, plot, params));
            return;
        }
        Plot view{*terrain, *plot};
        constructed(&view, params);
    }));
    Listen(signals.improvement_destroyed.Subscribe([this](const GameCore::Map::IInstance::Plot* plot, Id owner, Id type, bool) {
        OnImprovementDestroyed_DetachGameEffects(plot, owner, type);
    }));
    listen(signals.improvement_pillaged, &GameplayEvents::OnImprovementPillaged_DetatchGameEffects);
    listen(signals.improvement_repaired, &GameplayEvents::OnImprovementRepaired_AttachGameEffects);
    auto destroyed = GameEffects::Slot(handler, &Handler::OnCityDestroyed_DetachGameEffects,
                                       &GameEffects::MakeCityReference, "OnCityDestroyed_DetachGameEffects");
    Listen(signals.city_destroyed.Subscribe([destroyed](const City* city) {
        // The simulator signal lends a read-only city. XP2 takes a mutable
        // pointer here but the identity converter and handler only read it.
        destroyed(const_cast<City*>(city));
    }));
    Listen(signals.district_constructed.Subscribe([this](DistrictWork* district, bool built) {
        if (district && district->native) OnDistrictConstructed_AttachGameEffects(*district->native, built);
    }));
    auto district_destroyed = GameEffects::Slot(handler, &Handler::OnDistrictDestroyed_DetachGameEffects,
            &GameEffects::MakeDistrictReference, "OnDistrictDestroyed_DetachGameEffects");
    Listen(signals.district_destroyed.Subscribe([district_destroyed](const DistrictWork* district) {
        district_destroyed(district ? district->native : nullptr);
    }));
    Listen(signals.district_pillaged.Subscribe([this](const DistrictWork* district) {
        OnDistrictPillaged_DetachGameEffects(district ? district->native : nullptr);
    }));
    Listen(signals.district_repaired.Subscribe([this](const DistrictWork* district) {
        if (district && district->native) OnDistrictRepaired_AttachGameEffects(*district->native);
    }));
    BindPlayerInitialization(rules, roster);
    Listen(signals.player_agenda_added.Subscribe([this, &rules](const Player* player, Id agenda, Id visibility) {
        OnPlayerAgendaAdded_AttachGameEffects(rules, player, agenda, visibility);
    }));
    listen(signals.policy_enacted, &GameplayEvents::OnPolicyEnacted_AttachGameEffects);
    listen(signals.policy_retracted, &GameplayEvents::OnPolicyRetracted_DetachGameEffects);
    listen(signals.policy_obsoleted, &GameplayEvents::OnPolicyRetracted_DetachGameEffects);
    Listen(signals.game_started.Subscribe([this, &rules] { OnGameStarted_AttachGameEffects(rules); }));
    player_event(signals.government_enacted, &GameplayEvents::OnGovernmentEnacted_AttachGameEffects);
    player_event(signals.government_retracted, &GameplayEvents::OnGovernmentRetracted_DetachGameEffects);
    player_event(signals.tech_researched, &GameplayEvents::OnTechnologyResearched_AttachGameEffects);
    listen(signals.unit_destroyed, &GameplayEvents::OnUnitDestroyed_DetachGameEffects);
    BindUnitEffects();
    BindGoodyHuts();
    BindGreatPeople(activation.people);
    BindActivation(rules, activation);
    Listen(signals.governor_established_effect.Subscribe([](GameCore::Player::Governors& manager,
            GameCore::Governor::Instance* governor, Governors::Site* city) { manager.OnGovernorEstablished(governor, city); }));
    Listen(signals.governor_removed_effect.Subscribe([](GameCore::Player::Governors& manager,
            GameCore::Governor::Instance* governor, Governors::Site* city) { manager.OnGovernorRemovedFromCity(governor, city); }));
    Listen(signals.governor_promoted_effect.Subscribe([](GameCore::Player::Governors& manager,
            GameCore::Governor::Instance* governor, Id type) { manager.OnGovernorPromoted(governor, type); }));
    auto& relations = alliances.relations.effects;
    alliance_effects = &alliances;
    auto alliance_event = [&](auto& signal, auto method, const char* name) {
        auto slot = GameEffects::Slot(handler, method, &GameEffects::MakeAllianceReference, name);
        Listen(signal.Subscribe([&game, slot](Id first, Id second, Id type) {
            if (unsigned(first) > game.scratch_id || unsigned(second) > game.scratch_id) return;
            const auto* a = game.GetPlayer(first);
            const auto* b = game.GetPlayer(second);
            if (a && b) slot(a, b, GameCore::AllianceTypes(type));
        }));
    };
    alliance_event(relations.alliance_declared, &Handler::OnAllianceStarted_AttachGameEffects,
                   "OnAllianceStarted_AttachGameEffects");
    alliance_event(relations.alliance_ended, &Handler::OnAllianceEnded_DetachGameEffects,
                   "OnAllianceEnded_DetachGameEffects");
    Listen(relations.alliance_leveled.Subscribe([this, &alliances](Id first, Id second, Id level) {
        OnAllianceLeveled_ReapplyGameEffects(alliances, first, second, level);
    }));
    Listen(signals.commemoration_begun.Subscribe([&commemorations](Id type, Id player) {
        commemorations.OnCommemorationBegun_AttachGameEffects(type, player);
    }));
    Listen(signals.commemoration_ended.Subscribe([&commemorations](Id type, Id player) {
        commemorations.OnCommemorationEnded_DetachGameEffects(type, player);
    }));
    Listen(signals.pride_moment_complimented.Subscribe([this, &rules](Id moment, Id type, Id player, Id recipient) {
        OnPrideMomentComplimented_AttachGameEffects(rules, moment, type, player, recipient);
    }));
    BindAnnexation(rules, cities);
    Listen(signals.great_work_added.Subscribe([this, &rules](const City* city, Id type) {
        OnGreatWorkAdded_AttachGameEffects(rules, city, type);
    }));
    Listen(signals.great_work_removed.Subscribe([this, &rules](const City* city, Id type) {
        OnGreatWorkRemoved_DetachGameEffects(rules, city, type);
    }));
}

// Linux XP2 RVA 0x23dfe20
void GameEventHandler::Listen(Unsubscribe handle) {
    handles_.push_back(std::move(handle));
}

// Linux XP2 RVA 0x23e7cf0
GameEventHandler::~GameEventHandler() {
    if (player_moved_) player_moved_();
    if (unit_moved_) unit_moved_();
    for (auto& handle : handles_) if (handle) handle();
}

// Linux XP2 RVA 0x238c0a0
Unsubscribe GameEventHandler::WhenUnitMoves(GameCore::Player::ComponentID key, Movement::Callback callback) {
    return unit_events_[key.GetBits()].Subscribe(std::move(callback));
}

// Linux XP2 RVA 0x23e7dd0
Unsubscribe GameEventHandler::WhenPlayerUnitMoves(Id player, Movement::Callback callback) {
    return player_events_[player].Subscribe(std::move(callback));
}

void GameEventHandler::BindMovement(Movement& moved) {
    if (player_moved_) player_moved_();
    if (unit_moved_) unit_moved_();
    unit_moved_ = moved.Subscribe(
        // Linux XP2 RVA 0x2419f20
        [this](const Unit& unit, PlotCoord from, PlotCoord to) {
            const auto key = UnitLifetime::GetComponentID(unit).GetBits();
            if (auto it = unit_events_.find(key); it != unit_events_.end()) it->second.Emit(unit, from, to);
        });
    player_moved_ = moved.Subscribe(
        // Linux XP2 RVA 0x241a060
        [this](const Unit& unit, PlotCoord from, PlotCoord to) {
            if (auto it = player_events_.find(unit.GetOwner()); it != player_events_.end())
                it->second.Emit(unit, from, to);
        });
}

namespace {

std::vector<Definition> Definitions(GameEffects::ModifierSystem& system, EventRules::Names names) {
    std::ranges::sort(names);
    std::vector<Definition> result;
    for (const auto& name : names) {
        if (auto def = system.GetModifierDefinition(name)) result.push_back(std::move(def));
    }
    return result;
}

void Attach(GameEffects::ModifierSystem& system, const Object& owner, const std::vector<Definition>& definitions) {
    for (const auto& def : definitions) system.AttachModifier(owner, def, true);
}

Object ActionTarget(Events::Objects& objects, const GreatPeople::GreatActivation& activation,
                    const GameCore::Unit::Instance& unit, Id person, EventRules::Target target) {
    using Target = EventRules::Target;
    auto& grants = activation.world.grants;
    if (target == Target::player) return objects.MakeObject(grants.game.GetPlayer(unit.GetOwner()));
    if (target == Target::unit) return objects.MakeObject(&unit);
    if (target == Target::military) {
        const auto domain = activation.actions.at(person).military_domain.value_or(2);
        if (!grants.game.map) return {};
        const auto location = unit.GetLayeredLocation(grants.occupants);
        for (const auto& key : grants.occupants.GetUnits(location)) {
            auto owner = grants.players.find(int(key.GetOwner()));
            if (owner == grants.players.end()) continue;
            auto* other = owner->second.FindByID(key.GetID());
            if (!other) continue;
            const auto& move = owner->second.movement.units.at(key.GetID());
            if (Fortify::IsCombat(move) && move.domain == domain) return objects.MakeObject(other);
        }
        return {};
    }
    if (!grants.game.map) return {};
    const auto* plot = unit.GetPlot(*grants.game.map);
    if (!plot) return {};
    if (target == Target::city) {
        const auto key = activation.world.plots.at(plot->index).purchased;
        if (!key) return {};
        GameCore::Player::ComponentID component{GameCore::PlayerTypes(-1), key->id, GameCore::Player::ComponentID::CITY};
        component.SetOwner(GameCore::PlayerTypes(key->owner));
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
    return placed->native ? objects.MakeObject(placed->native) : Object{};
}

} // namespace

void GameEventHandler::OnRelationSignal(AllianceEffects& effects, Diplomacy::RelationSignal signal,
                                        Id first, Id second, Id value) {
    using enum Simulation::Diplomacy::RelationSignal;
    if (signal == alliance_started) OnAllianceStarted_AttachGameEffects(effects, {first, second, value});
    if (signal == alliance_ended) OnAllianceEnded_DetachGameEffects(effects, {first, second, value});
    if (signal == alliance_level) OnAllianceLeveled_ReapplyGameEffects(effects, first, second, value);
}

// Linux XP2 RVA 0x23e6580
void GameEventHandler::OnAllianceStarted_AttachGameEffects(
        AllianceEffects& effects, const Collections::AllianceReference& ref) {
    if (ref.second == -1 || ref.first == -1 || ref.type == -1) return;
    const auto& relations = effects.relations;
    const auto level = relations.player(ref.first).GetAllianceLevelWithPlayer(ref.second, relations);
    EventRules::Names names;
    for (const auto& row : effects.rows) {
        if (row.type == ref.type && row.minimum_level <= level) names.push_back(row.modifier);
    }
    const auto definitions = Definitions(effects.system, std::move(names));
    if (!definitions.empty()) Attach(effects.system, Events::MakeObject(effects.objects, ref), definitions);
}

// Linux XP2 RVA 0x23e68c0
void GameEventHandler::OnAllianceEnded_DetachGameEffects(
        AllianceEffects& effects, const Collections::AllianceReference& ref) {
    if (ref.second == -1 || ref.first == -1 || ref.type == -1) return;
    effects.system.ObjectDestroyed(Events::MakeObject(effects.objects, ref));
}

// Linux XP2 RVA 0x23e6aa0
void GameEventHandler::OnAllianceLeveled_ReapplyGameEffects(AllianceEffects& effects, Id first, Id second, Id) {
    const auto type = effects.relations.GetAllianceType(first, second);
    if (type == -1) return;
    const auto ref = Collections::MakeAllianceReference({{}, first}, {{}, second}, type);
    OnAllianceEnded_DetachGameEffects(effects, ref);
    OnAllianceStarted_AttachGameEffects(effects, ref);
}

void GameEventHandler::BindPlayerInitialization(EventRules& rules, Collections::Roster& roster) {
    Listen(roster.player_initialized.Subscribe([this, &rules](const Collections::Player& player) {
        OnPlayerInitialized_AttachGameEffects(rules, rules.objects.world.grants.game.GetPlayer(player.id));
    }));
}

// Linux XP2 RVA 0x23e2a80
void GameEventHandler::OnPlayerInitialized_AttachGameEffects(EventRules& rules, const GameCore::Player::Instance* player) {
    if (!player || !player->WasEverAlive()) return;
    const auto& game = rules.objects.world.grants.game;
    const auto& config = game.GetConfiguration(player->GetID());
    const auto& leaders = game.config.leaders;
    auto leader = config.level == Initialization::barbarian
        ? rules.barbarian_leader.value_or(Initialization::none) : config.leader;
    if (config.level != Initialization::barbarian && leader < leaders.size()) {
        const auto it = std::ranges::find(leaders, Id(leader), &std::pair<const EventRules::Hash, Id>::second);
        leader = it == leaders.end() ? Initialization::none : it->first;
    }
    std::set<EventRules::Hash> tree;
    if (leader != Initialization::none && leaders.contains(leader)) {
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

// Linux XP2 RVA 0x23e2db0
void GameEventHandler::OnPlayerAgendaAdded_AttachGameEffects(
        EventRules& rules, const GameCore::Player::Instance* player, Id agenda, Id visibility) {
    if (!player || !player->WasEverAlive()) return;
    const auto owner = rules.objects.MakeObject(player);
    const auto type = rules.agenda_types.find(agenda);
    const auto row = rules.agenda_traits.find(type == rules.agenda_types.end() ? "" : type->second);
    if (row == rules.agenda_traits.end()) return;
    const ModifierArguments arguments{{"ReasonVisibility", std::to_string(visibility)}};
    for (const auto& def : Definitions(rules.system, row->second))
        rules.system.AttachModifier(owner, def, arguments, true);
}

// Linux XP2 RVA 0x23e6ff0
void GameEventHandler::OnPrideMomentComplimented_AttachGameEffects(
        EventRules& rules, Id moment, Id type, Id player, Id recipient) {
    if (moment == -1 || type == -1 || player == -1 || recipient == -1) return;
    const auto found = rules.moment_commemorations.find(type);
    if (found == rules.moment_commemorations.end()) return;
    const auto row = rules.compliments.find(found->second);
    if (row == rules.compliments.end()) return;
    const auto definitions = Definitions(rules.system, row->second);
    if (!definitions.empty()) {
        auto* subject = rules.objects.world.grants.game.GetPlayer(player);
        Attach(rules.system, rules.objects.MakeObject(subject), definitions);
    }
}

// Linux XP2 RVA 0x23e77a0
void GameEventHandler::OnGreatWorkAdded_AttachGameEffects(
        EventRules& rules, const GameCore::City::Instance* city, Id work) {
    if (!city || work == -1) return;
    const auto row = rules.great_works.find(work);
    if (row == rules.great_works.end()) return;
    const auto definitions = Definitions(rules.system, row->second.modifiers);
    if (!definitions.empty()) Attach(rules.system, rules.objects.MakeObject(city, 2, row->second.hash), definitions);
}

// Linux XP2 RVA 0x23e7a70
void GameEventHandler::OnGreatWorkRemoved_DetachGameEffects(
        EventRules& rules, const GameCore::City::Instance* city, Id work) {
    if (!city || work == -1) return;
    const auto row = rules.great_works.find(work);
    if (row == rules.great_works.end()) return;
    const auto definitions = Definitions(rules.system, row->second.modifiers);
    rules.system.ObjectDestroyed(rules.objects.MakeObject(city, 2, row->second.hash));
}

// Linux XP2 RVA 0x23e3490
void GameEventHandler::OnGameStarted_AttachGameEffects(EventRules& rules) {
    const auto definitions = Definitions(rules.system, rules.game);
    if (!definitions.empty()) Attach(rules.system, Events::MakeGameObject(rules.objects, 0, 0), definitions);
}

void GameEventHandler::BindAnnexation(EventRules& rules, Requirements::CitySignals& signals) {
    Listen(signals.plot_annexed.Subscribe([this, &rules](Id, const Requirements::CityView*,
                                                         const GameCore::Map::IInstance::Plot* plot, WorkerCityID old_city) {
        if (plot) OnPlotAnnexed_ReapplyGameEffects(rules, *plot, old_city);
    }));
}

// Linux XP2 RVA 0x23e72c0
void GameEventHandler::OnPlotAnnexed_ReapplyGameEffects(EventRules& rules, const GameCore::Map::IInstance::Plot& plot,
                                                       WorkerCityID old_city) {
    auto& objects = rules.objects;
    const auto type = objects.plots.plots.at(plot.index).GetImprovementType();
    if (type == -1) return;
    const GameEffects::ImprovementReference old{objects.world,
        {GameCore::PlayerTypes(old_city.owner), old_city.id, GameCore::Player::ComponentID::CITY}, &plot, type};
    rules.system.ObjectDestroyed(Events::MakeObject(objects, old));
    if (std::uint32_t(type) >= objects.plots.defs.improvements.size()) return;
    const auto row = objects.rules.find({Events::Source::improvement, type});
    if (row == objects.rules.end()) return;
    const auto definitions = Definitions(rules.system, row->second.modifiers);
    if (definitions.empty()) return;
    const GameEffects::ImprovementReference current{objects.world, &plot, type};
    Attach(rules.system, Events::MakeObject(objects, current), definitions);
}

void GameEventHandler::BindActivation(EventRules& rules, const GreatPeople::GreatActivation& activation) {
    auto& signals = activation.world.grants.game.GetSignals();
    Listen(signals.great_person_activated.Subscribe([this, &rules, &activation](const Unit* unit, Id person) {
        OnGreatPersonActivated_AttachGameEffects(rules, activation, unit, person);
    }));
}

// Linux XP2 RVA 0x23e5370
void GameEventHandler::OnGreatPersonActivated_AttachGameEffects(
        EventRules& rules, const GreatPeople::GreatActivation& activation, const Unit* unit, Id person) {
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

} // namespace Simulation::Modifiers

namespace GameEffects {

// XP2 pending 0x2335090
void ObjectPool::Destruct() {
    /* XP2 assembly
    0x2335090: push   rbx
    0x2335091: mov    rbx,rdi
    0x2335094: lea    rdi,[rbx+0x58]
    0x2335098: call   1f8dab0 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierObject> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierObject> > > >::~__vector_base()@plt>
    0x233509d: lea    rdi,[rbx+0x40]
    0x23350a1: call   1e23d00 <std::__1::map<Types::guid_t, std::__1::vector<std::__1::weak_ptr<GameEffects::IModifierObject>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IModifierObject> > >, std::__1::less<Types::guid_t>, std::__1::allocator<std::__1::pair<Types::guid_t const, std::__1::vector<std::__1::weak_ptr<GameEffects::IModifierObject>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IModifierObject> > > > > >::~map()@plt>
    0x23350a6: lea    rdi,[rbx+0x20]
    0x23350aa: call   1f8dab0 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierObject> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierObject> > > >::~__vector_base()@plt>
    0x23350af: add    rbx,0x8
    0x23350b3: mov    rdi,rbx
    0x23350b6: pop    rbx
    0x23350b7: jmp    1e23d00 <std::__1::map<Types::guid_t, std::__1::vector<std::__1::weak_ptr<GameEffects::IModifierObject>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IModifierObject> > >, std::__1::less<Types::guid_t>, std::__1::allocator<std::__1::pair<Types::guid_t const, std::__1::vector<std::__1::weak_ptr<GameEffects::IModifierObject>, std::__1::allocator<std::__1::weak_ptr<GameEffects::IModifierObject> > > > > >::~map()@plt>
    */
    ::xp2::unimplemented(0x2335090);
}

} // namespace GameEffects
