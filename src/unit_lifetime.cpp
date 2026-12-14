#include "c6/unit_lifetime.hpp"
#include "c6/effect_owners.hpp"
#include "c6/heroes.hpp"
#include "c6/roster_lifetime.hpp"
#include "c6/espionage.hpp"
#include "c6/formation_commands.hpp"
#include "c6/routes.hpp"
#include "c6/terrain.hpp"
#include "c6/visibility.hpp"
#include "c6/teleport_operations.hpp"

#include <algorithm>

namespace c6::unit_lifetime {

// Linux XP2 RVA 0x26aece0
const Manager* Manager::Get(const components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.unit_manager_index));
}

// Linux XP2 RVA 0x26aed00
Manager* Manager::Edit(components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.unit_manager_index));
}

// Linux XP2 RVA 0x26aed20
void Manager::RegisterComponent(components::Game& game, const char* name, components::Factory factory) {
    game.unit_manager_index = game.RegisterComponent(name, std::move(factory));
    game.unit_manager_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x26aeda0
std::unique_ptr<Manager> Manager::CreateComponent(found_city::World& world) {
    return std::make_unique<Manager>(world);
}

// Linux XP2 RVA 0x26aee10
Manager::Manager(found_city::World& state) : world(state) {}

// Linux XP2 RVA 0x26aee60
void Manager::Initialize(components::Game* parent) { game = parent; }

// Linux XP2 RVA 0x26aee70
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x26aee80
void Manager::Reset() {
    auto* parent = game;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x26af880
void Manager::ChangeMovesRemaining(const StartingUnit& unit, Id whole_moves) {
    auto& grants = world.grants;
    const auto delta = static_cast<Id>(static_cast<std::uint32_t>(whole_moves) << 8);
    grants.players.at(unit.owner).movement.ChangeUnitMovesRemaining(unit.id, delta, grants.reports);
}

// Linux XP2 RVA 0x26af8b0
void Manager::FinishMoves(const StartingUnit& unit) {
    auto& grants = world.grants;
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
}

// Linux XP2 RVA 0x20e82e0
Component GetComponentID(const StartingUnit& unit) {
    return {static_cast<std::int16_t>(unit.owner), 1, unit.id};
}

// Linux XP2 RVA 0x2d31aa0
void RemovePromotableUnit(PromoteUnit& notice, Component unit) {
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

// XP2 ignores the optional placement parameters and always passes (1, 0).
// Linux XP2 RVA 0x2ba5450
StartingUnit* Manager::Create(Id owner, initialization::Hash type, Id x, Id y, initialization::Hash city) {
    auto* unit = world.grants.Create(owner, type, city);
    if (!unit) return nullptr;
    if (world.grants.Set(*unit, x, y, 1, 0)) return unit;
    world.Destroy(unit);
    return nullptr;
}

// Linux XP2 RVA 0x2c15870
StartingUnit* Manager::EditUnit(Occupant key) const {
    if (key.owner == -1 || key.id == UINT32_MAX) return nullptr;
    auto& players = world.grants.players;
    const auto it = players.find(key.owner);
    return it == players.end() ? nullptr : it->second.FindByID(key.id);
}

// Linux XP2 RVA 0x2920240
bool Manager::IsBesieged(const District& district, PlotCoord location) const {
    const auto player = world.players.find(district.city.owner);
    const auto* city = player == world.players.end() ? nullptr
        : teleport_operations::FindCity(player->second, district.city.id);
    if (city ? city->GetCombat().HasSiegeProtection() : district.siege_protection) return false;
    const auto owner = district.city.owner;
    if (best_defender(owner, location)) return true;
    auto& grants = world.grants;
    bool surrounded = true;
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* plot = grants.game.map->GetAdjacentPlot(location, direction);
        if (!plot || !plot->location.IsValid() || world.plots.at(plot->index).impassable) continue;
        for (const auto key : grants.occupants.GetUnits(plot->location, 0)) {
            const auto* unit = EditUnit(key);
            if (unit && auto_siege(*unit) && at_war(owner, key.owner)) return true;
        }
        // Even after finding a gap, a later unit can impose a siege.
        if (!enemy_or_zoc(owner, plot->location)) surrounded = false;
    }
    return surrounded;
}

// Linux XP2 RVA 0x2920480
void Manager::SetSiegeStatus(District& district, bool value) {
    if (district.state.besieged == value) return;
    district.state.besieged = value;
    if (report_siege) report_siege(district.city, value);
}

// Linux XP2 RVA 0x2be1ff0
void Manager::CheckSiegePlot(PlotCoord center, Id owner, const Map::Plot& plot) {
    const auto& map = *world.grants.game.map;
    if (plot.location == center || map.GetPlotDistance(map.GetPlotIndex(center), plot.index) > 3) return;
    const auto& tile = world.plots.at(plot.index);
    if (tile.owner == -1 || !tile.city || tile.owner == owner) return;
    const auto it = districts.find(plot.index);
    if (it == districts.end()) return;
    SetSiegeStatus(it->second, IsBesieged(it->second, plot.location));
}

// Linux XP2 RVA 0x2be1ab0
void Manager::CheckForSiegeNear(PlotCoord center, Id owner) {
    world.grants.game.map->IterateNeighbors(center.x, center.y, 3, [&](const Map::Plot* plot) {
        CheckSiegePlot(center, owner, *plot);
    });
}

// Linux XP2 RVA 0x26af000
bool Manager::DestroyUnit(StartingUnit* unit, bool delay) {
    if (!unit) return false;
    auto& grants = world.grants;
    const auto& map = *grants.game.map;
    const auto layer = unit->layer;
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* plot = map.GetAdjacentPlot(unit->operations.location, direction);
        if (!plot) continue;
        for (const auto key : grants.occupants.GetUnits(plot->location, layer)) {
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
    const auto children = pairings.GetChildren(GetComponentID(*unit));
    for (const auto child : children) {
        if (auto* found = grants.players.at(unit->owner).FindByID(child.id)) {
            Kill(found, true, -1);
        }
    }
    const auto key = GetComponentID(*unit);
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
bool Manager::Kill(StartingUnit* unit, bool delay, Id) {
    return DestroyUnit(unit, delay);
}

// Bind the combat callbacks to the roster. The reference can expire in Kill.
// Linux XP2 RVA 0x26aeff0
void Manager::Kill(combat::MeleeUnit& health, bool delay, Id player) {
    Kill(EditUnit({health.owner, health.id}), delay, player);
}

// Linux XP2 RVA 0x26af300
bool Manager::DoDelayedDeath(StartingUnit& unit) {
    return combat::DoDelayedDeath(unit.health, *this);
}

} // namespace c6::unit_lifetime

namespace c6::initialization {

// Linux XP2 RVA 0x2c1c180
void ConstructUnitBase(StartingUnit& unit, movement::Unit& moving) {
    unit = StartingUnit{0, 0, none};
    unit.direction = unit.ai_type = 0;
    unit.trade.definition = unit.trade.trader = false;
    moving = {};
    moving.type = moving.owner = moving.original_owner = 0;
}

// Linux XP2 RVA 0x2c128b0
void ConstructUnitCommon(StartingUnit& unit, movement::Unit& moving) {
    ConstructUnitBase(unit, moving);
    unit.operations.automation = 0;
    moving.activity = 0;
    moving.domain = 0;
}

// XP2's child components point at their parent. Bind our copied keys to
// the reserved slot before any external views borrow the new entry.
static void bind_slot(StartingUnit& unit, movement::Unit& moving, Id owner, Hash id) {
    unit.owner = unit.health.owner = moving.owner = owner;
    unit.id = unit.health.id = id;
    // The standalone roster uses -1 for a null definition.
    unit.type = moving.type = -1;
}

// Linux XP2 RVA 0x2c24f10
void ConstructUnit(StartingUnit& unit, movement::Unit& moving, StartingGrants* grants) {
    const Id owner = unit.owner;
    const Hash id = unit.id;
    ConstructUnitCommon(unit, moving);
    bind_slot(unit, moving, owner, id);
    unit.controller = 0;
    unit.military_formation = 0;
    moving.attacks_remaining = 0;
    unit.vision.see_hidden = 0;
    unit.unresolved_formation = 0;

    unit.archaeology.Initialize(unit.id);
    if (grants && grants->construct_component)
        grants->construct_component(UnitComponent::espionage, unit);
    if (grants && grants->experience) grants->GetExperience(unit).Initialize();
    unit.InitializeGreatPerson();
    unit.trade.Initialize({owner, id});
    unit.religion.Initialize(unit, moving, {});
    if (grants && grants->construct_component)
        grants->construct_component(UnitComponent::rock_band, unit);
    heroes::RosterHero{}.Initialize(unit);

    unit.archive.formation_changed = OnFormationIDChanged;
    unit.archive.priority = 1;
    unit.archive.full_payload_delta_union = true;
}

// A normal assignment replaces both the cached link and the serialized ID.
void AssignFormation(StartingUnit& unit, movement::Unit& moving, std::optional<Hash> value) {
    unit.unresolved_formation.reset();
    formation_commands::SetFormation(moving, value);
}

// A stream or delta can carry a different generation for a live slot.
void RestoreFormationLink(StartingUnit& unit, StartingGrants& grants, Hash value) {
    auto& player = grants.players.at(unit.owner).movement;
    auto& moving = player.units.at(unit.id);
    const auto* group = player.formations.Find(value);
    moving.formation = group ? std::optional{group->GetID()} : std::nullopt;
    unit.unresolved_formation = value != moving.formation.value_or(none) ? std::optional{value} : std::nullopt;
}

// Linux XP2 RVA 0x2c263c0
void OnFormationIDChanged(StartingUnit& unit, StartingGrants& grants, Hash value) {
    RestoreFormationLink(unit, grants, value);
}

// Linux XP2 RVA 0x233dde0
std::uint32_t UnitValidation::CheckNoUnitReferences(const StartingUnit* unit) const {
    if (log_priority < 3) return 0;
    std::uint32_t count = 0;
    for (const auto& [id, reference] : objects.GetObjects()) {
        auto object = reference.lock();
        const auto* owner = dynamic_cast<const modifiers::events::UnitObject*>(object.get());
        if (!owner || owner->GetUnit() != unit) continue;
        if (count == 0 && warning) warning();
        if (log_references) log_references(object);
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x26b0d10
std::optional<std::uint64_t>& StartingUnit::GetAutoArchive() { return archive_id; }

// Linux XP2 RVA 0x2ba54a0
StartingUnit* GrantPlayer::CreateAt(movement::Id key) {
    return AddUnitSlotAt(key);
}

// Linux XP2 RVA 0x2c283c0
void StartingUnit::PostAutoArchiveCreate(StartingGrants& grants) {
    archive_id = unit_lifetime::GetComponentID(*this).GetBits();
    auto& player = grants.players.at(owner).movement;
    auto& moving = player.units.at(id);
    const auto key = moving.formation.value_or(unresolved_formation.value_or(none));
    const auto* group = player.formations.Find(key);
    AssignFormation(*this, moving, group ? std::optional{group->GetID()} : std::nullopt);
}

} // namespace c6::initialization

namespace c6::unit_lifetime {

// Linux XP2 RVA 0x26afd90
StartingUnit* Manager::CreateUnit(NotificationTarget header,
        const std::function<void(StartingUnit&, movement::Unit&)>& load) {
    auto& player = world.grants.players.at(header.GetPlayer());
    auto* unit = player.CreateAt(header.GetID());
    if (!unit) return nullptr;
    load(*unit, player.movement.units.at(unit->id));
    unit->PostAutoArchiveCreate(world.grants);
    return unit;
}

// Linux XP2 RVA 0x26afe20
bool Manager::DestroyUnit(NotificationTarget header) {
    auto* unit = EditUnit({header.GetPlayer(), header.GetID()});
    if (!unit) return false;
    Kill(unit, false, -1);
    return true;
}

// Linux XP2 RVA 0x26afe80
movement::Formation* Manager::CreateFormation(NotificationTarget header,
        const std::function<void(movement::Formation&)>& load) {
    auto& groups = world.grants.players.at(header.GetPlayer()).movement.formations;
    auto* group = groups.CreateAt(header.GetID());
    if (!group) return nullptr;
    load(*group);
    group->PostAutoArchiveCreate(world.grants);
    return group;
}

// Linux XP2 RVA 0x26aff10
bool Manager::DestroyFormation(NotificationTarget header) {
    auto& groups = world.grants.players.at(header.GetPlayer()).movement.formations;
    const auto* group = groups.Find(header.GetID());
    if (!group) return false;
    world.DestroyFormation(header.GetPlayer(), group->GetID());
    return true;
}

// Linux XP2 RVA 0x26b1660
MovementNode::MovementNode() : result{0, 0, 0, -1, -1} {}

// Linux XP2 RVA 0x26aec20
void MovementNode::Copy(const skip_turn::PathNode& node) { result = node; }

// Linux XP2 RVA 0x26aff80
bool Manager::GetMoveToPath(NotificationTarget key, std::uint32_t destination, std::vector<MovementNode>& nodes,
                            std::vector<Id>& crossings, const PathInputs& inputs) const {
    crossings.clear();
    const auto& map = *world.grants.game.map;
    if (destination >= static_cast<std::uint32_t>(map.GetPlotCount())) return false;
    nodes.clear();
    const auto* unit = EditUnit({key.GetOwner(), key.GetID()});
    const auto* plot = map.GetPlot(static_cast<Id>(destination));
    if (!unit || !plot) return false;
    const auto& moving = world.grants.players.at(unit->owner).movement.units.at(unit->id);
    const bool attack = inputs.can_attack ? inputs.can_attack(*unit) : moving.can_attack;
    const auto flags = attack && moving.GetAttacksRemaining() > 0 ? 0x4010u : 0x4000u;
    skip_turn::PathCache cache;
    if (inputs.test_move(&cache, plot->location, flags) <= 0) return false;

    const movement::Grid grid{map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY()};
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

} // namespace c6::unit_lifetime

#if 0 // XP2 scaffold
// GameCore::Unit::CManager
// XP2 pending 0x26b0bf0
GameCore::Unit::CManager::CManager() {
    /* XP2 assembly
    0x26b0bf0: push   rbx
    0x26b0bf1: mov    rbx,rdi
    0x26b0bf4: call   1f5bba0 <GameCore::Unit::IManager::IManager()@plt>
    0x26b0bf9: mov    rax,QWORD PTR [rip+0x1458728]        # 3b09328 <vtable for GameCore::Unit::CManager+0x56080>
    0x26b0c00: add    rax,0x10
    0x26b0c04: mov    QWORD PTR [rbx],rax
    0x26b0c07: pop    rbx
    0x26b0c08: ret
    */
    throw "TODO: reconstruct 0x26b0bf0";
}
// XP2 pending 0x26b1210
GameCore::Unit::CManager::~CManager() {
    /* XP2 assembly
    0x26b1210: ud2
    */
    throw "TODO: reconstruct 0x26b1210";
}
// XP2 pending 0x2c158d0
const char * GameCore::Unit::CManager::GetTypeName(const GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2c158d0: push   r14
    0x2c158d2: push   rbx
    0x2c158d3: push   rax
    0x2c158d4: mov    rbx,rdi
    0x2c158d7: test   rbx,rbx
    0x2c158da: je     2c1590a
    0x2c158dc: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c158e1: mov    r14,rax
    0x2c158e4: mov    rdi,rbx
    0x2c158e7: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2c158ec: mov    rdi,r14
    0x2c158ef: mov    esi,eax
    0x2c158f1: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2c158f6: test   rax,rax
    0x2c158f9: je     2c15913
    0x2c158fb: mov    rdi,rax
    0x2c158fe: add    rsp,0x8
    0x2c15902: pop    rbx
    0x2c15903: pop    r14
    0x2c15905: jmp    1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x2c1590a: lea    rax,[rip+0x35b45e]        # 2f70d6f <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x3f>
    0x2c15911: jmp    2c1591a
    0x2c15913: lea    rax,[rip+0x35b443]        # 2f70d5d <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x2d>
    0x2c1591a: add    rsp,0x8
    0x2c1591e: pop    rbx
    0x2c1591f: pop    r14
    0x2c15921: ret
    */
    throw "TODO: reconstruct 0x2c158d0";
}
// XP2 pending 0x2c15930
const char * GameCore::Unit::CManager::GetTypeName(const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x2c15930: push   rbx
    0x2c15931: mov    rbx,rdi
    0x2c15934: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2c15939: test   al,al
    0x2c1593b: je     2c1594e
    0x2c1593d: mov    rdi,rbx
    0x2c15940: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2c15945: mov    rdi,rax
    0x2c15948: pop    rbx
    0x2c15949: jmp    1f96fb0 <GameCore::Unit::CManager::GetTypeName(GameCore::Unit::Instance const*)@plt>
    0x2c1594e: lea    rax,[rip+0x35b408]        # 2f70d5d <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x2d>
    0x2c15955: pop    rbx
    0x2c15956: ret
    */
    throw "TODO: reconstruct 0x2c15930";
}
// XP2 pending 0x2c15960
const char * GameCore::Unit::CManager::GetOwnerName(const GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2c15960: push   r14
    0x2c15962: push   rbx
    0x2c15963: push   rax
    0x2c15964: mov    rbx,rdi
    0x2c15967: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2c1596c: mov    r14,rax
    0x2c1596f: mov    rdi,rbx
    0x2c15972: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2c15977: mov    rdi,r14
    0x2c1597a: mov    esi,eax
    0x2c1597c: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2c15981: test   rax,rax
    0x2c15984: je     2c15995
    0x2c15986: mov    rdi,rax
    0x2c15989: add    rsp,0x8
    0x2c1598d: pop    rbx
    0x2c1598e: pop    r14
    0x2c15990: jmp    1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x2c15995: lea    rax,[rip+0x30ba27]        # 2f213c3 <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x43>
    0x2c1599c: add    rsp,0x8
    0x2c159a0: pop    rbx
    0x2c159a1: pop    r14
    0x2c159a3: ret
    */
    throw "TODO: reconstruct 0x2c15960";
}
// XP2 pending 0x2c159b0
const char * GameCore::Unit::CManager::GetOwnerName(const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x2c159b0: push   r14
    0x2c159b2: push   rbx
    0x2c159b3: push   rax
    0x2c159b4: mov    rbx,rdi
    0x2c159b7: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2c159bc: test   al,al
    0x2c159be: je     2c159ee
    0x2c159c0: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2c159c5: mov    r14,rax
    0x2c159c8: mov    rdi,rbx
    0x2c159cb: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2c159d0: mov    rdi,r14
    0x2c159d3: mov    esi,eax
    0x2c159d5: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2c159da: test   rax,rax
    0x2c159dd: je     2c159ee
    0x2c159df: mov    rdi,rax
    0x2c159e2: add    rsp,0x8
    0x2c159e6: pop    rbx
    0x2c159e7: pop    r14
    0x2c159e9: jmp    1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x2c159ee: lea    rax,[rip+0x30b9ce]        # 2f213c3 <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x43>
    0x2c159f5: add    rsp,0x8
    0x2c159f9: pop    rbx
    0x2c159fa: pop    r14
    0x2c159fc: ret
    */
    throw "TODO: reconstruct 0x2c159b0";
}
// XP2 pending 0x2c15a00
const char * GameCore::Unit::CManager::GetOwnerCivilizationAdjective(const GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2c15a00: push   r14
    0x2c15a02: push   rbx
    0x2c15a03: push   rax
    0x2c15a04: mov    rbx,rdi
    0x2c15a07: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2c15a0c: mov    r14,rax
    0x2c15a0f: mov    rdi,rbx
    0x2c15a12: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2c15a17: mov    rdi,r14
    0x2c15a1a: mov    esi,eax
    0x2c15a1c: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2c15a21: test   rax,rax
    0x2c15a24: je     2c15a35
    0x2c15a26: mov    rdi,rax
    0x2c15a29: add    rsp,0x8
    0x2c15a2d: pop    rbx
    0x2c15a2e: pop    r14
    0x2c15a30: jmp    1e83640 <GameCore::Player::Instance::GetCivilizationAdjective() const@plt>
    0x2c15a35: lea    rax,[rip+0x35b340]        # 2f70d7c <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x4c>
    0x2c15a3c: add    rsp,0x8
    0x2c15a40: pop    rbx
    0x2c15a41: pop    r14
    0x2c15a43: ret
    */
    throw "TODO: reconstruct 0x2c15a00";
}
// XP2 pending 0x2c15a50
const char * GameCore::Unit::CManager::GetOwnerCivilizationAdjective(const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x2c15a50: push   r14
    0x2c15a52: push   rbx
    0x2c15a53: push   rax
    0x2c15a54: mov    rbx,rdi
    0x2c15a57: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2c15a5c: test   al,al
    0x2c15a5e: je     2c15a8e
    0x2c15a60: call   1f6cc40 <GameCore::Player::Manager::Get()@plt>
    0x2c15a65: mov    r14,rax
    0x2c15a68: mov    rdi,rbx
    0x2c15a6b: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2c15a70: mov    rdi,r14
    0x2c15a73: mov    esi,eax
    0x2c15a75: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2c15a7a: test   rax,rax
    0x2c15a7d: je     2c15a8e
    0x2c15a7f: mov    rdi,rax
    0x2c15a82: add    rsp,0x8
    0x2c15a86: pop    rbx
    0x2c15a87: pop    r14
    0x2c15a89: jmp    1e83640 <GameCore::Player::Instance::GetCivilizationAdjective() const@plt>
    0x2c15a8e: lea    rax,[rip+0x35b2e7]        # 2f70d7c <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x4c>
    0x2c15a95: add    rsp,0x8
    0x2c15a99: pop    rbx
    0x2c15a9a: pop    r14
    0x2c15a9c: ret
    */
    throw "TODO: reconstruct 0x2c15a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Manager
// XP2 pending 0x26aee30
c6::unit_lifetime::Manager::~Manager() {
    /* XP2 assembly
    0x26aee30: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x26aee30";
}
// XP2 pending 0x26aee40
c6::unit_lifetime::Manager::~Manager() {
    /* XP2 assembly
    0x26aee40: push   rbx
    0x26aee41: mov    rbx,rdi
    0x26aee44: call   1f4c800 <GameCore::Unit::Manager::~Manager()@plt>
    0x26aee49: mov    rdi,rbx
    0x26aee4c: pop    rbx
    0x26aee4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26aee40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::MovementNode
// XP2 pending 0x26b1700
c6::unit_lifetime::MovementNode::MovementNode(GameCore::Unit::MovementNode &&) {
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
    throw "TODO: reconstruct 0x26b1700";
}
#endif // XP2 scaffold
