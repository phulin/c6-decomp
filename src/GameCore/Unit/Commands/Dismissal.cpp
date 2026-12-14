#include "GameCore/Unit/Commands/Dismissal.hpp"

#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::DismissalCommands {
namespace {

Int add(Int a, Int b) { return Int(Hash(a) + Hash(b)); }
Int whole(Int n) { return Int(Hash(n) << 8); }
Int multiply(Int a, Int b) { return Int((std::int64_t{a} * b) >> 8); }

const Simulation::Movement::Unit& moving(const Initialization::StartingGrants& grants, const Unit& u) {
    return grants.players.at(u.owner).movement.units.at(u.id);
}

const auto& roster(const Initialization::StartingGrants& grants, Int id) {
    static const decltype(Initialization::GrantPlayer::units) empty{};
    const auto it = grants.players.find(id);
    return it == grants.players.end() ? empty : it->second.units;
}

std::optional<Int> expiry(const Unit& u) {
    if (!u.levy_start || !u.levy_duration) return {};
    return add(*u.levy_start, *u.levy_duration);
}

} // namespace

// Linux XP2 RVA 0x24304b0
bool IsLevied(const Unit& u) { return u.levied; }

// Linux XP2 RVA 0x29d3d70
bool State::IsFoundReligion(Int type) const {
    return Hash(type) < can_found.size() && can_found[type];
}

// Linux XP2 RVA 0x290b990
bool State::IsPlayerAlive(Int id) const {
    const auto& roster = owners.lifetime.world.grants.game.processor.players;
    return Hash(id) < roster.size() && roster[id].alive;
}

void State::Register(GameCore::XP2::Unit::Commands::Manager& manager) {
    GameCore::Unit::Commands::Delete::Register(manager, *this);
    GameCore::Unit::Commands::Unlevy::Register(manager, *this);
}

}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7f990
void Delete::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::DismissalCommands::State& state) { manager.Register(Create(state)); }

// Linux XP2 RVA 0x2d7fa10
std::unique_ptr<Delete> Delete::Create(Simulation::DismissalCommands::State& state) { return std::make_unique<Delete>(state); }

// Linux XP2 RVA 0x2d7fa50
Simulation::DismissalCommands::Int Delete::GetCommandType(const GameCore::XP2::Unit::Commands::Manager& manager) { return manager.GetHandlerIDFromHash(Simulation::DismissalCommands::delete_unit); }

// Linux XP2 RVA 0x2d7fa70
Delete::Delete(Simulation::DismissalCommands::State& s) : BaseHandler(Simulation::DismissalCommands::delete_unit), state(s) {}

// Linux XP2 RVA 0x2d7fa90
bool Delete::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool, Simulation::UnitCommands::Values*) {
    const auto& u = actor.unit;
    if (state.IsFoundReligion(u.type)) return false;
    return !Simulation::DismissalCommands::IsLevied(u) && u.health.damage <= 0;
}

// Linux XP2 RVA 0x2d7fae0
void Delete::Start(Simulation::UnitCommands::Actor& actor, const Command&) { Start(&actor.unit); }

// Linux XP2 RVA 0x2d7fae0
void Delete::Start(Simulation::DismissalCommands::Unit* u) {
    if (!u) return;
    if (u->IsGreatPerson() && state.log_great_person) state.log_great_person(*u);
    const auto location = u->operations.location;
    const auto owner = u->owner;
    auto& lifetime = state.owners.lifetime;
    lifetime.Kill(u, false, -1);
    // Immediate destruction erased the unit. The first siege pass ran before removal.
    lifetime.CheckForSiegeNear(location, owner);
}

// Linux XP2 RVA 0x2d7fc30
Request Delete::MakeRequest(const GameCore::XP2::Unit::Commands::Manager& manager) {
    Request out;
    out.runtime_id = GetCommandType(manager);
    return out;
}

// Linux XP2 RVA 0x2d91500
void Unlevy::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::DismissalCommands::State& state) { manager.Register(Create(state)); }

// Linux XP2 RVA 0x2d91580
std::unique_ptr<Unlevy> Unlevy::Create(Simulation::DismissalCommands::State& state) { return std::make_unique<Unlevy>(state); }

// Linux XP2 RVA 0x2d915c0
Simulation::DismissalCommands::Int Unlevy::GetCommandType(const GameCore::XP2::Unit::Commands::Manager& manager) { return manager.GetHandlerIDFromHash(Simulation::DismissalCommands::unlevy); }

// Linux XP2 RVA 0x2d915e0
Unlevy::Unlevy(Simulation::DismissalCommands::State& s) : BaseHandler(Simulation::DismissalCommands::unlevy), state(s) {}

// Linux XP2 RVA 0x2d91600
bool Unlevy::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool, Simulation::UnitCommands::Values*) {
    return CanStart(&actor.unit);
}

// Linux XP2 RVA 0x2d91600
bool Unlevy::CanStart(const Simulation::DismissalCommands::Unit* u) const {
    if (!u || !Simulation::DismissalCommands::IsLevied(*u) || u->operations.IsDelayedDeath()) return false;
    const auto& grants = state.owners.lifetime.world.grants;
    const auto original = Simulation::DismissalCommands::moving(grants, *u).GetOriginalOwner();
    if (original == u->owner || !state.IsPlayerAlive(original)) return false;
    const auto end = Simulation::DismissalCommands::expiry(*u);
    return end && *end > grants.game.GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2d916d0
void Unlevy::Start(Simulation::UnitCommands::Actor& actor, const Command& command) { Start(&actor, command); }

// Linux XP2 RVA 0x2d916d0
void Unlevy::Start(Simulation::UnitCommands::Actor* actor, const Command& command) {
    if (!actor) return;
    const auto original = actor->operations.unit.GetOriginalOwner();
    state.owners.ChangeOwner(&actor->unit, original, false, true);
    BaseHandler::Start(*actor, command);
}

// Linux XP2 RVA 0x2d91740
Request Unlevy::MakeRequest(const GameCore::XP2::Unit::Commands::Manager& manager) {
    Request out;
    out.runtime_id = GetCommandType(manager);
    return out;
}

} // namespace GameCore::Unit::Commands

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235eee0
bool CityLevyUnitsInTerritory::Initialize(std::optional<Simulation::DismissalCommands::Int> definition, std::optional<Simulation::DismissalCommands::Int> duration_q8) {
    type = definition.value_or(-1);
    duration = duration_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x235efa0
bool CityLevyUnitsInTerritory::Apply(Simulation::DismissalCommands::State& state, const GameCore::City::Instance& city) const {
    auto& lifetime = state.owners.lifetime;
    const auto& grants = lifetime.world.grants;
    std::vector<GameCore::Player::ComponentID> occupants;
    using Hex = Simulation::FoundCity::CityHexspace;
    const auto count = Hex::GetNumPlots();
    for (Simulation::DismissalCommands::Hash i = 0; i < count; ++i) {
        const auto* plot = Hex::GetPlotFromCityIndex(*grants.game.map, city, i);
        if (!plot) continue;
        const auto working = lifetime.world.plots.at(plot->index).working;
        if (!working || working->id != city.key.id) continue;
        const auto& units = grants.occupants.GetUnits(plot->location);
        occupants.insert(occupants.end(), units.begin(), units.end());
    }
    for (const auto key : occupants) {
        auto* old = lifetime.EditUnit(key);
        if (!old || old->type != type) continue;
        Simulation::DismissalCommands::Unit* next = nullptr;
        state.owners.ChangeOwner(old, city.key.owner, true, false, &next);
        if (!next) continue;
        next->levy_start = grants.game.GetCurrentGameTurn();
        next->levy_duration = duration;
        if (state.report_unit) state.report_unit(Simulation::UnitLifetime::GetComponentID(*next), 0);
        if (state.report_player) state.report_player(city.key.owner);
    }
    return true;
}

// Linux XP2 RVA 0x235f280
bool CityLevyUnitsInTerritory::Remove(const GameCore::City::Instance&) const { return false; }

// Linux XP2 RVA 0x235f290
bool CityLevyUnitsInTerritory::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace Simulation::DismissalCommands {

void State::ReturnUnit(Unit& u, Int target) {
    if (IsPlayerAlive(target)) owners.ChangeOwner(&u, target, false, true);
    else owners.lifetime.Kill(&u, true, -1);
}

// Linux XP2 RVA 0x2b20c20
void State::ManageIndividualLevies(Int owner) {
    auto& grants = owners.lifetime.world.grants;
    std::vector<GameCore::Player::ComponentID> due;
    for (const auto& [id, unit] : roster(grants, owner)) {
        if (!IsLevied(unit) || unit.operations.IsDelayedDeath() ||
            moving(grants, unit).GetOriginalOwner() == unit.owner) continue;
        const auto end = expiry(unit);
        if (end && *end <= grants.game.GetCurrentGameTurn()) due.push_back(Simulation::UnitLifetime::GetComponentID(unit));
    }
    for (const auto key : due) {
        if (auto* u = owners.lifetime.EditUnit(key))
            ReturnUnit(*u, moving(grants, *u).GetOriginalOwner());
    }
    if (report_player) report_player(owner);
}

// Linux XP2 RVA 0x2c273d0
bool CanBeLevied(const Initialization::StartingGrants& grants, const Unit& u, Int original) {
    const auto& movement = moving(grants, u);
    return movement.GetOriginalOwner() == original && !u.operations.IsDelayedDeath() &&
           (Fortify::IsCombat(movement) || Harvest::GetFormationClass(grants, u) == 1);
}

// Linux XP2 RVA 0x2b20950
Int Player::GetSuzerain() const { return suzerain; }

// Linux XP2 RVA 0x208ec60
bool Player::HasSuzerain() const { return GetSuzerain() != -1; }

// Linux XP2 RVA 0x2b22e70
Int Player::GetLevyTurnCounter() const { return counter; }

// Linux XP2 RVA 0x29eb570
bool Player::HasLevyActive() const { return GetLevyTurnCounter() >= 0; }

// Linux XP2 RVA 0x2b22e80
Int State::GetLevyTurnLimit() const {
    return owners.lifetime.world.grants.AdjustForGameSpeed(military_duration);
}

bool State::Receives(Int id) const {
    return Influence::CanReceiveInfluence({id, IsPlayerAlive(id), players.at(id).level});
}

// Linux XP2 RVA 0x2b20ec0
void State::IncrementLevyTurnCounter(Int target) {
    if (!Receives(target)) return;
    auto& player = players.at(target);
    player.counter = add(player.counter, 1);
    if (player.counter >= GetLevyTurnLimit()) {
        const auto owner = player.GetSuzerain();
        if (owner == -1) return;
        ReturnLeviedMilitary(owner, target);
    }
    if (report_player) report_player(target);
}

// Linux XP2 RVA 0x2b22610
void State::ResetLevyTurnCounter(Int target) {
    if (IsPlayerAlive(target) && !Receives(target)) return;
    players.at(target).counter = -1;
    if (report_player) report_player(target);
}

// Linux XP2 RVA 0x2b24290
void Player::AddLevyDiscountPercent(Int percent) { discounts.push_back(percent); }

// Linux XP2 RVA 0x2b242b0
void Player::RemoveLevyDiscountPercent(Int percent) {
    const auto it = std::ranges::find(discounts, percent);
    if (it != discounts.end()) discounts.erase(it);
}

// Linux XP2 RVA 0x2b22120
Int Player::GetLevyDiscountPercent(Int percent_q8) const {
    for (const Int discount : discounts) {
        const auto factor = whole(Int(100u - Hash(discount))) / 100;
        percent_q8 = multiply(percent_q8, factor);
    }
    return percent_q8;
}

// Linux XP2 RVA 0x2b21f60
Int State::GetLevyMilitaryCost(Int owner, Int target) const {
    auto& grants = owners.lifetime.world.grants;
    const auto& buyer = players.at(owner);
    Int total = 0;
    for (const auto& [id, unit] : roster(grants, target)) {
        if (!CanBeLevied(grants, unit, target)) continue;
        if (!buyer.production) throw std::logic_error("missing levy production costs");
        const auto cost = buyer.production->GetCost(unit.type);
        const auto gold = CityPurchase::CalculatePurchaseCostFromProductionCost(cost, PurchaseYield::gold);
        total = add(total, whole(gold));
    }
    return (multiply(total, buyer.GetLevyDiscountPercent(whole(purchase_percent))) / 100) >> 8;
}

// Linux XP2 RVA 0x2b21d40
bool State::CanLevyMilitary(Int owner, Int target) const {
    auto& grants = owners.lifetime.world.grants;
    const auto& units = roster(grants, target);
    if (!std::ranges::any_of(units, [&](const auto& row) {
        return CanBeLevied(grants, row.second, target);
    })) return false;
    const auto& lender = players.at(target);
    if (!Receives(target) || lender.HasLevyActive() || lender.GetSuzerain() != owner ||
        owners.lifetime.at_war(owner, target)) return false;
    const auto balance = grants.players.at(owner).treasury.GetGoldBalance();
    return balance > whole(GetLevyMilitaryCost(owner, target));
}

// Linux XP2 RVA 0x2b221d0
void State::LevyMilitary(Int owner, Int target) {
    if (!CanLevyMilitary(owner, target)) return;
    auto& grants = owners.lifetime.world.grants;
    auto* stats = players.at(owner).stats;
    if (!stats || !owners.initialize) throw std::logic_error("missing levy stats or initialization");
    const auto cost = GetLevyMilitaryCost(owner, target);
    grants.players.at(owner).treasury.ChangeGoldBalance(Int(0u - Hash(whole(cost))));
    std::vector<GameCore::Player::ComponentID> selected;
    for (const auto& [id, unit] : roster(grants, target)) {
        if (CanBeLevied(grants, unit, target)) selected.push_back(Simulation::UnitLifetime::GetComponentID(unit));
    }
    for (const auto key : selected) {
        if (auto* u = owners.lifetime.EditUnit(key)) owners.ChangeOwner(u, owner, true, true);
    }
    IncrementLevyTurnCounter(target);
    stats->ChangeGoldSpentLevying(cost);
    grants.game.GetSignals().player_levy_military.Emit(owner, target);
    if (levied) levied(owner, target);
}

// Linux XP2 RVA 0x2b22430
void State::ReturnLeviedMilitary(Int owner, Int target) {
    auto& grants = owners.lifetime.world.grants;
    std::vector<GameCore::Player::ComponentID> selected;
    for (const auto& [id, unit] : roster(grants, owner)) {
        if (IsLevied(unit) && !unit.operations.IsDelayedDeath() &&
            moving(grants, unit).GetOriginalOwner() == target) selected.push_back(Simulation::UnitLifetime::GetComponentID(unit));
    }
    for (const auto key : selected) {
        if (auto* u = owners.lifetime.EditUnit(key)) ReturnUnit(*u, target);
    }
    ResetLevyTurnCounter(target);
}

void State::Bind(PlayerOperations::Manager& manager) {
    manager.calls.levy = [this, owner = manager.player](Int target) { LevyMilitary(owner, target); };
    manager.calls.return_levied = [this, owner = manager.player](Int target) {
        ReturnLeviedMilitary(owner, target);
    };
}

void State::TransferSight(Int id) {
    auto& player = players.at(id);
    if (player.capital_sight <= 0 || !player.HasSuzerain()) return;
    const auto recipient = player.GetSuzerain();
    const auto& world = owners.lifetime.world;
    const auto& game = world.grants.game;
    for (const auto key : game.players.at(id).city_order) {
        const auto& city = world.players.at(id).cities.at(key);
        if (!city.identity.capital) continue;
        if (!city.original_capital || city.identity.original_owner != id ||
            !city.identity.location.IsValid()) return;
        // XP2 calls GetPlot(int) with the zero-extended result of a second
        // IsValid call, even when the actual capital has another plot index.
        const auto* plot = game.map->GetPlot(Int(city.identity.location.IsValid()));
        if (!plot) return;
        if (!game.visibility) throw std::logic_error("missing suzerain visibility");
        game.visibility->ChangeRadiusVisibilityCount(recipient, plot->index, 3, -player.capital_sight);
        player.capital_sight = 0;
        game.visibility->AddOutgoingVisibility(id, recipient);
        return;
    }
}

// Linux XP2 RVA 0x2b207a0
void State::DoTurn(GameCore::Player::Influence& points, const Influence::Context& context,
                   const Influence::Observer& observer) {
    const auto owner = context.owner.id;
    TransferSight(owner);
    auto live = context;
    live.owner.alive = IsPlayerAlive(owner);
    if (Influence::CanGiveInfluence(live.owner)) {
        points.AccrueTurn(live, observer);
        ManageIndividualLevies(owner);
    }
    if (players.at(owner).HasLevyActive()) IncrementLevyTurnCounter(owner);
}

} // namespace Simulation::DismissalCommands

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7fc80
Delete::~Delete() = default;

// Linux XP2 RVA 0x2d91790
Unlevy::~Unlevy() = default;

} // namespace GameCore::Unit::Commands

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235eec0
const char* CityLevyUnitsInTerritory::GetTypeName() { return "EFFECT_CITY_LEVY_UNITS_IN_TERRITORY"; }

// Linux XP2 RVA 0x235eed0
void CityLevyUnitsInTerritory::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24d2a70
void CityLevyUnitsInTerritory::Construct() {
    /* XP2 assembly
    0x24d2a70: push   rbx
    0x24d2a71: mov    rbx,rdi
    0x24d2a74: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24d2a79: mov    rax,QWORD PTR [rip+0x1636b00]        # 3b09580 <vtable for GameEffects::Effects::CityLevyUnitsInTerritory+0xc3928>
    0x24d2a80: add    rax,0x10
    0x24d2a84: mov    QWORD PTR [rbx],rax
    0x24d2a87: pop    rbx
    0x24d2a88: ret
    */
    ::xp2::unimplemented(0x24d2a70);
}

} // namespace GameEffects::Effects
