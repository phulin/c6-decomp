#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Founding.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/Formation/Instance.hpp"

#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameEffects/Validation.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::FormationCommands {

// Linux XP2 RVA 0x2d81b00
Unit0::Unit0() : target(no_unit) {}

// Linux XP2 RVA 0x2d81820
Component Unit0::AsUnitID() const { return target; }

// Linux XP2 RVA 0x2d819a0
void Unit0::SetAsUnitID(Component unit) { target = unit; }

// Linux XP2 RVA 0x2d819b0
void Unit0::SetAsUnitID(Int owner, Hash id) {
    target.Set(GameCore::PlayerTypes(owner), id);
}

}

namespace GameCore::SharedParameters {

// Linux XP2 RVA 0x2d819d0
SingleUnit::SingleUnit() = default;

// Linux XP2 RVA 0x2d51ed0
bool SingleUnit::Read(const Simulation::UnitCommands::Values& input, Simulation::FormationCommands::Hash player_key, Simulation::FormationCommands::Hash id_key, Simulation::FormationCommands::Component& unit) {
    const auto owner = input.scalars.find(player_key);
    const auto id = input.scalars.find(id_key);
    if (owner != input.scalars.end() && id != input.scalars.end()) {
        unit.Set(GameCore::PlayerTypes(owner->second), static_cast<Simulation::FormationCommands::Hash>(id->second));
    } else {
        unit.Reset();
    }
    return true;
}

// Linux XP2 RVA 0x2d51fb0
bool SingleUnit::Read(const Simulation::UnitCommands::Values& input) {
    return Read(input, 0xd6ee6f87, 0x438a2440, target);
}

} // namespace GameCore::SharedParameters

namespace Simulation::FormationCommands {

namespace {
template<class Handler>
GameCore::SharedParameters::SingleUnit& make_target(const GameCore::XP2::Unit::Commands::Manager& manager, Int id, GameCore::Unit::Commands::Request& request) {
    request.runtime_id = id;
    if (!manager.MakeParameters(request) || !request.parameters)
        throw std::logic_error("missing formation command registration");
    return *Handler::EditParameters(request.parameters);
}

Component target(const GameCore::Unit::Commands::Command& cmd) {
    return cmd.parameters ? dynamic_cast<const GameCore::SharedParameters::SingleUnit&>(*cmd.parameters).AsUnitID() : no_unit;
}
}

}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d828b0
void EnterFormation::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::FormationCommands::State& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d82930
std::unique_ptr<EnterFormation> EnterFormation::Create(Simulation::FormationCommands::State& state) {
    return std::make_unique<EnterFormation>(state);
}

// Linux XP2 RVA 0x2d83160
void ExitFormation::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::FormationCommands::State& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d831e0
std::unique_ptr<ExitFormation> ExitFormation::Create(Simulation::FormationCommands::State& state) {
    return std::make_unique<ExitFormation>(state);
}

// Linux XP2 RVA 0x2d81d90
void FormCorps::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::FormationCommands::State& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d81e10
std::unique_ptr<FormCorps> FormCorps::Create(Simulation::FormationCommands::State& state) {
    return std::make_unique<FormCorps>(state);
}

// Linux XP2 RVA 0x2d80ca0
void FormArmy::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::FormationCommands::State& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d80d20
std::unique_ptr<FormArmy> FormArmy::Create(Simulation::FormationCommands::State& state) {
    return std::make_unique<FormArmy>(state);
}

} // namespace GameCore::Unit::Commands

namespace Simulation::FormationCommands {

void State::Register(GameCore::XP2::Unit::Commands::Manager& manager) {
    GameCore::Unit::Commands::EnterFormation::Register(manager, *this);
    GameCore::Unit::Commands::ExitFormation::Register(manager, *this);
    GameCore::Unit::Commands::FormCorps::Register(manager, *this);
    GameCore::Unit::Commands::FormArmy::Register(manager, *this);
}

}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d80d60
Simulation::FormationCommands::Int FormArmy::GetCommandType(const GameCore::XP2::Unit::Commands::Manager& manager) {
    return manager.GetHandlerIDFromHash(Simulation::FormationCommands::form_army);
}

// Linux XP2 RVA 0x2d80d80
FormArmy::FormArmy(Simulation::FormationCommands::State& state) : BaseHandler(Simulation::FormationCommands::form_army), state(state) {}

// Linux XP2 RVA 0x2d81640
bool FormArmy::MakeRequests(const GameCore::XP2::Unit::Commands::Manager& manager, Simulation::FormationCommands::Component unit, Request& out) {
    Simulation::FormationCommands::make_target<FormArmy>(manager, GetCommandType(manager), out).SetAsUnitID(unit);
    return true;
}

// Linux XP2 RVA 0x2d816e0
bool FormArmy::MakeRequests(const GameCore::XP2::Unit::Commands::Manager& manager, Simulation::FormationCommands::Int owner, Simulation::FormationCommands::Hash id, Request& out) {
    Simulation::FormationCommands::make_target<FormArmy>(manager, GetCommandType(manager), out).SetAsUnitID(owner, id);
    return true;
}

// Linux XP2 RVA 0x2d81780
std::shared_ptr<Simulation::UnitCommands::Parameters> FormArmy::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleUnit>();
}

// Linux XP2 RVA 0x2d81e50
Simulation::FormationCommands::Int FormCorps::GetCommandType(const GameCore::XP2::Unit::Commands::Manager& manager) {
    return manager.GetHandlerIDFromHash(Simulation::FormationCommands::form_corps);
}

// Linux XP2 RVA 0x2d81e70
FormCorps::FormCorps(Simulation::FormationCommands::State& state) : BaseHandler(Simulation::FormationCommands::form_corps), state(state) {}

// Linux XP2 RVA 0x2d826a0
bool FormCorps::MakeRequests(const GameCore::XP2::Unit::Commands::Manager& manager, Simulation::FormationCommands::Component unit, Request& out) {
    Simulation::FormationCommands::make_target<FormCorps>(manager, GetCommandType(manager), out).SetAsUnitID(unit);
    return true;
}

// Linux XP2 RVA 0x2d82740
bool FormCorps::MakeRequests(const GameCore::XP2::Unit::Commands::Manager& manager, Simulation::FormationCommands::Int owner, Simulation::FormationCommands::Hash id, Request& out) {
    Simulation::FormationCommands::make_target<FormCorps>(manager, GetCommandType(manager), out).SetAsUnitID(owner, id);
    return true;
}

// Linux XP2 RVA 0x2d827e0
std::shared_ptr<Simulation::UnitCommands::Parameters> FormCorps::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleUnit>();
}

// Linux XP2 RVA 0x2d82970
Simulation::FormationCommands::Int EnterFormation::GetCommandType(const GameCore::XP2::Unit::Commands::Manager& manager) {
    return manager.GetHandlerIDFromHash(Simulation::FormationCommands::enter);
}

// Linux XP2 RVA 0x2d82990
EnterFormation::EnterFormation(Simulation::FormationCommands::State& state) : BaseHandler(Simulation::FormationCommands::enter), state(state) {}

// Linux XP2 RVA 0x2d82f90
bool EnterFormation::MakeRequests(const GameCore::XP2::Unit::Commands::Manager& manager, Simulation::FormationCommands::Component unit, Request& out) {
    Simulation::FormationCommands::make_target<EnterFormation>(manager, GetCommandType(manager), out).SetAsUnitID(unit);
    return true;
}

// Linux XP2 RVA 0x2d83030
bool EnterFormation::MakeRequests(const GameCore::XP2::Unit::Commands::Manager& manager, Simulation::FormationCommands::Int owner, Simulation::FormationCommands::Hash id, Request& out) {
    Simulation::FormationCommands::make_target<EnterFormation>(manager, GetCommandType(manager), out).SetAsUnitID(owner, id);
    return true;
}

// Linux XP2 RVA 0x2d830d0
std::shared_ptr<Simulation::UnitCommands::Parameters> EnterFormation::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleUnit>();
}

// Linux XP2 RVA 0x2d83220
Simulation::FormationCommands::Int ExitFormation::GetCommandType(const GameCore::XP2::Unit::Commands::Manager& manager) {
    return manager.GetHandlerIDFromHash(Simulation::FormationCommands::exit_formation);
}

// Linux XP2 RVA 0x2d83240
ExitFormation::ExitFormation(Simulation::FormationCommands::State& state) : BaseHandler(Simulation::FormationCommands::exit_formation), state(state) {}

// Linux XP2 RVA 0x2d83320
bool ExitFormation::MakeRequests(const GameCore::XP2::Unit::Commands::Manager& manager, Request& out) {
    out.runtime_id = GetCommandType(manager);
    out.parameters.reset();
    return true;
}

} // namespace GameCore::Unit::Commands

namespace Simulation::FormationCommands {

// Linux XP2 RVA 0x1fe4e00
Int GetParkCharges(const Unit& unit) { return unit.park_charges; }

// Linux XP2 RVA 0x2d81940
void SetParkCharges(Unit& unit, Int value) { unit.park_charges = value; }

namespace {
bool military_candidate(const Initialization::StartingGrants& grants, const Unit& actor,
                        const Unit& other, Int rank) {
    const auto& moving = grants.players.at(other.owner).movement.units.at(other.id);
    if (!Fortify::IsCombat(moving) || actor.owner != other.owner || actor.type != other.type ||
        other.levied) return false;
    if (rank == 1) return other.military_formation == 0;
    return (actor.military_formation == 0 && other.military_formation == 1) ||
           (actor.military_formation == 1 && other.military_formation == 0);
}

bool military_gate(State& state, const Actor& actor, const GameCore::Unit::Commands::Command& cmd, Values* out, Int rank) {
    const auto& unit = actor.unit;
    const auto& training = state.military(unit.owner).training;
    if (!(rank == 1 ? training.corps_command : training.army_command)) return false;
    const auto& moving = actor.operations.unit;
    FormationUnit query{unit.type, moving.domain, unit.military_formation, Fortify::IsCombat(moving),
                        state.air_slots(unit), moving.CanMove(), unit.levied};
    if (!training.CanFormMilitaryFormation(moving.domain, rank, &query)) return false;

    auto& grants = state.lifetime.world.grants;
    const auto& map = *grants.game.map;
    const auto location = unit.operations.location;
    if (const auto key = target(cmd); key.IsValid()) {
        const auto* other = state.lifetime.EditUnit(key);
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
                choices.push_back(UnitLifetime::GetComponentID(*other));
        }
    }
    const bool found = !choices.empty();
    if (out) out->components[candidates] = std::move(choices);
    return found;
}

// The Start bodies differ only in the argument to SetMilitaryFormation.
void combine(State& state, Unit& unit, Component key, Int rank) {
    if (!key.IsValid()) return;
    auto* other = state.lifetime.EditUnit(key);
    if (!other) throw std::invalid_argument("missing military formation target");
    auto& owner = state.military(unit.owner);
    owner.live.SetMilitaryFormation(unit, rank);
    const auto sum = static_cast<Hash>(unit.health.damage) + static_cast<Hash>(other->health.damage);
    unit.health.SetDamage(static_cast<Int>(sum) / 2, owner.health);
    const Int builds = std::max(Builder::GetBuildCharges(unit), Builder::GetBuildCharges(*other));
    const Int parks = std::max(GetParkCharges(unit), GetParkCharges(*other));
    Builder::SetBuildCharges(unit, builds);
    SetParkCharges(unit, parks);

    auto& xp = owner.experience(unit);
    const auto& source = owner.experience(*other);
    const Int points = std::max(xp.GetExperiencePoints(), source.GetExperiencePoints());
    xp.SetLevelAndExperience(std::max(xp.GetLevel(), source.GetLevel()), points);
    for (auto promotion : source.GetPromotions()) {
        if (!xp.HasPromotion(int(promotion))) xp.GrantPromotion(int(promotion), true);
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

}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d80da0
bool FormArmy::CanStart(const Simulation::UnitCommands::Actor& actor, const Command& cmd, bool, Simulation::UnitCommands::Values* out) {
    return Simulation::FormationCommands::military_gate(state, actor, cmd, out, 2);
}

// Linux XP2 RVA 0x2d81250
void FormArmy::Start(Simulation::UnitCommands::Actor& actor, const Command& cmd) {
    Simulation::FormationCommands::combine(state, actor.unit, Simulation::FormationCommands::target(cmd), 2);
    BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x2d81e90
bool FormCorps::CanStart(const Simulation::UnitCommands::Actor& actor, const Command& cmd, bool, Simulation::UnitCommands::Values* out) {
    return Simulation::FormationCommands::military_gate(state, actor, cmd, out, 1);
}

// Linux XP2 RVA 0x2d822b0
void FormCorps::Start(Simulation::UnitCommands::Actor& actor, const Command& cmd) {
    Simulation::FormationCommands::combine(state, actor.unit, Simulation::FormationCommands::target(cmd), 1);
    BaseHandler::Start(actor, cmd);
}

} // namespace GameCore::Unit::Commands

namespace Simulation::FormationCommands {

// Linux XP2 RVA 0x20214f0
Hash GetUnitCount(const GameCore::Formation::Instance& group) {
    return static_cast<Hash>(group.GetUnits().size());
}

// Linux XP2 RVA 0x2424880
Hash GetUnitID(const GameCore::Formation::Instance& group, Hash index) {
    return index < GetUnitCount(group) ? group.GetUnits()[index] : UINT32_MAX;
}

// Linux XP2 RVA 0x2c28340
void SetFormation(Simulation::Movement::Unit& unit, std::optional<Hash> group) {
    unit.formation = group;
}

namespace {
std::optional<Hash> group_of(const State& state, const Unit& unit) {
    const auto& roster = state.lifetime.world.grants.players.at(unit.owner).movement;
    const auto id = roster.units.at(unit.id).formation;
    return id && roster.formations.contains(*id) ? id : std::nullopt;
}

void refresh_view(State& state, Unit& unit, GameCore::Unit::Operations::Manager& ops) {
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
    const Int a = Harvest::GetFormationClass(grants, first);
    const Int b = Harvest::GetFormationClass(grants, *candidate);
    if (members.size() == 1 && ((a == 1 && b == 2) || (a == 2 && b == 1))) return false;
    const auto old = group_of(*this, *candidate);
    if (!old) return true;

    std::vector<const Simulation::Movement::Unit*> others;
    (void)source.movement.formations.at(*old).GetUnits(source.movement.units, others);
    for (const auto member : members) {
        if (member == candidate->id) return false;
        const Int current = Harvest::GetFormationClass(grants, player.units.at(member));
        for (const auto* other : others) {
            const Int incoming = Harvest::NameToFormationClassType(grants.types.at(other->type).formation_class);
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
    Initialization::AssignFormation(*unit, roster.units.at(candidate), group);
    if (operations) refresh_view(*this, *unit, operations(*unit));
    roster.UpdateAttributes(group, world.grants.reports);
    const auto count = GetUnitCount(destination);
    if (count < 2) return;
    if (world.dispatch) world.dispatch(FoundCity::Step::formation_changed, nullptr, unit, -1);
    const auto* first = count == 2 ? player.FindByID(GetUnitID(destination, 0)) : nullptr;
    if (report) report(0x7222312b, UnitLifetime::GetComponentID(*unit),
                       first ? UnitLifetime::GetComponentID(*first) : no_unit);
}

}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d829b0
bool EnterFormation::CanStart(const Simulation::UnitCommands::Actor& actor, const Command& cmd, bool, Simulation::UnitCommands::Values* out) {
    const auto& unit = actor.unit;
    auto& grants = state.lifetime.world.grants;
    if (actor.operations.unit.domain == 1) return false;
    const auto& type = grants.types.at(unit.type);
    if (type.IsMakeTradeRoute() || type.spy || type.religious_all) return false;
    if (out) {
        const auto& occupants = grants.occupants.GetUnits(unit.operations.location, unit.layer);
        const auto group = Simulation::FormationCommands::group_of(state, unit);
        if (!group) return false;
        std::vector<Simulation::FormationCommands::Component> choices;
        for (auto key : occupants) {
            if (int(key.GetOwner()) != unit.owner || key.GetID() == unit.id) continue;
            if (state.CanAddUnit(unit.owner, *group, key.GetID()))
                choices.push_back({key.GetOwner(), key.GetID(), GameCore::Player::ComponentID::UNIT});
        }
        const bool found = !choices.empty();
        out->components[Simulation::FormationCommands::candidates] = std::move(choices);
        return found;
    }
    if (const auto key = Simulation::FormationCommands::target(cmd); key.IsValid()) {
        const auto* other = state.lifetime.EditUnit(key);
        if (!other) return false;
        const auto group = Simulation::FormationCommands::group_of(state, *other);
        return group && state.CanAddUnit(other->owner, *group, unit.id);
    }

    // With no specified target all friendly peers must belong to one group.
    Simulation::FormationCommands::Hash chosen = UINT32_MAX;
    for (auto key : grants.occupants.GetUnits(unit.operations.location, unit.layer)) {
        if (int(key.GetOwner()) != unit.owner || key.GetID() == unit.id) continue;
        const auto* other = state.lifetime.EditUnit(key);
        if (!other) return false;
        const auto group = Simulation::FormationCommands::group_of(state, *other);
        if (!group || (chosen != UINT32_MAX && *group != chosen) ||
            !state.CanAddUnit(unit.owner, *group, unit.id)) return false;
        chosen = *group;
    }
    return chosen != UINT32_MAX;
}

// Linux XP2 RVA 0x2d82d90
void EnterFormation::Start(Simulation::UnitCommands::Actor& actor, const Command& cmd) {
    auto& unit = actor.unit;
    auto& grants = state.lifetime.world.grants;
    const auto key = Simulation::FormationCommands::target(cmd);
    Simulation::FormationCommands::Unit* other = nullptr;
    if (key.IsValid()) {
        other = state.lifetime.EditUnit(key);
        if (!other) throw std::invalid_argument("missing escort formation target");
    } else {
        for (auto peer : grants.occupants.GetUnits(unit.operations.location, unit.layer)) {
            if (int(peer.GetOwner()) != unit.owner || peer.GetID() == unit.id) continue;
            other = state.lifetime.EditUnit(peer);
            break;
        }
    }
    if (other) {
        const auto group = Simulation::FormationCommands::group_of(state, *other).value();
        const auto& roster = grants.players.at(other->owner).movement;
        const bool take_peer = key.IsValid() && Simulation::FormationCommands::GetUnitCount(roster.formations.at(group)) < 2;
        if (take_peer) state.AddUnit(unit.owner, Simulation::FormationCommands::group_of(state, unit).value(), other->id);
        else state.AddUnit(other->owner, group, unit.id);
        actor.operations.Clear();
        actor.operations.SetActivityType(Simulation::SkipTurn::awake);
        auto& peer_ops = state.operations(*other);
        peer_ops.Clear();
        peer_ops.SetActivityType(Simulation::SkipTurn::awake);
    }
    BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x2d83260
bool ExitFormation::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool, Simulation::UnitCommands::Values*) {
    const auto group = Simulation::FormationCommands::group_of(state, actor.unit);
    const auto& roster = state.lifetime.world.grants.players.at(actor.unit.owner).movement;
    return group && Simulation::FormationCommands::GetUnitCount(roster.formations.at(*group)) > 1;
}

// Linux XP2 RVA 0x2d83290
void ExitFormation::Start(Simulation::UnitCommands::Actor& actor, const Command& cmd) {
    auto& unit = actor.unit;
    auto& world = state.lifetime.world;
    world.RemoveUnit(unit.owner, Simulation::FormationCommands::group_of(state, unit).value(), unit.id);
    world.grants.CreateFormation(unit);
    world.grants.Set(unit, unit.operations.location, true);
    Simulation::FormationCommands::refresh_view(state, unit, actor.operations);
    BaseHandler::Start(actor, cmd);
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Formation {

// Linux XP2 RVA 0x293b6f0
Instance::Instance() = default;

// Linux XP2 RVA 0x293c040
void Instance::Initialize(std::int32_t player) {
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
Simulation::Movement::Id Instance::GetID() const { return id; }

// Linux XP2 RVA 0x26b0cb0
std::int32_t Instance::GetOwner() const { return owner; }

// Linux XP2 RVA 0x293de70
GameCore::Player::ComponentID Instance::GetComponentID() const {
    return {GameCore::PlayerTypes(owner), id, GameCore::Player::ComponentID::FORMATION};
}

// Only the logical component identity is retained.
// Linux XP2 RVA 0x26b0d30
std::optional<std::uint64_t>& Instance::GetAutoArchive() { return archive_id; }

// Linux XP2 RVA 0x293da40
void Instance::PostAutoArchiveCreate(Simulation::Initialization::StartingGrants& grants) {
    archive_id = GetComponentID().GetBits();
    auto& player = grants.players.at(GetOwner());
    for (const auto member : members) {
        if (auto* unit = player.FindByID(member))
            Simulation::Initialization::AssignFormation(*unit, player.movement.units.at(unit->id), id);
    }
}

// Linux XP2 RVA 0x28e1300
const Simulation::PlotCoord& Instance::GetLocation() const { return location; }

// Linux XP2 RVA 0x2021500
const std::vector<Simulation::Movement::Id>& Instance::GetUnits() const { return members; }

// Linux XP2 RVA 0x293d650
std::int32_t Instance::GetBarbarianTribeIndex(Simulation::Initialization::StartingGrants& grants) const {
    for (const auto member : members) {
        const auto* unit = grants.players.at(owner).FindByID(member);
        if (!unit) throw std::logic_error("missing formation member");
        if (unit->IsBarbarian(grants.game)) return unit->GetBarbarianTribeIndex();
    }
    return -1;
}

// Linux XP2 RVA 0x2beefa0
bool Instance::CanEmbark() const { return can_embark; }

// Linux XP2 RVA 0x293ce00
bool Instance::IncludesUnitOfClass(Simulation::Initialization::StartingGrants& grants, std::int32_t type) const {
    for (const auto member : members) {
        const auto* unit = grants.players.at(owner).FindByID(member);
        if (!unit) throw std::logic_error("missing formation member");
        if (Simulation::Harvest::GetFormationClass(grants, *unit) == type) return true;
    }
    return false;
}

// Linux XP2 RVA 0x293ce70
bool Instance::IncludesRangedCombatUnits() const { return includes_ranged; }

// Linux XP2 RVA 0x293ce80
bool Instance::IncludesReligiousCombatUnits(Simulation::Initialization::StartingGrants& grants) const {
    auto& player = grants.players.at(owner);
    for (const auto member : members) {
        auto* unit = player.FindByID(member);
        if (unit && unit->GetReligion().GetReligiousStrength(player.movement.units.at(unit->id)) > 0)
            return true;
    }
    return false;
}

} // namespace GameCore::Formation

namespace GameCore::Player {

// Linux XP2 RVA 0x2b04dd0
Formations::Formations(std::int32_t player) : owner(player) {}

// Linux XP2 RVA 0x2b04e00
void Formations::Initialize(std::int32_t player) { owner = player; }

// Linux XP2 RVA 0x2b04df0
void Formations::Reset() { Clear(); }

// Linux XP2 RVA 0x2b05890
Simulation::Movement::Id Formations::Capacity() const {
    return RecycledIDContainer<GameCore::Formation::Instance>::Capacity(size() + slots.released.size(),
        "too many formation slots");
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
void Formations::Reserve(Simulation::Movement::Id count) {
    if (count > 0x10000) throw std::length_error("formation capacity exceeds 16 bits");
    if (count > Capacity()) slots.Extend(size(), RecycledIDContainer<GameCore::Formation::Instance>::Capacity(count, "slot capacity exceeds 16 bits"));
}

// Linux XP2 RVA 0x2b04e10
void Formations::Uninitialize() { Reset(); }

// Linux XP2 RVA 0x2b04ed0
GameCore::Formation::Instance* Formations::CreateAt(Simulation::Movement::Id key) { return AddAt(key); }

// Linux XP2 RVA 0x2b05500
GameCore::Formation::Instance* Formations::AddAt(Simulation::Movement::Id key) {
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
void Formations::SetSlotID(Simulation::Movement::Id slot, Simulation::Movement::Id id) {
    auto it = lower_bound(slot);
    if (it == end() || (it->first & 0xffff) != slot || (id & 0xffff) != slot)
        throw std::invalid_argument("formation ID differs from slot");
    if (it->first == id) return;
    auto node = extract(it);
    node.key() = id;
    insert(std::move(node));
}

// Linux XP2 RVA 0x2b04f10
const GameCore::Formation::Instance* Formations::Find(Simulation::Movement::Id key) const {
    if (key == UINT32_MAX) return nullptr;
    const auto slot = key & 0xffff;
    const auto it = lower_bound(slot);
    return it != end() && (it->first & 0xffff) == slot ? &it->second : nullptr;
}

// Linux XP2 RVA 0x2ba1850
Formations::List::iterator Formations::Begin() { return begin(); }

// Linux XP2 RVA 0x2ba1840
Formations::List::iterator Formations::End() { return end(); }

} // namespace GameCore::Player

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d81810
const GameCore::SharedParameters::SingleUnit* FormArmy::GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<const GameCore::SharedParameters::SingleUnit*>(parameters.get());
}

// Linux XP2 RVA 0x2d81990
GameCore::SharedParameters::SingleUnit* FormArmy::EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<GameCore::SharedParameters::SingleUnit*>(parameters.get());
}

// Linux XP2 RVA 0x2d82870
const GameCore::SharedParameters::SingleUnit* FormCorps::GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<const GameCore::SharedParameters::SingleUnit*>(parameters.get());
}

// Linux XP2 RVA 0x2d82880
GameCore::SharedParameters::SingleUnit* FormCorps::EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<GameCore::SharedParameters::SingleUnit*>(parameters.get());
}

// Linux XP2 RVA 0x2d833c0
const GameCore::SharedParameters::SingleUnit* EnterFormation::GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<const GameCore::SharedParameters::SingleUnit*>(parameters.get());
}

// Linux XP2 RVA 0x2d833d0
GameCore::SharedParameters::SingleUnit* EnterFormation::EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<GameCore::SharedParameters::SingleUnit*>(parameters.get());
}

} // namespace GameCore::Unit::Commands

namespace GameCore::SharedParameters {

// XP2 pending 0x2d51f40
AutoVariableString SingleUnit::toString() const {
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
    ::xp2::unimplemented(0x2d51f40);
}

// XP2 pending 0x2d52040
void SingleUnit::Destruct() {
    /* XP2 assembly
    0x2d52040: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d52040);
}

} // namespace GameCore::SharedParameters

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d833e0
EnterFormation::~EnterFormation() = default;

// Linux XP2 RVA 0x2d83400
ExitFormation::~ExitFormation() = default;

// Linux XP2 RVA 0x2d81a70
FormArmy::~FormArmy() = default;

// Linux XP2 RVA 0x2d82890
FormCorps::~FormCorps() = default;

} // namespace GameCore::Unit::Commands

namespace GameCore::SharedParameters {

void SingleUnit::WritePayload(std::ostream& out, const Simulation::UnitCommands::Codec& codec) const {
    codec.WriteUnit(out, target, modifiers);
}

void SingleUnit::ReadPayload(std::istream& in, const Simulation::UnitCommands::Codec& codec) {
    codec.ReadUnit(in, target, modifiers);
}

} // namespace GameCore::SharedParameters
