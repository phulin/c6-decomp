#include "GameCore/Game/History/Units.hpp"

#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

#include <algorithm>

namespace Simulation::History {
namespace {
using Unit = GameCore::Game::History::UnitCorpsFormedMomentDispatcher::Unit;
constexpr Hash unit_type = 0xa136e882, resource = 0x3bda8bb9, hero_class = 0x73ce4e3b;

const Initialization::StartingGrants& roster(const GameCore::Game::History::Manager& manager) {
    return manager.cities.terrain.builder.game.grants;
}

const GameCore::Player::Instance* owner(const GameCore::Game::History::Manager& manager, const Unit& unit) {
    const auto id = unit.GetOwner();
    return Hash(id) <= Initialization::Initializer::scratch_id ? manager.eras.game.GetPlayer(id) : nullptr;
}

Id domain(const GameCore::Game::History::Manager& manager, const Unit& unit) {
    const auto& grants = roster(manager);
    const auto player = grants.players.find(unit.GetOwner());
    if (player != grants.players.end()) {
        const auto& units = player->second.movement.units;
        if (const auto it = units.find(unit.GetID()); it != units.end()) return it->second.GetDomain();
    }
    Simulation::Movement::Unit moving{};
    unit.InitializeDomain(grants, moving);
    return moving.GetDomain();
}

// Later players get their own first only if they hold neither record.
std::optional<Hash> first(const GameCore::Game::History::IHistoricMomentDispatcher& dispatcher, Id player, Hash world, Hash personal) {
    if (!dispatcher.HasMoment(world, -1)) return world;
    if (dispatcher.HasMoment(world, player) || dispatcher.HasMoment(personal, player)) return {};
    return personal;
}

void first_domain(const GameCore::Game::History::IHistoricMomentDispatcher& dispatcher, const GameCore::Player::Instance& player,
                  const Unit& unit, Id type, Hash world, Hash personal) {
    const Id id = player.GetID();
    if (const auto event = first(dispatcher, id, world, personal)) {
        GameCore::Game::History::Moment moment(*event, id, unit.GetLocation());
        moment.SetExtraData(unit_type, type);
        moment.SetExtraData(player_era, player.GetEra());
        dispatcher.HandleMoment(moment);
    }
}
} // namespace

}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7a60
bool UnitCorpsFormedMomentDispatcher::InitializeUnitCreated() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().unit_created.Subscribe(
            [self = *this](const Unit* unit, const GameCore::City::Instance* city) { self.OnUnitCreated(unit, city); }));
    return true;
}

// Linux XP2 RVA 0x29e7ad0
void UnitCorpsFormedMomentDispatcher::OnUnitCreated(const Unit* unit, const GameCore::City::Instance*) const {
    auto& game = manager.eras.game;
    if (!unit || !game.game_attached) return;
    const auto* player = Simulation::History::owner(manager, *unit);
    if (!player || player->IsScratch() || Simulation::DismissalCommands::IsLevied(*unit) || unit->hero_class != -1) return;
    const auto& grants = Simulation::History::roster(manager);
    if (!unit->GetDefinition(grants)) return;
    const Simulation::History::Id type = unit->GetType(), id = player->GetID();
    if (Simulation::History::Hash(id) >= manager.traits.size()) return;
    const auto definitions = game.GetSignals().unit_definitions;
    // The common unit table owns the domain. Production metadata supplies both optional references.
    const auto* row = Simulation::History::Hash(type) < definitions.size() ? &definitions[type] : nullptr;
    if (row && row->trait != -1) {
        const auto& traits = manager.traits.at(id);
        const auto has = [&](auto values) { return std::ranges::find(values, row->trait) != values.end(); };
        if (traits.civilization && traits.leader && (has(*traits.civilization) || has(*traits.leader)) &&
            !HasMomentWithData(0x69770679, Simulation::History::unit_type, type, id)) {
            Moment moment(0x69770679, id, unit->GetLocation());
            moment.SetExtraData(Simulation::History::unit_type, type);
            HandleMoment(moment);
        }
    }
    if (row && row->strategic_resource != -1) {
        const auto units = grants.players.find(id);
        if (units != grants.players.end() && Simulation::History::Hash(type) < units->second.build_units.size() &&
            units->second.GetBuildUnit(type) == type) {
            const Simulation::History::Id index = row->strategic_resource;
            constexpr Simulation::History::Hash world = 0x60c5d5f2, personal = 0xdcff48fb;
            const bool previous = HasMomentWithData(world, Simulation::History::resource, index, -1);
            if (!previous || (!HasMomentWithData(world, Simulation::History::resource, index, id) &&
                              !HasMomentWithData(personal, Simulation::History::resource, index, id))) {
                Moment moment(previous ? personal : world, id, unit->GetLocation());
                moment.SetExtraData(Simulation::History::unit_type, type);
                moment.SetExtraData(Simulation::History::resource, index);
                HandleMoment(moment);
            }
        }
    }
    switch (Simulation::History::domain(manager, *unit)) {
    case 0: Simulation::History::first_domain(*this, *player, *unit, type, 0x1269d6e0, 0x08ac7f62); break;
    case 1: Simulation::History::first_domain(*this, *player, *unit, type, 0x34c90daf, 0x3f0506ae); break;
    }
}

// Linux XP2 RVA 0x29e7650
bool UnitCorpsFormedMomentDispatcher::InitializeUnitPromoted() {
    const auto& grants = Simulation::History::roster(manager);
    spy = grants.FindIndex("UNIT_SPY");
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().unit_promoted.Subscribe(
            [self = *this](const Unit* unit, Simulation::History::Id level) { self.OnUnitPromoted(unit, level); }));
    return true;
}

// Linux XP2 RVA 0x29eb350
void UnitCorpsFormedMomentDispatcher::OnUnitPromoted(const Unit* unit, Simulation::History::Id level) const {
    if (!unit) return;
    const Simulation::History::Id type = unit->GetType(), player = unit->GetOwner();
    const bool is_spy = type == spy;
    if (level != (is_spy ? 4 : 5)) return;
    const Simulation::History::Hash initial = is_spy ? 0x382c8608 : 0x078c91b9;
    const Simulation::History::Hash repeat = is_spy ? 0xa91f8d0f : 0xdf3ac57b;
    Moment moment(HasMoment(initial, player) ? repeat : initial, player, Simulation::PlotCoord::Default());
    moment.SetExtraData(Simulation::History::unit_type, type);
    if (is_spy) {
        const auto names = manager.eras.game.GetSignals().citizen_names;
        const auto& name = Simulation::History::Hash(unit->citizen_name) < names.size()
            ? names[unit->citizen_name] : unit->veteran_name;
        if (!name.empty()) moment.SetUnitCitizenName(name);
    }
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e7740
bool UnitCorpsFormedMomentDispatcher::InitializeArmyFormed() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().unit_army_formed.Subscribe(
            [self = *this](const Unit* unit) { self.OnArmyFormed(unit); }));
    return true;
}

} // namespace GameCore::Game::History

namespace Simulation::History {

namespace {
void formation(const GameCore::Game::History::IHistoricMomentDispatcher& dispatcher, const Unit& unit, Hash world, Hash personal) {
    const Id id = unit.GetOwner();
    if (const auto event = first(dispatcher, id, world, personal)) {
        GameCore::Game::History::Moment moment(*event, id, PlotCoord::Default());
        moment.SetExtraData(unit_type, unit.GetType());
        dispatcher.HandleMoment(moment);
    }
}
} // namespace

}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e77b0
void UnitCorpsFormedMomentDispatcher::OnArmyFormed(const Unit* unit) const {
    if (!unit) return;
    if (Simulation::History::domain(manager, *unit) == 0) Simulation::History::formation(*this, *unit, 0x88d28840, 0x5c0637b2);
    else Simulation::History::formation(*this, *unit, 0x73bd1a0c, 0x356a7e0e);
}

// Linux XP2 RVA 0x29e78d0
bool UnitCorpsFormedMomentDispatcher::InitializeCorpsFormed() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().unit_corps_formed.Subscribe(
            [self = *this](const Unit* unit) { self.OnCorpsFormed(unit); }));
    return true;
}

// Linux XP2 RVA 0x29e7940
void UnitCorpsFormedMomentDispatcher::OnCorpsFormed(const Unit* unit) const {
    if (!unit) return;
    if (Simulation::History::domain(manager, *unit) == 0) Simulation::History::formation(*this, *unit, 0x789f7c18, 0x660e4c26);
    else Simulation::History::formation(*this, *unit, 0x21c8f156, 0xc533751e);
}

// Linux XP2 RVA 0x29e34a0
bool UnitCorpsFormedMomentDispatcher::InitializeHeroCreated() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().hero_created.Subscribe(
            [self = *this](Unit* unit, Simulation::History::Id hero) { self.OnHeroCreated(unit, hero); }));
    return true;
}

// Linux XP2 RVA 0x29e3510
void UnitCorpsFormedMomentDispatcher::OnHeroCreated(Unit* unit, Simulation::History::Id hero) const {
    const auto* heroes = Simulation::History::roster(manager).hero_manager;
    if (!unit || !heroes || !heroes->classes.contains(hero)) return;
    const auto* player = Simulation::History::owner(manager, *unit);
    if (!player) return;
    const Simulation::History::Id id = player->GetID();
    const auto* stats = player->GetStats();
    if (!stats && heroes->players.contains(id)) stats = &heroes->players.at(id).stats;
    if (!stats) return;
    const bool recall = stats->GetNumUnitsConstructed(heroes->GetHeroClassUnitType(hero)) > 0;
    const Simulation::History::Hash initial = recall ? 0x29e380a0 : 0xa643863a;
    const Simulation::History::Hash repeat = recall ? 0xf2084e48 : 0x8e842ff9;
    Moment moment(HasMoment(initial, id) ? repeat : initial, id, unit->GetLocation());
    moment.SetExtraData(Simulation::History::hero_class, hero);
    HandleMoment(moment);
    if (Simulation::History::domain(manager, *unit) == 0)
        Simulation::History::first_domain(*this, *player, *unit, unit->GetType(), 0x1269d6e0, 0x08ac7f62);
}

// Linux XP2 RVA 0x29e3730
bool UnitCorpsFormedMomentDispatcher::InitializeHeroExpired() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().hero_expired.Subscribe(
            [self = *this](Unit* unit, Simulation::History::Id hero) { self.OnHeroExpired(unit, hero); }));
    return true;
}

// Linux XP2 RVA 0x29e37a0
void UnitCorpsFormedMomentDispatcher::OnHeroExpired(Unit* unit, Simulation::History::Id hero) const {
    const auto* heroes = Simulation::History::roster(manager).hero_manager;
    if (!unit || !heroes || !heroes->classes.contains(hero)) return;
    const auto* player = Simulation::History::owner(manager, *unit);
    if (!player) return;
    const Simulation::History::Id id = player->GetID();
    Moment moment(HasMoment(0x53fde071, id) ? 0x25f6750a : 0x53fde071, id, unit->GetLocation());
    moment.SetExtraData(Simulation::History::hero_class, hero);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e7f90
bool UnitCorpsFormedMomentDispatcher::InitializeConcert() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().unit_tourism_bomb.Subscribe(
            [self = *this](const Unit* unit, const Simulation::PlotCoord& where, Simulation::History::Id tourism, Simulation::History::Id result) {
                self.OnConcert(unit, where, tourism, result);
            }));
    return true;
}

// Linux XP2 RVA 0x29e8000
void UnitCorpsFormedMomentDispatcher::OnConcert(const Unit* unit, const Simulation::PlotCoord& where, Simulation::History::Id, Simulation::History::Id) const {
    if (!unit || !where.IsValid()) return;
    const Simulation::History::Id player = unit->GetOwner();
    const auto event = Simulation::History::first(*this, player, 0x5da58aee, 0x544219bf);
    if (!event) return;
    Moment moment(*event, player, where);
    moment.SetExtraData(Simulation::History::unit_type, unit->GetType());
    // A venue can belong to a city without being its center.
    const auto* map = manager.eras.game.map;
    if (const auto* plot = map ? map->GetPlot(where) : nullptr) {
        const auto& tile = manager.cities.terrain.builder.yields.plots.at(plot->index);
        const auto key = Simulation::TeleportOperations::GetOwningCity(tile);
        if (key.IsValid())
            if (const auto* city = manager.cities.GetCity(key.owner, key.id)) moment.SetCityName(city->name);
    }
    HandleMoment(moment);
}

// XP2 pending 0x29ed970
void UnitCorpsFormedMomentDispatcher::Destruct() {
    /* XP2 assembly
    0x29ed970: push   rbx
    0x29ed971: mov    rbx,rdi
    0x29ed974: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed979: mov    rdi,rbx
    0x29ed97c: pop    rbx
    0x29ed97d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29ed970);
}

// XP2 pending 0x29f4030
void UnitCorpsFormedMomentDispatcher::Construct() {
    /* XP2 assembly
    0x29f4030: push   rbx
    0x29f4031: mov    rbx,rdi
    0x29f4034: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f4039: mov    rax,QWORD PTR [rip+0x112b500]        # 3b1f540 <vtable for GameCore::Game::History::UnitCorpsFormedMomentDispatcher+0x4e738>
    0x29f4040: add    rax,0x10
    0x29f4044: mov    QWORD PTR [rbx],rax
    0x29f4047: pop    rbx
    0x29f4048: ret
    */
    ::xp2::unimplemented(0x29f4030);
}

} // namespace GameCore::Game::History
