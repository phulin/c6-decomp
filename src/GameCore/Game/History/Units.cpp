#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Game/History/Units.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

#include <algorithm>

namespace Simulation::History {
namespace {
using Unit = GameCore::Unit::Instance;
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

using Unit = GameCore::Unit::Instance;

// Linux XP2 RVA 0x29e7a60
bool UnitCreatedMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().unit_created,
            [self = *this](const Unit* unit, const GameCore::City::Instance* city) { self.OnSignal(unit, city); });
    return true;
}

// Linux XP2 RVA 0x29e7ad0
void UnitCreatedMomentDispatcher::OnSignal(const Unit* unit, const GameCore::City::Instance*) const {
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
bool UnitPromotedMomentDispatcher::Initialize() {
    const auto& grants = Simulation::History::roster(manager);
    spy = grants.FindIndex("UNIT_SPY");
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().unit_promoted,
            [self = *this](const Unit* unit, Simulation::History::Id level) { self.OnUnitPromoted(unit, level); });
    return true;
}

// Linux XP2 RVA 0x29eb350
void UnitPromotedMomentDispatcher::OnUnitPromoted(const Unit* unit, Simulation::History::Id level) const {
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
bool UnitArmyFormedMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().unit_army_formed,
            [self = *this](const Unit* unit) { self.OnSignal(unit); });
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
void UnitArmyFormedMomentDispatcher::OnSignal(const Unit* unit) const {
    if (!unit) return;
    if (Simulation::History::domain(manager, *unit) == 0) Simulation::History::formation(*this, *unit, 0x88d28840, 0x5c0637b2);
    else Simulation::History::formation(*this, *unit, 0x73bd1a0c, 0x356a7e0e);
}

// Linux XP2 RVA 0x29e78d0
bool UnitCorpsFormedMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().unit_corps_formed,
            [self = *this](const Unit* unit) { self.OnSignal(unit); });
    return true;
}

// Linux XP2 RVA 0x29e7940
void UnitCorpsFormedMomentDispatcher::OnSignal(const Unit* unit) const {
    if (!unit) return;
    if (Simulation::History::domain(manager, *unit) == 0) Simulation::History::formation(*this, *unit, 0x789f7c18, 0x660e4c26);
    else Simulation::History::formation(*this, *unit, 0x21c8f156, 0xc533751e);
}

// Linux XP2 RVA 0x29e34a0
bool HeroCreated::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().hero_created,
            [self = *this](Unit* unit, Simulation::History::Id hero) { self.OnSignal(unit, hero); });
    return true;
}

// Linux XP2 RVA 0x29e3510
void HeroCreated::OnSignal(Unit* unit, Simulation::History::Id hero) const {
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
bool HeroExpired::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().hero_expired,
            [self = *this](Unit* unit, Simulation::History::Id hero) { self.OnSignal(unit, hero); });
    return true;
}

// Linux XP2 RVA 0x29e37a0
void HeroExpired::OnSignal(Unit* unit, Simulation::History::Id hero) const {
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
bool UnitTourismBombMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().unit_tourism_bomb,
            [self = *this](const Unit* unit, const Simulation::PlotCoord& where, Simulation::History::Id tourism, Simulation::History::Id result) {
                self.OnSignal(unit, where, tourism, result);
            });
    return true;
}

// Linux XP2 RVA 0x29e8000
void UnitTourismBombMomentDispatcher::OnSignal(const Unit* unit, const Simulation::PlotCoord& where, Simulation::History::Id, Simulation::History::Id) const {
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
            if (const auto* city = manager.cities.GetCity(int(key.GetOwner()), key.GetID())) moment.SetCityName(city->name);
    }
    HandleMoment(moment);
}

} // namespace GameCore::Game::History
