#include "c6/formation_commands.hpp"

#include "c6/fortify.hpp"
#include "c6/roster_lifetime.hpp"
#include "c6/harvest.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::formation_commands {

// Linux XP2 RVA 0x2d81b00
Unit0::Unit0() : target(no_unit) {}

// Linux XP2 RVA 0x2d81820
Component Unit0::AsUnitID() const { return target; }

// Linux XP2 RVA 0x2d819a0
void Unit0::SetAsUnitID(Component unit) { target = unit; }

// Linux XP2 RVA 0x2d819b0
void Unit0::SetAsUnitID(Int owner, Hash id) {
    target.owner = static_cast<std::int16_t>(owner);
    target.id = id;
}

// Linux XP2 RVA 0x2d819d0
SingleUnit::SingleUnit() = default;

// Linux XP2 RVA 0x2d51ed0
bool SingleUnit::Read(const Values& input, Hash player_key, Hash id_key, Component& unit) {
    const auto owner = input.scalars.find(player_key);
    const auto id = input.scalars.find(id_key);
    if (owner != input.scalars.end() && id != input.scalars.end()) {
        unit.owner = static_cast<std::int16_t>(owner->second);
        unit.id = static_cast<Hash>(id->second);
    } else {
        unit.owner = -1;
        unit.id = UINT32_MAX;
    }
    return true;
}

// Linux XP2 RVA 0x2d51fb0
bool SingleUnit::Read(const Values& input) {
    return Read(input, 0xd6ee6f87, 0x438a2440, target);
}

namespace {
template<class Handler>
SingleUnit& make_target(const Manager& manager, Int id, Request& request) {
    request.runtime_id = id;
    if (!manager.MakeParameters(request) || !request.parameters)
        throw std::logic_error("missing formation command registration");
    return *Handler::EditParameters(request.parameters);
}

Component target(const Command& cmd) {
    return cmd.parameters ? dynamic_cast<const SingleUnit&>(*cmd.parameters).AsUnitID() : no_unit;
}
}

// Linux XP2 RVA 0x2d828b0
void EnterFormation::Register(Manager& manager, State& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d82930
std::unique_ptr<EnterFormation> EnterFormation::Create(State& state) {
    return std::make_unique<EnterFormation>(state);
}

// Linux XP2 RVA 0x2d83160
void ExitFormation::Register(Manager& manager, State& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d831e0
std::unique_ptr<ExitFormation> ExitFormation::Create(State& state) {
    return std::make_unique<ExitFormation>(state);
}

// Linux XP2 RVA 0x2d81d90
void FormCorps::Register(Manager& manager, State& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d81e10
std::unique_ptr<FormCorps> FormCorps::Create(State& state) {
    return std::make_unique<FormCorps>(state);
}

// Linux XP2 RVA 0x2d80ca0
void FormArmy::Register(Manager& manager, State& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d80d20
std::unique_ptr<FormArmy> FormArmy::Create(State& state) {
    return std::make_unique<FormArmy>(state);
}

void State::Register(Manager& manager) {
    EnterFormation::Register(manager, *this);
    ExitFormation::Register(manager, *this);
    FormCorps::Register(manager, *this);
    FormArmy::Register(manager, *this);
}

// Linux XP2 RVA 0x2d80d60
Int FormArmy::GetCommandType(const Manager& manager) {
    return manager.GetHandlerIDFromHash(form_army);
}

// Linux XP2 RVA 0x2d80d80
FormArmy::FormArmy(State& state) : BaseHandler(form_army), state(state) {}

// Linux XP2 RVA 0x2d81640
bool FormArmy::MakeRequests(const Manager& manager, Component unit, Request& out) {
    make_target<FormArmy>(manager, GetCommandType(manager), out).SetAsUnitID(unit);
    return true;
}

// Linux XP2 RVA 0x2d816e0
bool FormArmy::MakeRequests(const Manager& manager, Int owner, Hash id, Request& out) {
    make_target<FormArmy>(manager, GetCommandType(manager), out).SetAsUnitID(owner, id);
    return true;
}

// Linux XP2 RVA 0x2d81780
std::shared_ptr<Parameters> FormArmy::MakeParameters() const {
    return std::make_shared<SingleUnit>();
}

// Linux XP2 RVA 0x2d81e50
Int FormCorps::GetCommandType(const Manager& manager) {
    return manager.GetHandlerIDFromHash(form_corps);
}

// Linux XP2 RVA 0x2d81e70
FormCorps::FormCorps(State& state) : BaseHandler(form_corps), state(state) {}

// Linux XP2 RVA 0x2d826a0
bool FormCorps::MakeRequests(const Manager& manager, Component unit, Request& out) {
    make_target<FormCorps>(manager, GetCommandType(manager), out).SetAsUnitID(unit);
    return true;
}

// Linux XP2 RVA 0x2d82740
bool FormCorps::MakeRequests(const Manager& manager, Int owner, Hash id, Request& out) {
    make_target<FormCorps>(manager, GetCommandType(manager), out).SetAsUnitID(owner, id);
    return true;
}

// Linux XP2 RVA 0x2d827e0
std::shared_ptr<Parameters> FormCorps::MakeParameters() const {
    return std::make_shared<SingleUnit>();
}

// Linux XP2 RVA 0x2d82970
Int EnterFormation::GetCommandType(const Manager& manager) {
    return manager.GetHandlerIDFromHash(enter);
}

// Linux XP2 RVA 0x2d82990
EnterFormation::EnterFormation(State& state) : BaseHandler(enter), state(state) {}

// Linux XP2 RVA 0x2d82f90
bool EnterFormation::MakeRequests(const Manager& manager, Component unit, Request& out) {
    make_target<EnterFormation>(manager, GetCommandType(manager), out).SetAsUnitID(unit);
    return true;
}

// Linux XP2 RVA 0x2d83030
bool EnterFormation::MakeRequests(const Manager& manager, Int owner, Hash id, Request& out) {
    make_target<EnterFormation>(manager, GetCommandType(manager), out).SetAsUnitID(owner, id);
    return true;
}

// Linux XP2 RVA 0x2d830d0
std::shared_ptr<Parameters> EnterFormation::MakeParameters() const {
    return std::make_shared<SingleUnit>();
}

// Linux XP2 RVA 0x2d83220
Int ExitFormation::GetCommandType(const Manager& manager) {
    return manager.GetHandlerIDFromHash(exit_formation);
}

// Linux XP2 RVA 0x2d83240
ExitFormation::ExitFormation(State& state) : BaseHandler(exit_formation), state(state) {}

// Linux XP2 RVA 0x2d83320
bool ExitFormation::MakeRequests(const Manager& manager, Request& out) {
    out.runtime_id = GetCommandType(manager);
    out.parameters.reset();
    return true;
}

// Linux XP2 RVA 0x1fe4e00
Int GetParkCharges(const Unit& unit) { return unit.park_charges; }

// Linux XP2 RVA 0x2d81940
void SetParkCharges(Unit& unit, Int value) { unit.park_charges = value; }

namespace {
bool military_candidate(const initialization::StartingGrants& grants, const Unit& actor,
                        const Unit& other, Int rank) {
    const auto& moving = grants.players.at(other.owner).movement.units.at(other.id);
    if (!fortify::IsCombat(moving) || actor.owner != other.owner || actor.type != other.type ||
        other.levied) return false;
    if (rank == 1) return other.military_formation == 0;
    return (actor.military_formation == 0 && other.military_formation == 1) ||
           (actor.military_formation == 1 && other.military_formation == 0);
}

bool military_gate(State& state, const Actor& actor, const Command& cmd, Values* out, Int rank) {
    const auto& unit = actor.unit;
    const auto& training = state.military(unit.owner).training;
    if (!(rank == 1 ? training.corps_command : training.army_command)) return false;
    const auto& moving = actor.operations.unit;
    FormationUnit query{unit.type, moving.domain, unit.military_formation, fortify::IsCombat(moving),
                        state.air_slots(unit), moving.CanMove(), unit.levied};
    if (!training.CanFormMilitaryFormation(moving.domain, rank, &query)) return false;

    auto& grants = state.lifetime.world.grants;
    const auto& map = *grants.game.map;
    const auto location = unit.operations.location;
    if (const auto key = target(cmd); key.IsValid()) {
        const auto* other = state.lifetime.EditUnit({key.owner, key.id});
        if (!other) return false;
        const auto* from = map.GetPlot(other->operations.location);
        const auto* to = map.GetPlot(location);
        if (!from || !to) return false;
        for (Int d = 0; d < 6; ++d) {
            if (map.GetAdjacentPlot(from->location, d) == to)
                return military_candidate(grants, unit, *other, rank);
        }
        return false;
    }

    std::vector<Component> choices;
    for (Int d = 0; d < 6; ++d) {
        const auto* plot = map.GetAdjacentPlot(location, d);
        if (!plot) continue;
        for (auto occupant : grants.occupants.GetUnits(plot->location, unit.layer)) {
            const auto* other = state.lifetime.EditUnit(occupant);
            if (other && military_candidate(grants, unit, *other, rank))
                choices.push_back(unit_lifetime::GetComponentID(*other));
        }
    }
    const bool found = !choices.empty();
    if (out) out->components[candidates] = std::move(choices);
    return found;
}

// The Start bodies differ only in the argument to SetMilitaryFormation.
void combine(State& state, Unit& unit, Component key, Int rank) {
    if (!key.IsValid()) return;
    auto* other = state.lifetime.EditUnit({key.owner, key.id});
    if (!other) throw std::invalid_argument("missing military formation target");
    auto& owner = state.military(unit.owner);
    owner.live.SetMilitaryFormation(unit, rank);
    const auto sum = static_cast<Hash>(unit.health.damage) + static_cast<Hash>(other->health.damage);
    unit.health.SetDamage(static_cast<Int>(sum) / 2, owner.health);
    const Int builds = std::max(builder::GetBuildCharges(unit), builder::GetBuildCharges(*other));
    const Int parks = std::max(GetParkCharges(unit), GetParkCharges(*other));
    builder::SetBuildCharges(unit, builds);
    SetParkCharges(unit, parks);

    auto& xp = owner.experience(unit);
    const auto& source = owner.experience(*other);
    const Int points = std::max(xp.GetExperiencePoints(), source.GetExperiencePoints());
    xp.SetLevelAndExperience(std::max(xp.GetLevel(), source.GetLevel()), points);
    for (auto promotion : source.GetPromotions()) {
        if (!xp.HasPromotion(promotion)) xp.GrantPromotion(promotion, true);
    }
    if (unit.citizen_name == -1 && other->citizen_name != -1)
        xp.SetVeteranName(other->citizen_name);
    for (auto ability : other->veteran.GetAbilities()) {
        if (!unit.veteran.HasAbility(ability) && owner.abilities.at(ability).permanent)
            owner.AddAbilityCount(unit, ability);
    }

    state.lifetime.CheckForSiegeNear(other->operations.location, unit.owner);
    auto& world = state.lifetime.world;
    world.DelayedDestroy(other);
    world.grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, world.grants.reports);
}
}

// Linux XP2 RVA 0x2d80da0
bool FormArmy::CanStart(const Actor& actor, const Command& cmd, bool, Values* out) {
    return military_gate(state, actor, cmd, out, 2);
}

// Linux XP2 RVA 0x2d81250
void FormArmy::Start(Actor& actor, const Command& cmd) {
    combine(state, actor.unit, target(cmd), 2);
    BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x2d81e90
bool FormCorps::CanStart(const Actor& actor, const Command& cmd, bool, Values* out) {
    return military_gate(state, actor, cmd, out, 1);
}

// Linux XP2 RVA 0x2d822b0
void FormCorps::Start(Actor& actor, const Command& cmd) {
    combine(state, actor.unit, target(cmd), 1);
    BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x20214f0
Hash GetUnitCount(const movement::Formation& group) {
    return static_cast<Hash>(group.GetUnits().size());
}

// Linux XP2 RVA 0x2424880
Hash GetUnitID(const movement::Formation& group, Hash index) {
    return index < GetUnitCount(group) ? group.GetUnits()[index] : UINT32_MAX;
}

// Linux XP2 RVA 0x2c28340
void SetFormation(movement::Unit& unit, std::optional<Hash> group) {
    unit.formation = group;
}

namespace {
std::optional<Hash> group_of(const State& state, const Unit& unit) {
    const auto& roster = state.lifetime.world.grants.players.at(unit.owner).movement;
    const auto id = roster.units.at(unit.id).formation;
    return id && roster.formations.contains(*id) ? id : std::nullopt;
}

void refresh_view(State& state, Unit& unit, skip_turn::Manager& ops) {
    // A cached view refers to the old formation, which can have been released.
    ops.formation = state.formation_view ? state.formation_view(unit) : nullptr;
}
}

// Linux XP2 RVA 0x293c150
bool State::CanAddUnit(Int owner, Hash group, Hash candidate) const {
    return CanAddUnit(owner, group, lifetime.world.grants.players.at(owner).FindByID(candidate));
}

// Linux XP2 RVA 0x293c180
bool State::CanAddUnit(Int owner, Hash group, const Unit* candidate) const {
    if (!candidate) return false;
    const auto& grants = lifetime.world.grants;
    const auto& player = grants.players.at(owner);
    const auto& members = player.movement.formations.at(group).GetUnits();
    if (members.empty()) return true;
    const auto& first = player.units.at(members.front());
    const auto& source = grants.players.at(candidate->owner);
    const auto& moving = source.movement.units.at(candidate->id);
    if (moving.domain == 1 || candidate->operations.IsDelayedDeath() || candidate->health.IsDead() ||
        candidate->operations.location != first.operations.location) return false;
    const auto& type = grants.types.at(candidate->type);
    if (type.IsMakeTradeRoute() || type.spy) return false;
    const Int a = harvest::GetFormationClass(grants, first);
    const Int b = harvest::GetFormationClass(grants, *candidate);
    if (members.size() == 1 && ((a == 1 && b == 2) || (a == 2 && b == 1))) return false;
    const auto old = group_of(*this, *candidate);
    if (!old) return true;

    std::vector<const movement::Unit*> others;
    (void)source.movement.formations.at(*old).GetUnits(source.movement.units, others);
    for (const auto member : members) {
        if (member == candidate->id) return false;
        const Int current = harvest::GetFormationClass(grants, player.units.at(member));
        for (const auto* other : others) {
            const Int incoming = harvest::NameToFormationClassType(grants.types.at(other->type).formation_class);
            if (current == incoming || current == 4 || incoming == 4) return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x293c450
void State::AddUnit(Int owner, Hash group, Hash candidate) {
    if (!CanAddUnit(owner, group, candidate)) return;
    auto& world = lifetime.world;
    auto& player = world.grants.players.at(owner);
    auto& roster = player.movement;
    auto& destination = roster.formations.at(group);
    destination.members.push_back(candidate);
    auto* unit = player.FindByID(candidate);
    if (!unit) return;
    if (const auto old = group_of(*this, *unit)) {
        world.RemoveUnit(owner, *old, candidate);
        if (!GetUnitCount(roster.formations.at(*old))) world.DestroyFormation(owner, old);
    }
    initialization::AssignFormation(*unit, roster.units.at(candidate), group);
    if (operations) refresh_view(*this, *unit, operations(*unit));
    roster.UpdateAttributes(group, world.grants.reports);
    const auto count = GetUnitCount(destination);
    if (count < 2) return;
    if (world.dispatch) world.dispatch(found_city::Step::formation_changed, nullptr, unit, -1);
    const auto* first = count == 2 ? player.FindByID(GetUnitID(destination, 0)) : nullptr;
    if (report) report(0x7222312b, unit_lifetime::GetComponentID(*unit),
                       first ? unit_lifetime::GetComponentID(*first) : no_unit);
}

// Linux XP2 RVA 0x2d829b0
bool EnterFormation::CanStart(const Actor& actor, const Command& cmd, bool, Values* out) {
    const auto& unit = actor.unit;
    auto& grants = state.lifetime.world.grants;
    if (actor.operations.unit.domain == 1) return false;
    const auto& type = grants.types.at(unit.type);
    if (type.IsMakeTradeRoute() || type.spy || type.religious_all) return false;
    if (out) {
        const auto occupants = grants.occupants.GetUnits(unit.operations.location, unit.layer);
        const auto group = group_of(state, unit);
        if (!group) return false;
        std::vector<Component> choices;
        for (auto key : occupants) {
            if (key.owner != unit.owner || key.id == unit.id) continue;
            if (state.CanAddUnit(unit.owner, *group, key.id))
                choices.push_back({static_cast<std::int16_t>(key.owner), 1, key.id});
        }
        const bool found = !choices.empty();
        out->components[candidates] = std::move(choices);
        return found;
    }
    if (const auto key = target(cmd); key.IsValid()) {
        const auto* other = state.lifetime.EditUnit({key.owner, key.id});
        if (!other) return false;
        const auto group = group_of(state, *other);
        return group && state.CanAddUnit(other->owner, *group, unit.id);
    }

    // With no specified target all friendly peers must belong to one group.
    Hash chosen = UINT32_MAX;
    for (auto key : grants.occupants.GetUnits(unit.operations.location, unit.layer)) {
        if (key.owner != unit.owner || key.id == unit.id) continue;
        const auto* other = state.lifetime.EditUnit(key);
        if (!other) return false;
        const auto group = group_of(state, *other);
        if (!group || (chosen != UINT32_MAX && *group != chosen) ||
            !state.CanAddUnit(unit.owner, *group, unit.id)) return false;
        chosen = *group;
    }
    return chosen != UINT32_MAX;
}

// Linux XP2 RVA 0x2d82d90
void EnterFormation::Start(Actor& actor, const Command& cmd) {
    auto& unit = actor.unit;
    auto& grants = state.lifetime.world.grants;
    const auto key = target(cmd);
    Unit* other = nullptr;
    if (key.IsValid()) {
        other = state.lifetime.EditUnit({key.owner, key.id});
        if (!other) throw std::invalid_argument("missing escort formation target");
    } else {
        for (auto peer : grants.occupants.GetUnits(unit.operations.location, unit.layer)) {
            if (peer.owner != unit.owner || peer.id == unit.id) continue;
            other = state.lifetime.EditUnit(peer);
            break;
        }
    }
    if (other) {
        const auto group = group_of(state, *other).value();
        const auto& roster = grants.players.at(other->owner).movement;
        const bool take_peer = key.IsValid() && GetUnitCount(roster.formations.at(group)) < 2;
        if (take_peer) state.AddUnit(unit.owner, group_of(state, unit).value(), other->id);
        else state.AddUnit(other->owner, group, unit.id);
        actor.operations.Clear();
        actor.operations.SetActivityType(skip_turn::awake);
        auto& peer_ops = state.operations(*other);
        peer_ops.Clear();
        peer_ops.SetActivityType(skip_turn::awake);
    }
    BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x2d83260
bool ExitFormation::CanStart(const Actor& actor, const Command&, bool, Values*) {
    const auto group = group_of(state, actor.unit);
    const auto& roster = state.lifetime.world.grants.players.at(actor.unit.owner).movement;
    return group && GetUnitCount(roster.formations.at(*group)) > 1;
}

// Linux XP2 RVA 0x2d83290
void ExitFormation::Start(Actor& actor, const Command& cmd) {
    auto& unit = actor.unit;
    auto& world = state.lifetime.world;
    world.RemoveUnit(unit.owner, group_of(state, unit).value(), unit.id);
    world.grants.CreateFormation(unit);
    world.grants.Set(unit, unit.operations.location, true);
    refresh_view(state, unit, actor.operations);
    BaseHandler::Start(actor, cmd);
}

} // namespace c6::formation_commands

namespace c6::movement {

// Linux XP2 RVA 0x293b6f0
Formation::Formation() = default;

// Linux XP2 RVA 0x293c040
void Formation::Initialize(std::int32_t player) {
    location.SetInvalid();
    members.clear();
    embarked = false;
    can_embark = false;
    can_attack = false;
    has_moved = false;
    moved_into_zoc = false;
    evaluating = false;
    owner = player;
    remaining_q8 = 0;
}

// Linux XP2 RVA 0x2a54680
Id Formation::GetID() const { return id; }

// Linux XP2 RVA 0x26b0cb0
std::int32_t Formation::GetOwner() const { return owner; }

// Linux XP2 RVA 0x293de70
NotificationTarget Formation::GetComponentID() const {
    return {static_cast<std::int16_t>(owner), 44, id};
}

// Only the logical component identity is retained.
// Linux XP2 RVA 0x26b0d30
std::optional<std::uint64_t>& Formation::GetAutoArchive() { return archive_id; }

// Linux XP2 RVA 0x293da40
void Formation::PostAutoArchiveCreate(initialization::StartingGrants& grants) {
    archive_id = GetComponentID().GetBits();
    auto& player = grants.players.at(GetOwner());
    for (const auto member : members) {
        if (auto* unit = player.FindByID(member))
            initialization::AssignFormation(*unit, player.movement.units.at(unit->id), id);
    }
}

// Linux XP2 RVA 0x28e1300
const PlotCoord& Formation::GetLocation() const { return location; }

// Linux XP2 RVA 0x2021500
const std::vector<Id>& Formation::GetUnits() const { return members; }

// Linux XP2 RVA 0x293d650
std::int32_t Formation::GetBarbarianTribeIndex(initialization::StartingGrants& grants) const {
    for (const auto member : members) {
        const auto* unit = grants.players.at(owner).FindByID(member);
        if (!unit) throw std::logic_error("missing formation member");
        if (unit->IsBarbarian(grants.game)) return unit->GetBarbarianTribeIndex();
    }
    return -1;
}

// Linux XP2 RVA 0x2beefa0
bool Formation::CanEmbark() const { return can_embark; }

// Linux XP2 RVA 0x293ce00
bool Formation::IncludesUnitOfClass(initialization::StartingGrants& grants, std::int32_t type) const {
    for (const auto member : members) {
        const auto* unit = grants.players.at(owner).FindByID(member);
        if (!unit) throw std::logic_error("missing formation member");
        if (harvest::GetFormationClass(grants, *unit) == type) return true;
    }
    return false;
}

// Linux XP2 RVA 0x293ce70
bool Formation::IncludesRangedCombatUnits() const { return includes_ranged; }

// Linux XP2 RVA 0x293ce80
bool Formation::IncludesReligiousCombatUnits(initialization::StartingGrants& grants) const {
    auto& player = grants.players.at(owner);
    for (const auto member : members) {
        auto* unit = player.FindByID(member);
        if (unit && unit->GetReligion().GetReligiousStrength(player.movement.units.at(unit->id)) > 0)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b04dd0
Formations::Formations(std::int32_t player) : owner(player) {}

// Linux XP2 RVA 0x2b04e00
void Formations::Initialize(std::int32_t player) { owner = player; }

// Linux XP2 RVA 0x2b04df0
void Formations::Reset() { Clear(); }

// Linux XP2 RVA 0x2b05890
Id Formations::Capacity() const {
    const auto extent = size() + slots.released.size();
    if (extent > 0x10000) throw std::length_error("too many formation slots");
    return (Id(extent) + 7u) & ~7u;
}

// Linux XP2 RVA 0x2b05290
void Formations::Clear() {
    const auto capacity = Capacity();
    while (!empty()) erase(begin());
    slots = {};
    slots.Extend(0, capacity);
}

// Linux XP2 RVA 0x2b059f0
void Formations::Destroy() {
    Clear();
    slots.released.clear();
}

// Linux XP2 RVA 0x2b05a50
void Formations::Reserve(Id count) {
    if (count > 0x10000) throw std::length_error("formation capacity exceeds 16 bits");
    if (count > Capacity()) slots.Extend(size(), (count + 7u) & ~7u);
}

// Linux XP2 RVA 0x2b04e10
void Formations::Uninitialize() { Reset(); }

// Linux XP2 RVA 0x2b04ed0
Formation* Formations::CreateAt(Id key) { return AddAt(key); }

// Linux XP2 RVA 0x2b05500
Formation* Formations::AddAt(Id key) {
    // AddAt returns the occupied slot unchanged. A new instance receives its
    // identity from the subsequent archive load, not from the slot selector.
    const auto slot = key & 0xffff;
    Reserve(slot + 1);
    auto existing = lower_bound(slot);
    if (existing != end() && (existing->first & 0xffff) == slot) return &existing->second;
    slots.ReserveSlot(size(), key);
    return &try_emplace(key).first->second;
}

// Local map keys carry the generation as well as the native slot number.
void Formations::SetSlotID(Id slot, Id id) {
    auto it = lower_bound(slot);
    if (it == end() || (it->first & 0xffff) != slot || (id & 0xffff) != slot)
        throw std::invalid_argument("formation ID differs from slot");
    if (it->first == id) return;
    auto node = extract(it);
    node.key() = id;
    insert(std::move(node));
}

// Linux XP2 RVA 0x2b04f10
const Formation* Formations::Find(Id key) const {
    if (key == UINT32_MAX) return nullptr;
    const auto slot = key & 0xffff;
    const auto it = lower_bound(slot);
    return it != end() && (it->first & 0xffff) == slot ? &it->second : nullptr;
}

// Linux XP2 RVA 0x2ba1850
Formations::List::iterator Formations::Begin() { return begin(); }

// Linux XP2 RVA 0x2ba1840
Formations::List::iterator Formations::End() { return end(); }

} // namespace c6::movement

namespace c6 {

// Linux XP2 RVA 0x2d81810
const formation_commands::SingleUnit* formation_commands::FormArmy::GetParameters(const std::shared_ptr<unit_commands::Parameters>& parameters) {
    return static_cast<const formation_commands::SingleUnit*>(parameters.get());
}

// Linux XP2 RVA 0x2d81990
formation_commands::SingleUnit* formation_commands::FormArmy::EditParameters(const std::shared_ptr<unit_commands::Parameters>& parameters) {
    return static_cast<formation_commands::SingleUnit*>(parameters.get());
}

// Linux XP2 RVA 0x2d82870
const formation_commands::SingleUnit* formation_commands::FormCorps::GetParameters(const std::shared_ptr<unit_commands::Parameters>& parameters) {
    return static_cast<const formation_commands::SingleUnit*>(parameters.get());
}

// Linux XP2 RVA 0x2d82880
formation_commands::SingleUnit* formation_commands::FormCorps::EditParameters(const std::shared_ptr<unit_commands::Parameters>& parameters) {
    return static_cast<formation_commands::SingleUnit*>(parameters.get());
}

// Linux XP2 RVA 0x2d833c0
const formation_commands::SingleUnit* formation_commands::EnterFormation::GetParameters(const std::shared_ptr<unit_commands::Parameters>& parameters) {
    return static_cast<const formation_commands::SingleUnit*>(parameters.get());
}

// Linux XP2 RVA 0x2d833d0
formation_commands::SingleUnit* formation_commands::EnterFormation::EditParameters(const std::shared_ptr<unit_commands::Parameters>& parameters) {
    return static_cast<formation_commands::SingleUnit*>(parameters.get());
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::SharedParameters::SingleUnit
// XP2 pending 0x2d52040
c6::formation_commands::SingleUnit::~SingleUnit() {
    /* XP2 assembly
    0x2d52040: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d52040";
}
// XP2 pending 0x2d51f40
AutoVariableString c6::formation_commands::SingleUnit::toString() const {
    /* XP2 assembly
    0x2d51f40: push   rbp
    0x2d51f41: push   r15
    0x2d51f43: push   r14
    0x2d51f45: push   rbx
    0x2d51f46: push   rax
    0x2d51f47: mov    r14,rsi
    0x2d51f4a: mov    r15,rdi
    0x2d51f4d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2d51f52: mov    esi,0x80
    0x2d51f57: mov    rdi,r15
    0x2d51f5a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d51f5f: lea    rbx,[r14+0x10]
    0x2d51f63: mov    rdi,rbx
    0x2d51f66: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d51f6b: mov    ebp,eax
    0x2d51f6d: mov    rdi,rbx
    0x2d51f70: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d51f75: mov    ecx,eax
    0x2d51f77: mov    r8d,DWORD PTR [r14+0x8]
    0x2d51f7b: lea    rsi,[rip+0x236fd6]        # 2f88f58 <typeinfo name for GameCore::SharedParameters::SingleUnit+0x48>
    0x2d51f82: xor    eax,eax
    0x2d51f84: mov    rdi,r15
    0x2d51f87: mov    edx,ebp
    0x2d51f89: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2d51f8e: mov    rax,r15
    0x2d51f91: add    rsp,0x8
    0x2d51f95: pop    rbx
    0x2d51f96: pop    r14
    0x2d51f98: pop    r15
    0x2d51f9a: pop    rbp
    0x2d51f9b: ret
    0x2d51f9c: mov    rbx,rax
    0x2d51f9f: mov    rdi,r15
    0x2d51fa2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d51fa7: mov    rdi,rbx
    0x2d51faa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d51f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::EnterFormation
// XP2 pending 0x2d833e0
c6::formation_commands::EnterFormation::~EnterFormation() {
    /* XP2 assembly
    0x2d833e0: push   rbx
    0x2d833e1: mov    rbx,rdi
    0x2d833e4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d833e9: mov    rdi,rbx
    0x2d833ec: pop    rbx
    0x2d833ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d833e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::ExitFormation
// XP2 pending 0x2d83400
c6::formation_commands::ExitFormation::~ExitFormation() {
    /* XP2 assembly
    0x2d83400: push   rbx
    0x2d83401: mov    rbx,rdi
    0x2d83404: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d83409: mov    rdi,rbx
    0x2d8340c: pop    rbx
    0x2d8340d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d83400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::FormArmy
// XP2 pending 0x2d81a70
c6::formation_commands::FormArmy::~FormArmy() {
    /* XP2 assembly
    0x2d81a70: push   rbx
    0x2d81a71: mov    rbx,rdi
    0x2d81a74: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d81a79: mov    rdi,rbx
    0x2d81a7c: pop    rbx
    0x2d81a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d81a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::FormCorps
// XP2 pending 0x2d82890
c6::formation_commands::FormCorps::~FormCorps() {
    /* XP2 assembly
    0x2d82890: push   rbx
    0x2d82891: mov    rbx,rdi
    0x2d82894: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d82899: mov    rdi,rbx
    0x2d8289c: pop    rbx
    0x2d8289d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d82890";
}
#endif // XP2 scaffold
