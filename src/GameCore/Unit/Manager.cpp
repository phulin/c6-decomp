#include "GameCore/Unit/Manager.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "GameCore/District/Turn.hpp"
#include "GameCore/Reporting/Notification/PromoteUnit.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/GameStream.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameEffects/Validation.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

#include <algorithm>
#include <limits>

namespace GameCore::Unit {

// Linux XP2 RVA 0x26afa70
EraTypes Manager::GetEra(Definition::UnitReference unit) const {
    if (!unit) return EraTypes(-1);
    auto result = EraTypes(-1);
    auto* context = Context::Globals::GetContext();
    if (context) {
        const auto& eras = Definitions::GetEraDefinitions();
        const auto* start = eras.Find(context->GetConfiguration().GetStartEra());
        if (!start) throw std::logic_error("Missing start era definition");
        result = EraTypes(start->GetChronologyIndex());
    }

    int latest = std::numeric_limits<int>::min();
    const auto consider = [&](const auto* prerequisite) {
        if (!prerequisite) return;
        const auto index = prerequisite->GetEraReference();
        if (index == -1) return;
        // The simulator stores prerequisite era references as collection indices.
        const auto* era = context ? Definitions::GetEraDefinitions().At(index) : nullptr;
        if (context && !era) return;
        const int chronology = era ? era->GetChronologyIndex() : world.grants.game.config.eras.at(index).chronology;
        if (chronology > latest) {
            latest = chronology;
            result = era ? EraTypes(era->GetCollectionIndex()) : EraTypes(index);
        }
    };
    consider(unit->GetPrereqTechReference());
    consider(unit->GetPrereqCivicReference());
    return result;
}

// Linux XP2 RVA 0x26aece0
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.unit_manager_index));
}

// Linux XP2 RVA 0x26aed00
Manager* Manager::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.unit_manager_index));
}

// Linux XP2 RVA 0x26aed20
void Manager::RegisterComponent(Simulation::Components::Game& game, const char* name, GameCore::Game::CreateComponentFunc factory) {
    game.unit_manager_index = game.RegisterComponent(name, std::move(factory));
    game.unit_manager_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x26aeda0
std::unique_ptr<Manager> Manager::CreateComponent(GameCore::City::Placement& world) {
    return std::make_unique<Manager>(world);
}

// Linux XP2 RVA 0x26aee10
Manager::Manager(GameCore::City::Placement& state) : world(state) {}

Simulation::UnitLifetime::Pairings& Manager::GetPairings() {
    if (auto* game = dynamic_cast<Simulation::Components::Game*>(parent))
        return ObjectPairing::Manager::GetInstance(*game);
    if (!standalone_pairings) standalone_pairings = ObjectPairing::Manager::CreateComponent();
    return *standalone_pairings;
}

// Linux XP2 RVA 0x26aee60
void Manager::Initialize(GameCore::Game::IInstance* game) {
    parent = game;
    if (game) standalone_pairings.reset();
}

// Linux XP2 RVA 0x26aee70
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x26aee80
void Manager::Reset() {
    auto* game = parent;
    Uninitialize();
    Initialize(game);
}

// Linux XP2 RVA 0x26af880
void Manager::ChangeMovesRemaining(const Instance& unit, Simulation::UnitLifetime::Id whole_moves) {
    auto& grants = world.grants;
    const auto delta = static_cast<Simulation::UnitLifetime::Id>(static_cast<std::uint32_t>(whole_moves) << 8);
    grants.players.at(unit.owner).movement.ChangeUnitMovesRemaining(unit.id, delta, grants.reports);
}

// Linux XP2 RVA 0x26af8b0
void Manager::FinishMoves(const Instance& unit) {
    auto& grants = world.grants;
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
}

} // namespace GameCore::Unit

namespace Simulation::UnitLifetime {

// Linux XP2 RVA 0x20e82e0
Component GetComponentID(const GameCore::Unit::Instance& unit) {
    return {GameCore::PlayerTypes(unit.owner), unit.id, GameCore::Player::ComponentID::UNIT};
}

// Linux XP2 RVA 0x2d31aa0
void RemovePromotableUnit(GameCore::Reporting::Notification::PromoteUnit& notice, Component unit) {
    if (unit == empty) return;
    for (auto it = notice.units.begin(); it != notice.units.end();) {
        if (*it != unit) {
            ++it;
            continue;
        }
        it = notice.units.erase(it);
        if (notice.GetTarget() == unit && !notice.units.empty()) {
            notice.SetTarget(notice.units.front());
        }
    }
}

}

namespace GameCore::Unit {

// XP2 ignores the optional placement parameters and always passes (1, 0).
// Linux XP2 RVA 0x2ba5450
Instance* Manager::Create(Simulation::UnitLifetime::Id owner, Simulation::Initialization::Hash type, Simulation::UnitLifetime::Id x, Simulation::UnitLifetime::Id y, Simulation::Initialization::Hash city) {
    auto* unit = world.grants.Create(owner, type, city);
    if (!unit) return nullptr;
    if (world.grants.Set(*unit, x, y, 1, 0)) return unit;
    world.Destroy(unit);
    return nullptr;
}

// Linux XP2 RVA 0x2c15870
Instance* Manager::EditUnit(GameCore::Player::ComponentID key) const {
    if (!key.IsValid()) return nullptr;
    auto& players = world.grants.players;
    const auto it = players.find(int(key.GetOwner()));
    return it == players.end() ? nullptr : it->second.FindByID(key.GetID());
}

// Linux XP2 RVA 0x2920240
bool Manager::IsBesieged(const Simulation::UnitLifetime::District& district, Simulation::PlotCoord location) const {
    const auto player = world.players.find(district.city.owner);
    const auto* city = player == world.players.end() ? nullptr
        : Simulation::TeleportOperations::FindCity(player->second, district.city.id);
    if (city ? city->GetCombat().HasSiegeProtection() : district.siege_protection) return false;
    const auto owner = district.city.owner;
    if (best_defender(owner, location)) return true;
    auto& grants = world.grants;
    bool surrounded = true;
    for (Simulation::UnitLifetime::Id direction = 0; direction < 6; ++direction) {
        const auto* plot = grants.game.map->GetAdjacentPlot(location, direction);
        if (!plot || !plot->location.IsValid() || world.plots.at(plot->index).impassable) continue;
        for (const auto& key : grants.occupants.GetUnits(plot->location)) {
            const auto* unit = EditUnit(key);
            if (unit && auto_siege(*unit) && at_war(owner, int(key.GetOwner()))) return true;
        }
        // Even after finding a gap, a later unit can impose a siege.
        if (!enemy_or_zoc(owner, plot->location)) surrounded = false;
    }
    return surrounded;
}

// Linux XP2 RVA 0x2920480
void Manager::SetSiegeStatus(Simulation::UnitLifetime::District& district, bool value) {
    if (district.state.besieged == value) return;
    district.state.besieged = value;
    if (report_siege) report_siege(district.city, value);
}

// Linux XP2 RVA 0x2be1ff0
void Manager::CheckSiegePlot(Simulation::PlotCoord center, Simulation::UnitLifetime::Id owner, const GameCore::Map::IInstance::Plot& plot) {
    const auto& map = *world.grants.game.map;
    if (plot.location == center || map.GetPlotDistance(map.GetPlotIndex(center), plot.index) > 3) return;
    const auto& tile = world.plots.at(plot.index);
    if (tile.owner == -1 || !tile.city || tile.owner == owner) return;
    const auto it = districts.find(plot.index);
    if (it == districts.end()) return;
    SetSiegeStatus(it->second, IsBesieged(it->second, plot.location));
}

// Linux XP2 RVA 0x2be1ab0
void Manager::CheckForSiegeNear(Simulation::PlotCoord center, Simulation::UnitLifetime::Id owner) {
    world.grants.game.map->IterateNeighbors(center.x, center.y, 3, [&](const GameCore::Map::IInstance::Plot* plot) {
        CheckSiegePlot(center, owner, *plot);
    });
}

// Linux XP2 RVA 0x26af000
bool Manager::DestroyUnit(Instance* unit, bool delay) {
    if (!unit) return false;
    auto& grants = world.grants;
    const auto& map = *grants.game.map;
    const auto layer = unit->layer;
    for (Simulation::UnitLifetime::Id direction = 0; direction < 6; ++direction) {
        const auto* plot = map.GetAdjacentPlot(unit->operations.location, direction);
        if (!plot) continue;
        for (const auto& key : grants.occupants.GetUnits(plot->location, layer)) {
            const auto* other = EditUnit(key);
            if (!other) continue;
            auto& player = grants.players.at(other->owner);
            auto& roster = player.movement;
            const auto group = roster.units.at(other->id).formation;
            if (!group || !roster.formations.at(*group).HasMovedIntoZOC()) continue;
            const auto location = roster.formations.at(*group).GetLocation();
            const bool moved = map.GetPlot(location) && in_zoc(other->owner, *group, location);
            roster.SetHasMovedIntoZOC(*group, moved, grants.reports);
        }
    }

    // Each child unlinks itself. XP2 copies the list and resolves every ID
    // through the dying unit's owner, regardless of the owner in the key.
    auto& pairings = GetPairings();
    const auto children = pairings.GetChildren(Simulation::UnitLifetime::GetComponentID(*unit));
    for (const auto& child : children) {
        if (auto* found = grants.players.at(unit->owner).FindByID(child.GetID())) {
            Kill(found, true, -1);
        }
    }
    const auto key = Simulation::UnitLifetime::GetComponentID(*unit);
    pairings.RemoveChild(pairings.GetParent(key), key);
    CheckForSiegeNear(unit->operations.location, unit->owner);
    if (delay) {
        if (!unit->operations.IsDelayedDeath()) world.DelayedDestroy(unit);
    } else {
        world.Destroy(unit);
    }
    return true;
}

// Linux XP2 RVA 0x26aeff0
bool Manager::Kill(Instance* unit, bool delay, Simulation::UnitLifetime::Id) {
    return DestroyUnit(unit, delay);
}

// Bind the combat callbacks to the roster. The reference can expire in Kill.
// Linux XP2 RVA 0x26aeff0
void Manager::Kill(Simulation::Combat::MeleeUnit& health, bool delay, Simulation::UnitLifetime::Id player) {
    Kill(EditUnit({GameCore::PlayerTypes(health.owner), health.id, GameCore::Player::ComponentID::UNIT}), delay, player);
}

// Linux XP2 RVA 0x26af300
bool Manager::DoDelayedDeath(Instance& unit) {
    return Simulation::Combat::DoDelayedDeath(unit.health, *this);
}

} // namespace GameCore::Unit

namespace Simulation::Initialization {

// Linux XP2 RVA 0x2c1c180
void ConstructUnitBase(GameCore::Unit::Instance& unit, Simulation::Movement::Unit& moving) {
    unit = GameCore::Unit::Instance{0, 0, none};
    unit.direction = unit.ai_type = 0;
    unit.trade.definition = unit.trade.trader = false;
    moving = {};
    moving.type = moving.owner = moving.original_owner = 0;
}

// Linux XP2 RVA 0x2c128b0
void ConstructUnitCommon(GameCore::Unit::Instance& unit, Simulation::Movement::Unit& moving) {
    ConstructUnitBase(unit, moving);
    unit.operations.automation = 0;
    moving.activity = 0;
    moving.domain = 0;
}

// XP2's child components point at their parent. Bind our copied keys to
// the reserved slot before any external views borrow the new entry.
static void bind_slot(GameCore::Unit::Instance& unit, Simulation::Movement::Unit& moving, Id owner, Hash id) {
    unit.owner = unit.health.owner = moving.owner = owner;
    unit.id = unit.health.id = id;
    // The standalone roster uses -1 for a null definition.
    unit.type = moving.type = -1;
}

// Linux XP2 RVA 0x2c24f10
void ConstructUnit(GameCore::Unit::Instance& unit, Simulation::Movement::Unit& moving, StartingGrants* grants) {
    const Id owner = unit.owner;
    const Hash id = unit.id;
    ConstructUnitCommon(unit, moving);
    bind_slot(unit, moving, owner, id);
    unit.roster = grants;
    if (grants) unit.unit_services = grants->unit_services;
    unit.controller = 0;
    unit.military_formation = 0;
    moving.attacks_remaining = 0;
    unit.vision.see_hidden = 0;
    unit.unresolved_formation = 0;

    unit.archaeology.Initialize(unit.id);
    if (grants && grants->construct_component)
        grants->construct_component(UnitComponent::espionage, unit);
    if (grants && grants->experience) grants->GetExperience(unit).Initialize();
    unit.EditGreatPerson().Initialize(&unit);
    unit.trade.Initialize({owner, id});
    unit.religion.Initialize(unit, moving, {});
    unit.EditRockBand().Initialize(&unit);
    if (grants && grants->construct_component)
        grants->construct_component(UnitComponent::rock_band, unit);
    GameCore::Unit::Hero{}.Initialize(unit);

    unit.archive.formation_changed = OnFormationIDChanged;
    unit.archive.priority = 1;
    unit.archive.full_payload_delta_union = true;
}

// A normal assignment replaces both the cached link and the serialized ID.
void AssignFormation(GameCore::Unit::Instance& unit, Simulation::Movement::Unit& moving, std::optional<Hash> value) {
    unit.unresolved_formation.reset();
    FormationCommands::SetFormation(moving, value);
}

// A stream or delta can carry a different generation for a live slot.
void RestoreFormationLink(GameCore::Unit::Instance& unit, StartingGrants& grants, Hash value) {
    auto& player = grants.players.at(unit.owner).movement;
    auto& moving = player.units.at(unit.id);
    const auto* group = player.formations.Find(value);
    moving.formation = group ? std::optional{group->GetID()} : std::nullopt;
    unit.unresolved_formation = value != moving.formation.value_or(none) ? std::optional{value} : std::nullopt;
}

// Linux XP2 RVA 0x2c263c0
void OnFormationIDChanged(GameCore::Unit::Instance& unit, StartingGrants& grants, Hash value) {
    RestoreFormationLink(unit, grants, value);
}

}

namespace GameEffects {

// Linux XP2 RVA 0x233dde0
std::uint32_t Validation::CheckNoUnitReferences(const GameCore::Unit::Instance* unit) const {
    if (log_priority < 3) return 0;
    std::uint32_t count = 0;
    for (const auto& [id, reference] : objects.GetObjects()) {
        auto object = reference.lock();
        const auto* owner = dynamic_cast<const GameEffects::Objects::Unit*>(object.get());
        if (!owner || owner->GetUnit() != unit) continue;
        if (count == 0 && warning) warning();
        if (log_references) log_references(object);
        ++count;
    }
    return count;
}

} // namespace GameEffects

namespace GameCore::Unit {

// Linux XP2 RVA 0x26b0d10
std::optional<std::uint64_t>& Instance::GetAutoArchive() { return archive_id; }

} // namespace GameCore::Unit

namespace Simulation::Initialization {

// Linux XP2 RVA 0x2ba54a0
GameCore::Unit::Instance* GrantPlayer::CreateAt(Simulation::Movement::Id key) {
    return AddUnitSlotAt(key);
}

}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c283c0
void Instance::PostAutoArchiveCreate(Simulation::Initialization::StartingGrants& grants) {
    archive_id = Simulation::UnitLifetime::GetComponentID(*this).GetBits();
    auto& player = grants.players.at(owner).movement;
    auto& moving = player.units.at(id);
    const auto key = moving.formation.value_or(unresolved_formation.value_or(Simulation::Initialization::none));
    const auto* group = player.formations.Find(key);
    Simulation::Initialization::AssignFormation(*this, moving, group ? std::optional{group->GetID()} : std::nullopt);
}

// Linux XP2 RVA 0x26afd90
Instance* Manager::CreateUnit(GameCore::Player::ComponentID header,
        const std::function<void(Instance&, Simulation::Movement::Unit&)>& load) {
    auto& player = world.grants.players.at(int(header.GetPlayer()));
    auto* unit = player.CreateAt(header.GetID());
    if (!unit) return nullptr;
    load(*unit, player.movement.units.at(unit->id));
    unit->PostAutoArchiveCreate(world.grants);
    return unit;
}

// Linux XP2 RVA 0x26afe20
bool Manager::DestroyUnit(GameCore::Player::ComponentID header) {
    auto* unit = EditUnit(header);
    if (!unit) return false;
    Kill(unit, false, -1);
    return true;
}

// Linux XP2 RVA 0x26afe80
GameCore::Formation::Instance* Manager::CreateFormation(GameCore::Player::ComponentID header,
        const std::function<void(GameCore::Formation::Instance&)>& load) {
    auto& groups = world.grants.players.at(int(header.GetPlayer())).movement.formations;
    auto* group = groups.CreateAt(header.GetID());
    if (!group) return nullptr;
    load(*group);
    group->PostAutoArchiveCreate(world.grants);
    return group;
}

// Linux XP2 RVA 0x26aff10
bool Manager::DestroyFormation(GameCore::Player::ComponentID header) {
    auto& groups = world.grants.players.at(int(header.GetPlayer())).movement.formations;
    const auto* group = groups.Find(header.GetID());
    if (!group) return false;
    world.DestroyFormation(int(header.GetPlayer()), group->GetID());
    return true;
}

// Linux XP2 RVA 0x26b1660
MovementNode::MovementNode() : result{0, 0, 0, -1, -1} {}

// Linux XP2 RVA 0x26aec20
void MovementNode::Copy(const GameCore::Pathfinder::ResultNode& node) { result = node; }

// Linux XP2 RVA 0x26aff80
bool Manager::GetMoveToPath(GameCore::Player::ComponentID key, std::uint32_t destination, std::vector<MovementNode>& nodes,
                            std::vector<Simulation::UnitLifetime::Id>& crossings, const Simulation::UnitLifetime::PathInputs& inputs) const {
    crossings.clear();
    const auto& map = *world.grants.game.map;
    if (destination >= static_cast<std::uint32_t>(map.GetPlotCount())) return false;
    nodes.clear();
    const auto* unit = EditUnit(key);
    const auto* plot = map.GetPlot(static_cast<Simulation::UnitLifetime::Id>(destination));
    if (!unit || !plot) return false;
    const auto& moving = world.grants.players.at(unit->owner).movement.units.at(unit->id);
    const bool attack = moving.can_attack;
    const auto flags = attack && moving.GetAttacksRemaining() > 0 ? 0x4010u : 0x4000u;
    GameCore::Pathfinder::ResultNodeArray cache;
    if (inputs.test_move(&cache, plot->location, flags) <= 0) return false;

    const Simulation::Movement::Grid grid{map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY()};
    const auto& path = cache.GetPathNodeArray();
    nodes.resize(path.size());
    std::int16_t entry = -1;
    for (std::size_t i = path.size(); i > 0; --i) {
        auto& node = nodes[i - 1];
        node.Copy(path[i - 1]);
        node.entry_source = entry;
        entry = -1;
        const auto from = node.result.GetLocation();
        const auto source = map.GetPlotIndex(from);
        const bool revealed = inputs.sight.IsRevealed(source);
        const auto& edge = inputs.edges[source];
        if (i == 1) continue;
        const auto to = path[i - 2].GetLocation();
        if (edge.river_count > 0 && edge.IsRiverCrossing(map.GetDirectionToPlot(from, to)) &&
            (inputs.sight.IsRevealed(source) || (map.IsPlot(to) && inputs.sight.IsRevealed(to))))
            crossings.push_back(source);
        if (!revealed || from == to || grid.IsAdjacentPlotCoord(from, to)) continue;
        const auto* first = inputs.routes.GetPortalAtPlot(from);
        const auto* second = inputs.routes.GetPortalAtPlot(to);
        if (!first || !second) continue;
        if (const auto* area = inputs.routes.GetSharedArea(from, to)) {
            node.exit_source = static_cast<std::int16_t>(inputs.routes.GetSourcePlotInArea(area, first->GetSourcePlots()));
            entry = static_cast<std::int16_t>(inputs.routes.GetSourcePlotInArea(area, second->GetSourcePlots()));
        }
    }
    return true;
}

// Linux XP2 RVA 0x26aee30
// Linux XP2 RVA 0x26aee40
Manager::~Manager() = default;

// XP2 pending 0x26b1700
void MovementNode::Construct(GameCore::Unit::MovementNode &&) {
    /* XP2 assembly
    0x26b1700: push   r14
    0x26b1702: push   rbx
    0x26b1703: push   rax
    0x26b1704: mov    rbx,rsi
    0x26b1707: mov    r14,rdi
    0x26b170a: call   1f4ccf0 <GameCore::Pathfinder::ResultNode::ResultNode(GameCore::Pathfinder::ResultNode&&)@plt>
    0x26b170f: mov    eax,DWORD PTR [rbx+0x10]
    0x26b1712: mov    DWORD PTR [r14+0x10],eax
    0x26b1716: add    rsp,0x8
    0x26b171a: pop    rbx
    0x26b171b: pop    r14
    0x26b171d: ret
    */
    ::xp2::unimplemented(0x26b1700);
}

} // namespace GameCore::Unit
