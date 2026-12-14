#include "c6/unit_upgrade.hpp"

#include "c6/builder.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace c6::unit_upgrade {

// Linux XP2 RVA 0x2c48a20
const Manager* Manager::Get(const components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.unit_upgrade_index));
}

// Linux XP2 RVA 0x2c48a40
Manager* Manager::Edit(components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.unit_upgrade_index));
}

namespace {

using Wide = std::int64_t;

Id q8(Id value) {
    return static_cast<Id>(Wide{value} * 256);
}

Id fraction(float value) {
    const float whole = std::floor(value);
    return q8(static_cast<Id>(whole)) | (static_cast<Id>((value - whole) * 256.0f) & 255);
}

Id multiply(Id a, Id b) {
    return static_cast<Id>((Wide{a} * b) >> 8);
}

Id discounted(const initialization::StartingGrants& grants, Id cost_q8, Id percent, Id minimum) {
    const auto ratio = fraction(static_cast<float>(percent) / 100.0f);
    const Id result = static_cast<Id>(Wide{cost_q8} - multiply(cost_q8, ratio));
    // The comparison uses the unscaled minimum. Only its replacement is scaled.
    return result < q8(minimum) ? q8(grants.AdjustForGameSpeed(minimum)) : result;
}

} // namespace

// Linux XP2 RVA 0x2c48b80
void Manager::Initialize(components::Game* parent) {
    if (parent) game = parent;
}

// Linux XP2 RVA 0x2c48b90
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2c48ba0
void Manager::Reset() {
    auto* parent = game;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x23d5f10
bool AdjustPlayerUnitUpgradeResourceCostDiscount::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d5f90
bool AdjustPlayerUnitUpgradeResourceCostDiscount::Apply(initialization::GrantPlayer& player) const {
    player.ChangeUpgradeCostModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d5fb0
bool AdjustPlayerUnitUpgradeResourceCostDiscount::Remove(initialization::GrantPlayer& player) const {
    player.ChangeUpgradeCostModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x2bf4260
Id Rules::GetUpgradeCost(const initialization::StartingGrants& grants,
                         const PlayerUnitProduction& costs, Id owner, Id from, Id to,
                         Id discount, Id formation, const Unit* unit) const {
    if (grants.game.IsBarbarian(owner) || to == -1) return 0;
    Id cost = grants.economic.AdjustForGameSpeed(q8(base_cost));
    const Id old_cost = costs.GetCost(from);
    const Id delta = static_cast<Id>(Wide{costs.GetCost(to)} - old_cost);
    const Id net = std::max(0, static_cast<Id>(Wide{delta} * net_percent) / 100);
    cost = static_cast<Id>(Wide{cost} + q8(static_cast<Id>(Wide{net} * gold_per_yield)) - q8(discount));
    if (formation == 1 || formation == 2) cost = multiply(cost, q8(formation + 1));
    const auto& treasury = grants.players.at(owner).treasury;
    cost = discounted(grants, cost, treasury.GetUnitUpgradeDiscountPercent(), minimum);
    if (unit && unit->levied)
        cost = discounted(grants, cost, treasury.GetLeviedUnitUpgradeDiscountPercent(), levy_minimum);
    if (!divisor) throw std::invalid_argument("zero purchase divisor");
    const Id whole = cost >> 8;
    return whole - whole % divisor;
}

bool Manager::Valid(Id owner) const {
    const auto& players = live.grants.game.processor.players;
    return owner == live.owner && static_cast<Hash>(owner) < players.size() &&
           players[owner].valid && live.grants.players.contains(owner);
}

const TrainingDefinition* Manager::Definition(Id type) const {
    return static_cast<Hash>(type) < training.definitions.size() ? &training.definitions[type] : nullptr;
}

// Linux XP2 RVA 0x2c48bd0
Id Manager::GetUpgradeUnitType(const Unit* unit) const {
    if (!unit || static_cast<Hash>(unit->type) >= live.grants.types.size() || !Valid(unit->owner)) return -1;
    return live.grants.GetAvailableUpgrade(unit->owner, live.grants.types[unit->type]);
}

// Linux XP2 RVA 0x2c48c40
Id Manager::GetUpgradeCost(const Unit* unit) const {
    if (!unit) return 0;
    const auto target = GetUpgradeUnitType(unit);
    if (!Valid(unit->owner)) return 0;
    const Id discount = unit->veteran.GetUpgradeDiscount();
    return rules.GetUpgradeCost(live.grants, training.player, unit->owner, unit->type, target,
                                discount, unit->military_formation, unit);
}

// Linux XP2 RVA 0x2c49340
Id Manager::ResourceForUpgrade(const Unit* unit) const {
    const auto* target = Definition(GetUpgradeUnitType(unit));
    return target ? target->strategic_resource : -1;
}

// Linux XP2 RVA 0x2c49160
Id Manager::GetUpgradeResourceCost(const Unit& unit) const {
    const auto* source = Definition(unit.type);
    if (!source) return 0;
    const auto type = GetUpgradeUnitType(&unit);
    const auto* target = Definition(type);
    if (!target || target->strategic_resource == -1) return 0;
    Id cost = target->strategic_resource == source->strategic_resource ? 0
        : training.player.GetResourceCost(type, unit.military_formation);
    const auto& owner = live.grants.players.at(unit.owner);
    if (unit.levied) {
        const Id discount = owner.treasury.GetLeviedUnitUpgradeDiscountPercent();
        cost = discounted(live.grants, q8(cost), discount, rules.levy_minimum) >> 8;
    }
    if (cost <= 0) return 0;
    const Id reduction = multiply(owner.GetUpgradeCostModifier(), q8(cost)) >> 8;
    return std::max(1, static_cast<Id>(Wide{cost} - reduction));
}

// Linux XP2 RVA 0x2bed4f0
Id Territory::GetDiplomaticTerritory(Id owner, const found_city::Plot* plot) const {
    if (owner == -1 || !plot) return -1;
    const Id other = plot->owner;
    if (other == -1) return 2;
    if (other == owner || (suzerain && suzerain(other) == owner)) return 1;
    return allied && allied(owner, other) ? 1 : 3;
}

const found_city::Plot* Manager::Plot(const Unit& unit) const {
    const auto* map = live.grants.game.map;
    const auto* plot = map ? map->GetPlot(unit.operations.location) : nullptr;
    return plot ? &lifetime.world.plots.at(plot->index) : nullptr;
}

const CityBuildQueue* Manager::Queue(const found_city::World& world, const found_city::Plot* plot) {
    if (!plot || !plot->purchased) return nullptr;
    const auto [owner, id] = *plot->purchased;
    const auto player = world.players.find(owner);
    if (player == world.players.end()) return nullptr;
    const auto& cities = player->second.cities;
    const auto it = cities.find(id);
    return it == cities.end() ? nullptr : &it->second.queue;
}

PlayerResources& Manager::Resources() const {
    if (!training.resources) throw std::logic_error("missing upgrade stockpile");
    return *training.resources;
}

// Linux XP2 RVA 0x2c48ce0
bool Manager::CanUpgrade(const Unit* unit, bool visible_only, Details* details) const {
    if (!unit || live.grants.game.IsBarbarian(unit->owner)) return false;
    const auto target = GetUpgradeUnitType(unit);
    if (target == -1) return false;
    if (details) details->target = target;
    if (visible_only) return true;
    const auto& player = live.grants.players.at(unit->owner);
    bool valid = q8(GetUpgradeCost(unit)) <= player.treasury.GetGoldBalance();
    if (!valid && details) details->failures.push_back(Failure::gold);
    const auto* plot = Plot(*unit);
    if (!plot) return false;
    if (territory.GetDiplomaticTerritory(unit->owner, plot) != 1) {
        valid = false;
        if (details) details->failures.push_back(Failure::territory);
    }
    const auto* row = Definition(target);
    if (!row || row->strategic_resource == -1 || ignore_strategic) return valid;
    const auto* queue = Queue(lifetime.world, plot);
    if (!queue || !row->resource_cost || queue->CanIgnoreStrategicResourceRequirements() ||
        (ignore_levied && unit->levied)) return valid;
    const Id resource = row->strategic_resource;
    const Id available = Resources().GetResourceAmount(resource, ResourceOwnership::Owned, true);
    const Id cost = GetUpgradeResourceCost(*unit);
    if (cost <= available) return valid;
    if (details) {
        details->resource = resource;
        details->required = available > 0 ? cost - available : cost;
        details->failures.push_back(Failure::resource);
    }
    return false;
}

// Linux XP2 RVA 0x2d918b0
bool Manager::CanStart(const Unit* unit, bool visible_only, Details* details) const {
    if (!unit || !Valid(unit->owner)) return false;
    const auto& movement = live.grants.players.at(unit->owner).movement;
    return movement.units.at(unit->id).CanMove() && CanUpgrade(unit, visible_only, details);
}

// Linux XP2 RVA 0x2c189f0
void SetLevel(UnitExperience& xp, Id level) {
    xp.level = level;
    if (xp.report) xp.report(0xa038d885, xp.level);
}

// Linux XP2 RVA 0x26b0c40
void ResetCanPromote(UnitExperience& xp, bool ready) {
    xp.can_promote = ready;
    xp.at_threshold = ready;
}

// Linux XP2 RVA 0x2c29320
std::vector<Id> Veteran::GetAbilities() const {
    std::vector<Id> result;
    for (std::size_t i = 0; i < abilities.size(); ++i) {
        if (abilities[i] > 0) result.push_back(static_cast<Id>(i));
    }
    return result;
}

// Linux XP2 RVA 0x2c293b0
bool Veteran::HasAbility(Id index) const {
    return static_cast<Hash>(index) < abilities.size() && abilities[index] > 0;
}

// Linux XP2 RVA 0x2c29410
static bool ChangeCount(initialization::StartingGrants& grants, Unit& unit, Id index, Id delta,
                        const std::function<void(Unit&, Id, bool)>& report) {
    if (static_cast<Hash>(index) >= grants.abilities.size() || !delta) return false;
    auto& counts = unit.veteran.abilities;
    counts.resize(grants.abilities.size());
    const Id before = counts[index];
    const bool gained = delta > 0 && before == 0;
    if (gained && !grants.CanHaveAbility(unit, index)) return false;
    const Id after = static_cast<Id>(Wide{before} + delta);
    counts[index] = std::max(0, after);
    if ((gained || (before > 0 && after <= 0)) && grants.game.game_attached) {
        if (grants.ability_signal) grants.ability_signal(unit, index, gained);
        if (report) report(unit, index, gained);
    }
    return true;
}

// Linux XP2 RVA 0x2c29410
bool Manager::ChangeAbilityCount(Unit& unit, Id index, Id delta) {
    return ChangeCount(live.grants, unit, index, delta, ability_report);
}

// Linux XP2 RVA 0x2c49680
Id Veteran::GetUpgradeDiscount() const {
    return discount;
}

// Linux XP2 RVA 0x2c29400
bool Manager::RemoveAbilityCount(Unit& unit, Id index) {
    return ChangeAbilityCount(unit, index, -1);
}

// Linux XP2 RVA 0x2c295a0
bool AddAbilityCount(initialization::StartingGrants& grants, Unit& unit, Id index,
                     const std::function<void(Unit&, Id, bool)>& report) {
    return ChangeCount(grants, unit, index, 1, report);
}

// Linux XP2 RVA 0x2c295a0
bool Manager::AddAbilityCount(Unit& unit, Id index) {
    return unit_upgrade::AddAbilityCount(live.grants, unit, index, ability_report);
}

void Manager::Send(Event event, Unit& unit) const {
    if (notify) notify(event, unit);
}

// Linux XP2 RVA 0x2c12ca0
bool Manager::IsEmbarked(const Unit& unit) const {
    const auto& moving = live.grants.players.at(unit.owner).movement.units.at(unit.id);
    return moving.activity != skip_turn::intercept && moving.embarked;
}

// Linux XP2 RVA 0x2c28a70
void Manager::SetEmbarked(Unit& unit, bool value) {
    auto& moving = live.grants.players.at(unit.owner).movement.units.at(unit.id);
    unit.health.embarked = value;
    if (moving.embarked == value) return;
    moving.embarked = value;
    Send(Event::embarked, unit);
}

// Linux XP2 RVA 0x2c27390
void Manager::SetLevied(Unit& unit, bool value) {
    unit.levied = value;
    Send(Event::levied, unit);
}

// Adapt the starting roster to the shared movement unit setter.
void Manager::SetOriginalOwner(Unit& unit, Id owner) {
    live.grants.players.at(unit.owner).movement.units.at(unit.id).SetOriginalOwner(owner);
}

// Shared sequence in the three handlers. The operation reads the price after
// replacement, and has different transfer rules for charges, XP and abilities.
Manager::Replacement Manager::Replace(Unit& old, Id target, bool operation) {
    auto& grants = live.grants;
    auto& player = grants.players.at(old.owner);
    auto& movement = player.movement;
    Send(operation ? Event::operation : Event::command, old);
    auto& source = experience(old);
    const Id name = source.GetVeteranName();
    const Id damage = old.health.damage;
    const Id formation = old.military_formation;
    const Id points = source.GetExperiencePoints();
    const Id modifier = operation ? 0 : source.GetExperienceModifier(false, government_percent);
    const Id level = source.GetLevel();
    const bool ready = source.can_promote;
    const Id charges = operation ? old.build_charges : 0;
    const auto location = old.operations.location;
    const bool levied = old.levied;
    const auto activity = movement.units.at(old.id).activity;
    const auto original = movement.units.at(old.id).GetOriginalOwner();
    const auto parent = lifetime.pairings.GetParent(unit_lifetime::GetComponentID(old));
    const Id quote = operation ? 0 : GetUpgradeCost(&old);
    const auto carried = operation ? std::vector<Id>{} : old.veteran.GetAbilities();

    lifetime.Kill(&old, true, -1);
    Unit* next = grants.InitUnit(old.owner, target, location);
    if (!next) return {};
    const Id price = operation ? GetUpgradeCost(&old) : quote;
    player.treasury.ChangeGoldBalance(q8(-price));
    SetEmbarked(*next, IsEmbarked(old));
    auto& xp = experience(*next);
    if (name != -1) xp.SetVeteranName(name);
    if (damage > 0) next->health.SetDamage(damage, health);
    if (formation != -1) live.SetMilitaryFormation(*next, formation);
    if (level > 0) SetLevel(xp, level);
    if (points > 0) xp.ChangeExperience(points);
    if (modifier > 0) xp.ChangeGeneralExperienceModifier(modifier >> 8);
    if (charges > 0) builder::ChangeBuildCharges(*next, charges, effects);
    SetLevied(*next, levied);
    SetOriginalOwner(*next, original);
    if (operation || ready) ResetCanPromote(xp, ready);

    // XP2 scans the delayed unit here. Destination setters may fire effects,
    // so collect all indices before applying any promotion.
    std::vector<Id> earned;
    for (std::size_t i = 0; i < source.player.definitions.size(); ++i) {
        if (source.HasPromotion(static_cast<Id>(i))) earned.push_back(static_cast<Id>(i));
    }
    for (Id promotion : earned) xp.SetPromotion(promotion);
    for (Id index : carried) {
        if (!next->veteran.HasAbility(index) && abilities.at(index).permanent) {
            AddAbilityCount(*next, index);
        }
    }
    if (parent != unit_lifetime::empty) {
        lifetime.pairings.AddChild(parent, unit_lifetime::GetComponentID(*next));
    }

    skip_turn::Context context{};
    context.owner = next->owner;
    context.unit_id = next->id;
    skip_turn::Manager operations{movement.units.at(next->id), next->operations, nullptr, context, effects};
    operations.SetActivityType(activity);
    movement.FinishUnitMoves(next->id, grants.reports);
    next->health.remaining_moves_q8 = movement.units.at(next->id).remaining_q8;
    if (!next->processed_turn) {
        next->processed_turn = true;
        Send(Event::processed, *next);
    }
    return {next, levied};
}

void Manager::Record(Unit& next) {
    const auto& mover = live.grants.players.at(next.owner).movement.units.at(next.id);
    live.stats.UnitUpgraded({next.health, next.type, mover.domain, mover.ranged_combat, mover.bombard_combat,
                             0, 0, next.levied, next.military_formation == -1});
    Send(Event::upgraded, next);
}

// Linux XP2 RVA 0x2d918f0
Unit* Manager::Start(Unit& old) {
    const Id target = GetUpgradeUnitType(&old);
    auto* next = Replace(old, target, false).unit;
    if (!next) return nullptr;
    Send(Event::unit_signal, *next);
    Record(*next);
    if (base_start) base_start(old);
    return next;
}

// Linux XP2 RVA 0x2d94230
Unit* Manager::StartXP2(Unit& old) {
    const Id target = GetUpgradeUnitType(&old);
    const auto [next, levied] = Replace(old, target, false);
    if (!next) return nullptr;
    if (live.grants.game.IsMajor(old.owner)) {
        const auto* row = Definition(target);
        if (row && row->strategic_resource != -1) {
            const auto* queue = Queue(lifetime.world, Plot(*next));
            if (queue && !queue->CanIgnoreStrategicResourceRequirements() &&
                !(ignore_levied && levied)) {
                const Id resource = row->strategic_resource;
                const Id cost = GetUpgradeResourceCost(old);
                Resources().ChangeResourceAmount(resource, ResourceOwnership::Owned, -cost,
                                                 training.resource_effects);
                climate.ConsumeResource(old.owner, resource, cost, 3, true);
            }
        }
    }
    Record(*next);
    if (base_start) base_start(old);
    return next;
}

// Linux XP2 RVA 0x2db9380
Hash Operation::GetOperationHash() {
    return 0xd25fe9ae;
}

// Linux XP2 RVA 0x2db8e50
Operation::Operation(Resolver manager) : BaseHandler(GetOperationHash()), resolve(std::move(manager)) {}

// Linux XP2 RVA 0x2db8e20
Id Operation::GetOperationType(const skip_turn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db8e80
bool Operation::CanStart(const skip_turn::Manager&, const skip_turn::Operation&,
                         std::optional<PlotCoord>, bool) const {
    return false;
}

// Linux XP2 RVA 0x2db8e90
void Operation::Start(skip_turn::Manager& actor, const skip_turn::Node&, skip_turn::StartData& data) const {
    auto& manager = resolve(actor.context.owner);
    auto& old = manager.live.grants.players.at(actor.context.owner).units.at(actor.context.unit_id);
    const Id target = manager.GetUpgradeUnitType(&old);
    if (auto* next = manager.Replace(old, target, true).unit) {
        manager.Send(Event::unit_signal, *next);
        manager.Record(*next);
    }
    data.remove = true;
    data.action = true;
}

} // namespace c6::unit_upgrade

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Upgrade
// XP2 pending 0x2db9390
c6::unit_upgrade::Operation::~Operation() {
    /* XP2 assembly
    0x2db9390: push   rbx
    0x2db9391: mov    rbx,rdi
    0x2db9394: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db9399: mov    rdi,rbx
    0x2db939c: pop    rbx
    0x2db939d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2db9390";
}
// XP2 pending 0x2db9360
GameCore::Unit::Operations::Request c6::unit_upgrade::Operation::MakeRequest() {
    /* XP2 assembly
    0x2db9360: push   rbx
    0x2db9361: mov    rbx,rdi
    0x2db9364: call   1e40820 <GameCore::Unit::Operations::Upgrade::GetOperationType()@plt>
    0x2db9369: mov    rdi,rbx
    0x2db936c: mov    esi,eax
    0x2db936e: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x2db9373: mov    rax,rbx
    0x2db9376: pop    rbx
    0x2db9377: ret
    */
    throw "TODO: reconstruct 0x2db9360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Upgrade::Manager
// XP2 pending 0x2c49660
c6::unit_upgrade::Manager::Manager() {
    /* XP2 assembly
    0x2c49660: push   rbx
    0x2c49661: mov    rbx,rdi
    0x2c49664: call   1f9d0c0 <GameCore::Game::Component::IInstance::IInstance()@plt>
    0x2c49669: mov    rax,QWORD PTR [rip+0xecce08]        # 3b16478 <vtable for GameCore::Unit::Upgrade::Manager+0x2ef08>
    0x2c49670: add    rax,0x10
    0x2c49674: mov    QWORD PTR [rbx],rax
    0x2c49677: pop    rbx
    0x2c49678: ret
    */
    throw "TODO: reconstruct 0x2c49660";
}
// XP2 pending 0x2c496c0
c6::unit_upgrade::Manager::~Manager() {
    /* XP2 assembly
    0x2c496c0: push   rbx
    0x2c496c1: mov    rbx,rdi
    0x2c496c4: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x2c496c9: mov    rdi,rbx
    0x2c496cc: pop    rbx
    0x2c496cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2c496c0";
}
// XP2 pending 0x2c48a60
void c6::unit_upgrade::Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2c48a60: push   r15
    0x2c48a62: push   r14
    0x2c48a64: push   r12
    0x2c48a66: push   rbx
    0x2c48a67: sub    rsp,0x38
    0x2c48a6b: mov    rbx,rsi
    0x2c48a6e: mov    r14,rdi
    0x2c48a71: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2c48a76: mov    r15,rax
    0x2c48a79: mov    r12,rsp
    0x2c48a7c: mov    rdi,r12
    0x2c48a7f: mov    rsi,rbx
    0x2c48a82: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x2c48a87: mov    rdi,r15
    0x2c48a8a: mov    rsi,r14
    0x2c48a8d: mov    rdx,r12
    0x2c48a90: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x2c48a95: mov    rcx,QWORD PTR [rip+0xecd354]        # 3b15df0 <GameCore::Unit::Upgrade::Manager::ms_uiComponentIndex-0xea724>
    0x2c48a9c: mov    DWORD PTR [rcx],eax
    0x2c48a9e: mov    rdi,rsp
    0x2c48aa1: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2c48aa6: mov    rdi,r14
    0x2c48aa9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2c48aae: mov    rcx,QWORD PTR [rip+0xed4a8b]        # 3b1d540 <GameCore::Unit::Upgrade::Manager::ms_uiComponentID-0xe9368>
    0x2c48ab5: mov    DWORD PTR [rcx],eax
    0x2c48ab7: add    rsp,0x38
    0x2c48abb: pop    rbx
    0x2c48abc: pop    r12
    0x2c48abe: pop    r14
    0x2c48ac0: pop    r15
    0x2c48ac2: ret
    0x2c48ac3: mov    rbx,rax
    0x2c48ac6: mov    rdi,rsp
    0x2c48ac9: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2c48ace: mov    rdi,rbx
    0x2c48ad1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c48a60";
}
// XP2 pending 0x2c48ae0
GameCore::Unit::Upgrade::Manager * c6::unit_upgrade::Manager::CreateComponent() {
    /* XP2 assembly
    0x2c48ae0: push   rbp
    0x2c48ae1: push   r14
    0x2c48ae3: push   rbx
    0x2c48ae4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2c48ae9: mov    ebp,eax
    0x2c48aeb: lea    rdx,[rip+0x32ac41]        # 2f73733 <Serialization::CurrentVersion+0x93>
    0x2c48af2: mov    edi,0x18
    0x2c48af7: mov    ecx,0x2a
    0x2c48afc: mov    r8d,0x33
    0x2c48b02: xor    r9d,r9d
    0x2c48b05: mov    esi,ebp
    0x2c48b07: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2c48b0c: mov    rbx,rax
    0x2c48b0f: xorps  xmm0,xmm0
    0x2c48b12: movups XMMWORD PTR [rbx],xmm0
    0x2c48b15: mov    QWORD PTR [rbx+0x10],0x0
    0x2c48b1d: mov    rdi,rbx
    0x2c48b20: call   1dff7d0 <GameCore::Unit::Upgrade::Manager::Manager()@plt>
    0x2c48b25: mov    rax,rbx
    0x2c48b28: pop    rbx
    0x2c48b29: pop    r14
    0x2c48b2b: pop    rbp
    0x2c48b2c: ret
    0x2c48b2d: mov    r14,rax
    0x2c48b30: lea    rdx,[rip+0x32abfc]        # 2f73733 <Serialization::CurrentVersion+0x93>
    0x2c48b37: mov    ecx,0x2a
    0x2c48b3c: mov    r8d,0x33
    0x2c48b42: xor    r9d,r9d
    0x2c48b45: mov    rdi,rbx
    0x2c48b48: mov    esi,ebp
    0x2c48b4a: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2c48b4f: mov    rdi,r14
    0x2c48b52: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c48ae0";
}
// XP2 pending 0x2c48b60
const GameCore::Game::Instance & c6::unit_upgrade::Manager::GetParent() const {
    /* XP2 assembly
    0x2c48b60: mov    rax,QWORD PTR [rdi+0x8]
    0x2c48b64: ret
    */
    throw "TODO: reconstruct 0x2c48b60";
}
// XP2 pending 0x2c48b70
GameCore::Game::Instance & c6::unit_upgrade::Manager::EditParent() {
    /* XP2 assembly
    0x2c48b70: mov    rax,QWORD PTR [rdi+0x8]
    0x2c48b74: ret
    */
    throw "TODO: reconstruct 0x2c48b70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount
// XP2 pending 0x2438180
c6::unit_upgrade::AdjustPlayerUnitUpgradeResourceCostDiscount::~AdjustPlayerUnitUpgradeResourceCostDiscount() {
    /* XP2 assembly
    0x2438180: push   rbx
    0x2438181: mov    rbx,rdi
    0x2438184: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438189: mov    rdi,rbx
    0x243818c: pop    rbx
    0x243818d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438180";
}
// XP2 pending 0x2608740
c6::unit_upgrade::AdjustPlayerUnitUpgradeResourceCostDiscount::AdjustPlayerUnitUpgradeResourceCostDiscount() {
    /* XP2 assembly
    0x2608740: push   rbx
    0x2608741: mov    rbx,rdi
    0x2608744: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2608749: mov    rax,QWORD PTR [rip+0x14ff0c8]        # 3b07818 <vtable for GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount+0xab5f0>
    0x2608750: add    rax,0x10
    0x2608754: mov    QWORD PTR [rbx],rax
    0x2608757: pop    rbx
    0x2608758: ret
    */
    throw "TODO: reconstruct 0x2608740";
}
// XP2 pending 0x23d5ea0
const char * c6::unit_upgrade::AdjustPlayerUnitUpgradeResourceCostDiscount::GetTypeName() {
    /* XP2 assembly
    0x23d5ea0: lea    rax,[rip+0xacd804]        # 2ea36ab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdf7b>
    0x23d5ea7: ret
    */
    throw "TODO: reconstruct 0x23d5ea0";
}
// XP2 pending 0x23d5eb0
void c6::unit_upgrade::AdjustPlayerUnitUpgradeResourceCostDiscount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5eb0: push   rbx
    0x23d5eb1: mov    rbx,rdi
    0x23d5eb4: lea    rsi,[rip+0xacd829]        # 2ea36e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdfb4>
    0x23d5ebb: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23d5ec0: mov    rdi,rbx
    0x23d5ec3: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23d5ec8: lea    rsi,[rip+0xacd841]        # 2ea3710 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdfe0>
    0x23d5ecf: mov    rdi,rbx
    0x23d5ed2: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d5ed7: lea    rsi,[rip+0xac2cd8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d5ede: mov    rdi,rbx
    0x23d5ee1: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d5ee6: lea    rsi,[rip+0xacd86b]        # 2ea3758 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe028>
    0x23d5eed: mov    rdi,rax
    0x23d5ef0: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23d5ef5: lea    rsi,[rip+0xbaa5f0]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d5efc: mov    rdi,rax
    0x23d5eff: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d5f04: xor    esi,esi
    0x23d5f06: mov    rdi,rax
    0x23d5f09: pop    rbx
    0x23d5f0a: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23d5eb0";
}
#endif // XP2 scaffold
