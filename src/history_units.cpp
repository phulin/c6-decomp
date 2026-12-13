#include "c6/history_units.hpp"

#include "c6/dismissal_commands.hpp"
#include "c6/eras.hpp"
#include "c6/heroes.hpp"
#include "c6/player_events.hpp"
#include "c6/teleport_operations.hpp"

#include <algorithm>

namespace c6::history {
namespace {
using Unit = UnitDispatchers::Unit;
constexpr Hash unit_type = 0xa136e882, resource = 0x3bda8bb9, hero_class = 0x73ce4e3b;

const initialization::StartingGrants& roster(const Manager& manager) {
    return manager.cities.terrain.builder.game.grants;
}

const initialization::Player* owner(const Manager& manager, const Unit& unit) {
    const auto id = unit.GetOwner();
    return Hash(id) <= initialization::Initializer::scratch_id ? manager.eras.game.GetPlayer(id) : nullptr;
}

Id domain(const Manager& manager, const Unit& unit) {
    const auto& grants = roster(manager);
    const auto player = grants.players.find(unit.GetOwner());
    if (player != grants.players.end()) {
        const auto& units = player->second.movement.units;
        if (const auto it = units.find(unit.GetID()); it != units.end()) return it->second.GetDomain();
    }
    movement::Unit moving{};
    unit.InitializeDomain(grants, moving);
    return moving.GetDomain();
}

// Later players get their own first only if they hold neither record.
std::optional<Hash> first(const Dispatcher& dispatcher, Id player, Hash world, Hash personal) {
    if (!dispatcher.HasMoment(world, -1)) return world;
    if (dispatcher.HasMoment(world, player) || dispatcher.HasMoment(personal, player)) return {};
    return personal;
}

void first_domain(const Dispatcher& dispatcher, const initialization::Player& player,
                  const Unit& unit, Id type, Hash world, Hash personal) {
    const Id id = player.GetID();
    if (const auto event = first(dispatcher, id, world, personal)) {
        Moment moment(*event, id, unit.GetLocation());
        moment.SetExtraData(unit_type, type);
        moment.SetExtraData(player_era, player.GetEra());
        dispatcher.HandleMoment(moment);
    }
}
} // namespace

// Linux XP2 RVA 0x29e7a60
bool UnitDispatchers::InitializeUnitCreated() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().unit_created.Subscribe(
            [self = *this](const Unit* unit, const found_city::Record* city) { self.OnUnitCreated(unit, city); }));
    return true;
}

// Linux XP2 RVA 0x29e7ad0
void UnitDispatchers::OnUnitCreated(const Unit* unit, const found_city::Record*) const {
    auto& game = manager.eras.game;
    if (!unit || !game.game_attached) return;
    const auto* player = owner(manager, *unit);
    if (!player || player->IsScratch() || dismissal_commands::IsLevied(*unit) || unit->hero_class != -1) return;
    const auto& grants = roster(manager);
    if (!unit->GetDefinition(grants)) return;
    const Id type = unit->GetType(), id = player->GetID();
    if (Hash(id) >= manager.traits.size()) return;
    const auto definitions = game.GetSignals().unit_definitions;
    // The common unit table owns the domain. Production metadata supplies both optional references.
    const auto* row = Hash(type) < definitions.size() ? &definitions[type] : nullptr;
    if (row && row->trait != -1) {
        const auto& traits = manager.traits.at(id);
        const auto has = [&](auto values) { return std::ranges::find(values, row->trait) != values.end(); };
        if (traits.civilization && traits.leader && (has(*traits.civilization) || has(*traits.leader)) &&
            !HasMomentWithData(0x69770679, unit_type, type, id)) {
            Moment moment(0x69770679, id, unit->GetLocation());
            moment.SetExtraData(unit_type, type);
            HandleMoment(moment);
        }
    }
    if (row && row->strategic_resource != -1) {
        const auto units = grants.players.find(id);
        if (units != grants.players.end() && Hash(type) < units->second.build_units.size() &&
            units->second.GetBuildUnit(type) == type) {
            const Id index = row->strategic_resource;
            constexpr Hash world = 0x60c5d5f2, personal = 0xdcff48fb;
            const bool previous = HasMomentWithData(world, resource, index, -1);
            if (!previous || (!HasMomentWithData(world, resource, index, id) &&
                              !HasMomentWithData(personal, resource, index, id))) {
                Moment moment(previous ? personal : world, id, unit->GetLocation());
                moment.SetExtraData(unit_type, type);
                moment.SetExtraData(resource, index);
                HandleMoment(moment);
            }
        }
    }
    switch (domain(manager, *unit)) {
    case 0: first_domain(*this, *player, *unit, type, 0x1269d6e0, 0x08ac7f62); break;
    case 1: first_domain(*this, *player, *unit, type, 0x34c90daf, 0x3f0506ae); break;
    }
}

// Linux XP2 RVA 0x29e7650
bool UnitDispatchers::InitializeUnitPromoted() {
    const auto& grants = roster(manager);
    const auto* row = grants.FindUnitDefinition(initialization::MakeHash("UNIT_SPY"));
    spy = row ? Id(row - grants.types.data()) : -1;
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().unit_promoted.Subscribe(
            [self = *this](const Unit* unit, Id level) { self.OnUnitPromoted(unit, level); }));
    return true;
}

// Linux XP2 RVA 0x29eb350
void UnitDispatchers::OnUnitPromoted(const Unit* unit, Id level) const {
    if (!unit) return;
    const Id type = unit->GetType(), player = unit->GetOwner();
    const bool is_spy = type == spy;
    if (level != (is_spy ? 4 : 5)) return;
    const Hash initial = is_spy ? 0x382c8608 : 0x078c91b9;
    const Hash repeat = is_spy ? 0xa91f8d0f : 0xdf3ac57b;
    Moment moment(HasMoment(initial, player) ? repeat : initial, player, PlotCoord::Default());
    moment.SetExtraData(unit_type, type);
    if (is_spy) {
        const auto names = manager.eras.game.GetSignals().citizen_names;
        const auto& name = Hash(unit->citizen_name) < names.size()
            ? names[unit->citizen_name] : unit->veteran_name;
        if (!name.empty()) moment.SetUnitCitizenName(name);
    }
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e7740
bool UnitDispatchers::InitializeArmyFormed() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().unit_army_formed.Subscribe(
            [self = *this](const Unit* unit) { self.OnArmyFormed(unit); }));
    return true;
}

namespace {
void formation(const Dispatcher& dispatcher, const Unit& unit, Hash world, Hash personal) {
    const Id id = unit.GetOwner();
    if (const auto event = first(dispatcher, id, world, personal)) {
        Moment moment(*event, id, PlotCoord::Default());
        moment.SetExtraData(unit_type, unit.GetType());
        dispatcher.HandleMoment(moment);
    }
}
} // namespace

// Linux XP2 RVA 0x29e77b0
void UnitDispatchers::OnArmyFormed(const Unit* unit) const {
    if (!unit) return;
    if (domain(manager, *unit) == 0) formation(*this, *unit, 0x88d28840, 0x5c0637b2);
    else formation(*this, *unit, 0x73bd1a0c, 0x356a7e0e);
}

// Linux XP2 RVA 0x29e78d0
bool UnitDispatchers::InitializeCorpsFormed() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().unit_corps_formed.Subscribe(
            [self = *this](const Unit* unit) { self.OnCorpsFormed(unit); }));
    return true;
}

// Linux XP2 RVA 0x29e7940
void UnitDispatchers::OnCorpsFormed(const Unit* unit) const {
    if (!unit) return;
    if (domain(manager, *unit) == 0) formation(*this, *unit, 0x789f7c18, 0x660e4c26);
    else formation(*this, *unit, 0x21c8f156, 0xc533751e);
}

// Linux XP2 RVA 0x29e34a0
bool UnitDispatchers::InitializeHeroCreated() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().hero_created.Subscribe(
            [self = *this](Unit* unit, Id hero) { self.OnHeroCreated(unit, hero); }));
    return true;
}

// Linux XP2 RVA 0x29e3510
void UnitDispatchers::OnHeroCreated(Unit* unit, Id hero) const {
    const auto* heroes = roster(manager).hero_manager;
    if (!unit || !heroes || !heroes->classes.contains(hero)) return;
    const auto* player = owner(manager, *unit);
    if (!player) return;
    const Id id = player->GetID();
    const auto* stats = player->GetStats();
    if (!stats && heroes->players.contains(id)) stats = &heroes->players.at(id).stats;
    if (!stats) return;
    const bool recall = stats->GetNumUnitsConstructed(heroes->GetHeroClassUnitType(hero)) > 0;
    const Hash initial = recall ? 0x29e380a0 : 0xa643863a;
    const Hash repeat = recall ? 0xf2084e48 : 0x8e842ff9;
    Moment moment(HasMoment(initial, id) ? repeat : initial, id, unit->GetLocation());
    moment.SetExtraData(hero_class, hero);
    HandleMoment(moment);
    if (domain(manager, *unit) == 0)
        first_domain(*this, *player, *unit, unit->GetType(), 0x1269d6e0, 0x08ac7f62);
}

// Linux XP2 RVA 0x29e3730
bool UnitDispatchers::InitializeHeroExpired() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().hero_expired.Subscribe(
            [self = *this](Unit* unit, Id hero) { self.OnHeroExpired(unit, hero); }));
    return true;
}

// Linux XP2 RVA 0x29e37a0
void UnitDispatchers::OnHeroExpired(Unit* unit, Id hero) const {
    const auto* heroes = roster(manager).hero_manager;
    if (!unit || !heroes || !heroes->classes.contains(hero)) return;
    const auto* player = owner(manager, *unit);
    if (!player) return;
    const Id id = player->GetID();
    Moment moment(HasMoment(0x53fde071, id) ? 0x25f6750a : 0x53fde071, id, unit->GetLocation());
    moment.SetExtraData(hero_class, hero);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e7f90
bool UnitDispatchers::InitializeConcert() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().unit_tourism_bomb.Subscribe(
            [self = *this](const Unit* unit, const PlotCoord& where, Id tourism, Id result) {
                self.OnConcert(unit, where, tourism, result);
            }));
    return true;
}

// Linux XP2 RVA 0x29e8000
void UnitDispatchers::OnConcert(const Unit* unit, const PlotCoord& where, Id, Id) const {
    if (!unit || !where.IsValid()) return;
    const Id player = unit->GetOwner();
    const auto event = first(*this, player, 0x5da58aee, 0x544219bf);
    if (!event) return;
    Moment moment(*event, player, where);
    moment.SetExtraData(unit_type, unit->GetType());
    // A venue can belong to a city without being its center.
    const auto* map = manager.eras.game.map;
    if (const auto* plot = map ? map->GetPlot(where) : nullptr) {
        const auto& tile = manager.cities.terrain.builder.yields.plots.at(plot->index);
        const auto key = teleport_operations::GetOwningCity(tile);
        if (key.IsValid())
            if (const auto* city = manager.cities.GetCity(key.owner, key.id)) moment.SetCityName(city->name);
    }
    HandleMoment(moment);
}

} // namespace c6::history

#if 0 // XP2 scaffold
// GameCore::Game::History::HeroCreated
// XP2 pending 0x29ee420
c6::history::UnitDispatchers::UnitDispatchers() {
    throw "TODO: reconstruct 0x29ee420";
}
// XP2 pending 0x29ed4d0
c6::history::UnitDispatchers::~UnitDispatchers() {
    throw "TODO: reconstruct 0x29ed4d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::HeroExpired
// XP2 pending 0x29ee900
c6::history::UnitDispatchers::UnitDispatchers() {
    throw "TODO: reconstruct 0x29ee900";
}
// XP2 pending 0x29ed530
c6::history::UnitDispatchers::~UnitDispatchers() {
    throw "TODO: reconstruct 0x29ed530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::UnitArmyFormedMomentDispatcher
// XP2 pending 0x29f3dc0
c6::history::UnitDispatchers::UnitDispatchers() {
    throw "TODO: reconstruct 0x29f3dc0";
}
// XP2 pending 0x29ed950
c6::history::UnitDispatchers::~UnitDispatchers() {
    throw "TODO: reconstruct 0x29ed950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::UnitCorpsFormedMomentDispatcher
// XP2 pending 0x29f4030
c6::history::UnitDispatchers::UnitDispatchers() {
    throw "TODO: reconstruct 0x29f4030";
}
// XP2 pending 0x29ed970
c6::history::UnitDispatchers::~UnitDispatchers() {
    throw "TODO: reconstruct 0x29ed970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::UnitCreatedMomentDispatcher
// XP2 pending 0x29f42a0
c6::history::UnitDispatchers::UnitDispatchers() {
    throw "TODO: reconstruct 0x29f42a0";
}
// XP2 pending 0x29ed990
c6::history::UnitDispatchers::~UnitDispatchers() {
    throw "TODO: reconstruct 0x29ed990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::UnitPromotedMomentDispatcher
// XP2 pending 0x29f3c70
c6::history::UnitDispatchers::UnitDispatchers() {
    throw "TODO: reconstruct 0x29f3c70";
}
// XP2 pending 0x29ed930
c6::history::UnitDispatchers::~UnitDispatchers() {
    throw "TODO: reconstruct 0x29ed930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::UnitTourismBombMomentDispatcher
// XP2 pending 0x29f47e0
c6::history::UnitDispatchers::UnitDispatchers() {
    throw "TODO: reconstruct 0x29f47e0";
}
// XP2 pending 0x29ed9b0
c6::history::UnitDispatchers::~UnitDispatchers() {
    throw "TODO: reconstruct 0x29ed9b0";
}
#endif // XP2 scaffold
