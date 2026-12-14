#include "c6/religious_actions.hpp"

#include "c6/congress.hpp"
#include "c6/fortify.hpp"
#include "c6/relics.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::religion {

// Linux XP2 RVA 0x2a16cf0
ReligionData* GameReligion::EditReligion(Id type) {
    for (auto& data : religions.Edit()) if (data.type == type) return &data;
    return nullptr;
}

// Linux XP2 RVA 0x2d930b0
bool ReligionData::IsAnyoneCondemns() const { return anyone_condemns_favor > 0; }

// Linux XP2 RVA 0x2d930d0
Id ReligionData::GetAnyoneCondemnsFavor() const { return anyone_condemns_favor; }

// Linux XP2 RVA 0x242afd0
void ReligionData::ChangeAnyoneCondemnsFavor(Id delta) {
    anyone_condemns_favor = Id(std::uint32_t(anyone_condemns_favor) + delta);
}

// Linux XP2 RVA 0x2d930c0
bool ReligionData::IsCondemnProhibited() const { return condemn_prohibited; }

// Linux XP2 RVA 0x242b5e0
void ReligionData::SetCondemnProhibited(bool value) { condemn_prohibited = value; }

// Linux XP2 RVA 0x2b62610
Id PlayerReligion::GetCombatLoss() const { return combat_loss; }

// Linux XP2 RVA 0x2422270
void PlayerReligion::ChangeCombatLoss(Id delta) { combat_loss = Id(std::uint32_t(combat_loss) + delta); }

// Linux XP2 RVA 0x2428680
void CityReligion::ChangeReligiousCombatBonus(Id delta) {
    religious_combat_bonus = Id(std::uint32_t(religious_combat_bonus) + delta);
}

// Linux XP2 RVA 0x2be22e0
Id CityReligion::GetReligiousCombatBonus() const { return religious_combat_bonus; }

// Linux XP2 RVA 0x242cfe0
void PlayerReligion::ChangeUnitsReligionStrengthByReligion(Id index, Id delta) {
    auto& value = strength_by_religion.at(index);
    value = Id(std::uint32_t(value) + delta);
}

// The caller resolves the definition collection index for a nonempty religion.
// Linux XP2 RVA 0x2b61740
Id PlayerReligion::GetUnitsReligionStrengthByReligion(Id type, Id index) const {
    return type == none ? 0 : strength_by_religion.at(index);
}

// Linux XP2 RVA 0x2b62620
bool CityReligion::IsReligionIgnoreCombat() const { return ignore_combat; }

// Linux XP2 RVA 0x2428620
void CityReligion::SetReligionIgnoreCombat(bool value) { ignore_combat = value; }

} // namespace c6::religion

namespace c6::movement {

// Linux XP2 RVA 0x2d914c0
std::int32_t MovementModifiers::GetDirectLoyaltyDamage() const { return direct_loyalty_damage; }

// Linux XP2 RVA 0x2428f80
void MovementModifiers::ChangeDirectLoyaltyDamage(std::int32_t delta, std::int32_t maximum) {
    const auto sum = std::int32_t(std::uint32_t(direct_loyalty_damage) + delta);
    direct_loyalty_damage = sum < 0 ? 0 : std::min(sum, maximum);
}

} // namespace c6::movement

namespace c6::religious_actions {
namespace {
using religious_units::UnitReligion;

Id negate(Id value) { return Id(0u - Hash(value)); }
Id whole(Id value) { return Id(Hash(value) << 8); }

religion::ReligionData* subject(religion::GameReligion& game, Id type) {
    return type == -1 || type == 0 ? nullptr : game.EditReligion(type);
}

movement::Unit& moving(const Rules& rules, const StartingUnit& unit) {
    return rules.lifetime.world.grants.players.at(unit.owner).movement.units.at(unit.id);
}

StartingUnit& actor(const Rules& rules, const ops::Manager& manager) {
    auto* unit = rules.lifetime.EditUnit({manager.context.owner, manager.context.unit_id});
    if (!unit || &unit->operations != &manager.operations || &moving(rules, *unit) != &manager.unit)
        throw std::invalid_argument("religious action requires live unit and queue");
    return *unit;
}

void finish(const Rules& rules, const StartingUnit& unit) {
    auto& grants = rules.lifetime.world.grants;
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
}

void report_location(const Rules& rules, ops::Manager& manager) {
    const auto location = manager.operations.location;
    if (rules.observer_can_see && rules.observer_can_see(manager.context.owner))
        manager.Send({ops::EventType(0xb6b48d9c), 0, location.x, location.y});
}

void report_heal(const Rules& rules, ops::Effects& effects, const StartingUnit& unit, Hash subtype) {
    const bool visible = rules.local_visibility && rules.local_visibility(unit.operations.location);
    effects.Send(unit.owner, unit.id, {ops::EventType(0x981a9186), subtype, visible});
}
} // namespace

// Linux XP2 RVA 0x23cd9c0
bool AdjustAnyoneCondemnsFavor::Initialize(std::optional<Id> amount_q8, Id religion) {
    amount = amount_q8.value_or(256) >> 8;
    type = religion;
    return true;
}

// Linux XP2 RVA 0x23cda80
bool AdjustAnyoneCondemnsFavor::Apply(religion::GameReligion& game) const {
    auto* data = subject(game, type);
    if (!data) return false;
    data->ChangeAnyoneCondemnsFavor(amount);
    return true;
}

// Linux XP2 RVA 0x23cdac0
bool AdjustAnyoneCondemnsFavor::Remove(religion::GameReligion& game) const {
    auto* data = subject(game, type);
    if (!data) return false;
    data->ChangeAnyoneCondemnsFavor(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cfaa0
bool AdjustCondemnProhibited::Initialize(std::optional<Id> prohibited_q8, Id religion) {
    prohibited = (prohibited_q8.value_or(256) >> 8) != 0;
    type = religion;
    return true;
}

// Linux XP2 RVA 0x23cfb60
bool AdjustCondemnProhibited::Apply(religion::GameReligion& game) const {
    auto* data = subject(game, type);
    if (!data) return false;
    data->SetCondemnProhibited(prohibited);
    return true;
}

// Linux XP2 RVA 0x23cfba0
bool AdjustCondemnProhibited::Remove(religion::GameReligion& game) const {
    auto* data = subject(game, type);
    if (!data) return false;
    data->SetCondemnProhibited(!prohibited);
    return true;
}

// Linux XP2 RVA 0x23539a0
bool AdjustReligiousCombatLoss::Initialize(std::optional<Id> reduction_q8) {
    reduction = reduction_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2353a20
bool AdjustReligiousCombatLoss::Apply(religion::PlayerReligion& founder) const {
    founder.ChangeCombatLoss(negate(reduction));
    return true;
}

// Linux XP2 RVA 0x2353a60
bool AdjustReligiousCombatLoss::Remove(religion::PlayerReligion& founder) const {
    founder.ChangeCombatLoss(reduction);
    return true;
}

// Linux XP2 RVA 0x2353aa0
bool AdjustReligiousCombatLoss::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a3800
bool AdjustCityReligiousCombatBonus::Initialize(std::optional<Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a3880
bool AdjustCityReligiousCombatBonus::Apply(religion::CityReligion& city) const {
    city.ChangeReligiousCombatBonus(amount);
    return true;
}

// Linux XP2 RVA 0x23a38a0
bool AdjustCityReligiousCombatBonus::Remove(religion::CityReligion& city) const {
    city.ChangeReligiousCombatBonus(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d8760
bool AdjustUnitsReligiousStrengthByReligionType::Initialize(std::optional<Id> amount_q8, Id religion_index) {
    amount = amount_q8.value_or(0) >> 8;
    index = religion_index;
    return true;
}

// Both native effects return zero after changing the indexed strength.
// Linux XP2 RVA 0x23d8820
bool AdjustUnitsReligiousStrengthByReligionType::Apply(religion::PlayerReligion& player) const {
    player.ChangeUnitsReligionStrengthByReligion(index, amount);
    return false;
}

// Linux XP2 RVA 0x23d8840
bool AdjustUnitsReligiousStrengthByReligionType::Remove(religion::PlayerReligion& player) const {
    player.ChangeUnitsReligionStrengthByReligion(index, negate(amount));
    return false;
}

// Linux XP2 RVA 0x23a3580
bool AdjustCityReligionIgnoreCombat::Initialize(std::optional<bool> enabled) {
    enable = enabled.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a35e0
bool AdjustCityReligionIgnoreCombat::Apply(religion::CityReligion& city) const {
    city.SetReligionIgnoreCombat(enable);
    return true;
}

// Linux XP2 RVA 0x23a3600
bool AdjustCityReligionIgnoreCombat::Remove(religion::CityReligion& city) const {
    city.SetReligionIgnoreCombat(!enable);
    return true;
}

// Linux XP2 RVA 0x23a9370
bool AdjustUnitDirectLoyaltyDamage::Initialize(std::optional<Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a93f0
bool AdjustUnitDirectLoyaltyDamage::Apply(movement::Unit& unit, Id maximum) const {
    unit.modifiers.ChangeDirectLoyaltyDamage(amount, maximum);
    return true;
}

// Linux XP2 RVA 0x23a9410
bool AdjustUnitDirectLoyaltyDamage::Remove(movement::Unit& unit, Id maximum) const {
    unit.modifiers.ChangeDirectLoyaltyDamage(negate(amount), maximum);
    return true;
}

// Linux XP2 RVA 0x2b5efd0
void Rules::SpreadReligiousPressure(Id winner, Id loser, PlotCoord origin, Id responsible,
                                    Id gain, Id loss_q8, Id radius) const {
    const auto& game = lifetime.world.religions;
    const auto& map = game.map;
    const religion::PlayerReligion* owner = nullptr;
    Id founded = -1;
    for (auto* city : game.ever_alive_cities) {
        if (owner != &city->parent->owner) {
            owner = &city->parent->owner;
            founded = owner->GetReligionTypeCreated(game);
        }
        if (map.GetPlotDistance(map.GetPlotIndex(city->parent->location), map.GetPlotIndex(origin)) > radius)
            continue;
        if (loss_q8 > 0 && (founded == -1 || founded != loser || !city->IsReligionIgnoreCombat()))
            city->RemovePressureOneReligion(loser, loss_q8, responsible, game);
        if (winner != -1 && (founded == winner || founded == -1 || !city->IsReligionIgnoreCombat()))
            city->AddReligiousPressure(winner, whole(gain), -1, game);
    }
}

// Linux XP2 RVA 0x2b60c00
void Rules::ApplyReligiousCombatImpact(Id winner, Id loser, PlotCoord origin, Id responsible,
                                       bool capture) const {
    const auto amount = capture ? capture_pressure : victory_pressure;
    const auto& world = lifetime.world;
    Id loss = 0;
    if (const auto* data = loser == -1 ? nullptr : world.religions.GetReligion(loser)) {
        const auto& founder = world.grants.players.at(data->founder).religion;
        const auto product = Id((100u + Hash(founder.GetCombatLoss())) * Hash(amount));
        loss = whole(product / 100);
    }
    SpreadReligiousPressure(winner, loser, origin, responsible, amount, loss,
                            capture ? capture_range : victory_range);
}

// Linux XP2 RVA 0x2da8340
ReligiousHeal::ReligiousHeal(Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2da8a80
Hash ReligiousHeal::GetOperationHash() { return 0xb2bdb074; }

// Linux XP2 RVA 0x2da8310
Id ReligiousHeal::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da8790
ops::Request ReligiousHeal::MakeRequest(const ops::Context& context) {
    return {{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2da82d0
std::unique_ptr<ReligiousHeal> ReligiousHeal::Create(Rules& rules) {
    return std::make_unique<ReligiousHeal>(rules);
}

// Linux XP2 RVA 0x2da82a0
bool ReligiousHeal::Register(unit_operations::Registry& registry, Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2da87b0
std::vector<Occupant> ReligiousHeal::GetHealTargets(const ops::Manager& manager) const {
    const auto& unit = actor(rules, manager);
    const auto& world = rules.lifetime.world;
    const auto type = UnitReligion::GetReligionType(manager.unit);
    std::vector<Occupant> result;
    const auto scan = [&](PlotCoord location) {
        for (const auto key : world.grants.occupants.GetUnits(location, unit.layer)) {
            const auto* target = rules.lifetime.EditUnit(key);
            if (!target) continue;
            const auto& state = moving(rules, *target);
            if (UnitReligion::GetReligiousStrength(state) > 0 &&
                UnitReligion::GetReligionType(state) == type && target->health.damage > 0)
                result.push_back(key);
        }
    };
    scan(unit.operations.location);
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* plot = world.religions.map.GetAdjacentPlot(unit.operations.location, direction);
        if (plot) scan(plot->location);
    }
    return result;
}

// Linux XP2 RVA 0x2da8370
bool ReligiousHeal::CanStart(const ops::Manager& manager, const ops::Operation&,
                              std::optional<PlotCoord>, bool preview) const {
    return actor(rules, manager).religion.GetReligiousHealCharges() > 0 && manager.unit.CanMove() &&
           (preview || !GetHealTargets(manager).empty());
}

// Linux XP2 RVA 0x2da8400
void ReligiousHeal::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = actor(rules, manager);
    report_location(rules, manager);
    report_heal(rules, manager.effects, unit, 0xfc565fbe);
    const auto targets = GetHealTargets(manager);
    const auto delta = negate(rules.heal_amount);
    if (!targets.empty()) {
        for (const auto key : targets) {
            auto* target = rules.lifetime.EditUnit(key);
            if (!target) continue;
            target->health.ChangeDamage(delta, rules.health);
            report_heal(rules, manager.effects, *target, 0x8cda1c06);
        }
        unit.religion.ChangeReligiousHealCharges(-1, manager.effects);
        if (rules.healed) rules.healed(unit, Id(targets.size()));
        if (unit.religion.GetReligiousHealCharges() > 0) finish(rules, unit);
        else {
            manager.Send({ops::EventType(0xc1300ee7), 0, 0});
            rules.lifetime.world.DelayedDestroy(&unit);
        }
    }
    data.action = !targets.empty();
}

// Linux XP2 RVA 0x2d7f1f0
CondemnHeretic::CondemnHeretic(Rules& rules) : BaseHandler(condemn), rules(rules) {}

// Linux XP2 RVA 0x2d7f1b0
std::unique_ptr<CondemnHeretic> CondemnHeretic::Create(Rules& rules) {
    return std::make_unique<CondemnHeretic>(rules);
}

// Linux XP2 RVA 0x2d7f130
void CondemnHeretic::Register(Rules& rules) { rules.commands.Register(Create(rules)); }

// Linux XP2 RVA 0x2d7f910
cmd::Request CondemnHeretic::MakeRequest(const cmd::Manager& manager) {
    cmd::Request request;
    request.runtime_id = manager.GetHandlerIDFromHash(condemn);
    return request;
}

// Linux XP2 RVA 0x2d92860
XP2CondemnHeretic::XP2CondemnHeretic(Rules& rules) : CondemnHeretic(rules) {}

// Linux XP2 RVA 0x2d927f0
std::unique_ptr<XP2CondemnHeretic> XP2CondemnHeretic::Create(Rules& rules) {
    return std::make_unique<XP2CondemnHeretic>(rules);
}

// Linux XP2 RVA 0x2d92770
void XP2CondemnHeretic::Register(Rules& rules) { rules.commands.Register(Create(rules)); }

bool CondemnHeretic::CheckTargets(const cmd::Actor& source, bool preview, cmd::Values* results,
                                  bool expansion) const {
    const auto& unit = source.unit;
    const auto& state = source.operations.unit;
    if (unit.operations.IsDelayedDeath() ||
        (source.operations.context.unit_human && state.activity != ops::awake) ||
        !state.CanMove() || !fortify::IsCombat(state) || state.domain == 1 ||
        (state.embarked && !(expansion && state.fight_while_embarked))) return false;
    const auto& world = rules.lifetime.world;
    const auto* plot = world.religions.map.GetPlot(unit.operations.location);
    if (!plot) return false;
    const auto targets = world.grants.occupants.GetUnits(plot->location, 3);
    if (std::ranges::none_of(targets, [&](Occupant key) { return key.owner != unit.owner; })) return false;
    if (preview) return true;

    const auto& player = world.grants.players.at(unit.owner).religion;
    bool banned = false, peace = false, same = false, eligible = false;
    for (const auto key : targets) {
        const auto* target = rules.lifetime.EditUnit(key);
        if (!target || target->owner == unit.owner) continue;
        if (!expansion && !rules.lifetime.at_war(unit.owner, target->owner)) {
            peace = true;
            continue;
        }
        const auto type = UnitReligion::GetReligionType(moving(rules, *target));
        const auto* data = expansion && type != -1 ? world.religions.GetReligion(type) : nullptr;
        if (type == player.GetReligionTypeCreated(world.religions)) same = true;
        else if (data && data->IsAnyoneCondemns()) eligible = true;
        else if (data && data->IsCondemnProhibited()) banned = true;
        else if (!expansion || rules.lifetime.at_war(unit.owner, target->owner)) eligible = true;
        else peace = true;
    }
    if (!eligible && results) {
        if (banned) results->strings[failures].push_back("LOC_UNITCOMMAND_CONDEMN_HERETIC_BANNED_WORLD_CONGRESS");
        if (peace) results->strings[failures].push_back("LOC_UNITCOMMAND_CONDEMN_HERETIC_REQUIRES_WAR_DECLARATION");
        if (same) results->strings[failures].push_back("LOC_UNITCOMMAND_CONDEMN_HERETIC_STARTED_THIS_RELIGION");
    }
    return eligible;
}

// Linux XP2 RVA 0x2d7f210
bool CondemnHeretic::CanStart(const cmd::Actor& source, const cmd::Command&, bool preview,
                              cmd::Values* results) {
    return CheckTargets(source, preview, results, false);
}

// Linux XP2 RVA 0x2d92880
bool XP2CondemnHeretic::CanStart(const cmd::Actor& source, const cmd::Command&, bool preview,
                                 cmd::Values* results) {
    return CheckTargets(source, preview, results, true);
}

void CondemnHeretic::Execute(cmd::Actor& source, const cmd::Command& command, bool expansion) {
    const auto& unit = source.unit;
    auto& world = rules.lifetime.world;
    const auto* plot = world.religions.map.GetPlot(unit.operations.location);
    if (!plot) return;
    report_location(rules, source.operations);
    const auto& player = world.grants.players.at(unit.owner).religion;
    const auto layer = world.grants.occupants.GetUnits(plot->location, 3);
    // Both loops cache end before Kill. Erase shifts the live prefix left
    // (0x2a4f060) and leaves the old tail untouched (0x243c170).
    std::vector<Occupant> slots(layer.begin(), layer.end());
    for (const auto key : slots) {
        auto* target = rules.lifetime.EditUnit(key);
        if (!target || target->owner == unit.owner) continue;
        if (!expansion && !rules.lifetime.at_war(unit.owner, target->owner)) continue;
        const auto type = UnitReligion::GetReligionType(moving(rules, *target));
        const auto* data = expansion && type != -1 ? world.religions.GetReligion(type) : nullptr;
        // The XP2 Start loop requires an existing religion but does not repeat the prohibition check.
        if (expansion && (!data || (!data->IsAnyoneCondemns() &&
                                    !rules.lifetime.at_war(unit.owner, target->owner)))) continue;
        if (type == player.GetReligionTypeCreated(world.religions)) continue;
        rules.lifetime.Kill(target, true, unit.owner);
        if (rules.notify) rules.notify({key, {unit.owner, unit.id}, unit.operations.location});
        rules.ApplyReligiousCombatImpact(-1, UnitReligion::GetReligionType(moving(rules, *target)),
                                         unit.operations.location, unit.owner, true);
        if (expansion) {
            const auto* current = world.religions.GetReligion(type);
            if (current && current->IsAnyoneCondemns())
                rules.congress(unit.owner).ChangeDiplomaticFavor(current->GetAnyoneCondemnsFavor(), 1);
        }
        const auto live = world.grants.occupants.GetUnits(plot->location, 3);
        if (live.empty()) break;
        std::copy_n(live.begin(), std::min(live.size(), slots.size()), slots.begin());
    }
    finish(rules, unit);
    BaseHandler::Start(source, command);
}

// Linux XP2 RVA 0x2d7f530
void CondemnHeretic::Start(cmd::Actor& source, const cmd::Command& command) {
    Execute(source, command, false);
}

// Linux XP2 RVA 0x2d92c70
void XP2CondemnHeretic::Start(cmd::Actor& source, const cmd::Command& command) {
    Execute(source, command, true);
}

// Linux XP2 RVA 0x2c28c00
void ChangeActionCharges(StartingUnit& unit, Id delta, ops::Effects& effects) {
    const auto previous = unit.GetActionCharges();
    unit.action_charges = std::max(0, Id(Hash(previous) + delta));
    if (delta) effects.Send(unit.owner, unit.id, {ops::EventType(0xb2176dc4), 0, unit.action_charges, previous});
}

// Linux XP2 RVA 0x2d90d90
SpreadDissent::SpreadDissent(Rules& rules) : BaseHandler(dissent), rules(rules) {}

// Linux XP2 RVA 0x2d90d30
std::unique_ptr<SpreadDissent> SpreadDissent::Create(Rules& rules) {
    return std::make_unique<SpreadDissent>(rules);
}

// Linux XP2 RVA 0x2d90cb0
void SpreadDissent::Register(Rules& rules) { rules.commands.Register(Create(rules)); }

// Linux XP2 RVA 0x2d90d70
Id SpreadDissent::GetCommandType(const cmd::Manager& manager) {
    return manager.GetHandlerIDFromHash(dissent);
}

// Linux XP2 RVA 0x2d914d0
Location& SpreadDissent::EditParameters(const std::shared_ptr<cmd::Parameters>& parameters) {
    return dynamic_cast<Location&>(*parameters);
}

// Linux XP2 RVA 0x2d91300
std::shared_ptr<cmd::Parameters> SpreadDissent::MakeParameters() const {
    return std::make_shared<Location>();
}

// Linux XP2 RVA 0x2d91270
bool SpreadDissent::MakeRequests(const cmd::Manager& manager, PlotCoord location, cmd::Request& request) {
    request.runtime_id = GetCommandType(manager);
    if (!manager.MakeParameters(request) || !request.parameters) return false;
    EditParameters(request.parameters).SetAsLocation(location);
    return true;
}

// Linux XP2 RVA 0x2d91460
void SpreadDissent::InspectTarget(const StartingUnit& unit, const Map::Plot& plot, bool& found) const {
    const auto& world = rules.lifetime.world;
    const auto& tile = world.plots.at(plot.index);
    if (tile.district != -1 && tile.district == world.center_district && tile.owner != unit.owner)
        found = true;
}

// Linux XP2 RVA 0x2d90db0
bool SpreadDissent::CanStart(const cmd::Actor& source, const cmd::Command&, bool preview, cmd::Values* results) {
    const auto& unit = source.unit;
    if (!rules.commands.hold_cycling.contains(GetHash()) || !rules.has_spread_dissent(unit) ||
        unit.GetActionCharges() <= 0 || !source.operations.unit.CanMove()) return false;
    if (preview) return true;
    const auto location = unit.operations.location;
    if (!location.IsValid()) return false;
    bool found = false;
    rules.lifetime.world.religions.map.IterateNeighbors(location.x, location.y, 1, [&](const auto* plot) {
        InspectTarget(unit, *plot, found);
    });
    if (!found && results)
        results->strings[failures].push_back("LOC_UNITCOMMAND_SPREAD_DISSENT_FAILURE_REQUIRES_ENEMY_CITY");
    return found;
}

// Linux XP2 RVA 0x2d90f60
void SpreadDissent::Start(cmd::Actor& source, const cmd::Command& command) {
    auto& unit = source.unit;
    auto& manager = source.operations;
    auto& world = rules.lifetime.world;
    const auto location = unit.operations.location;
    if (!location.IsValid()) return;
    const auto* plot = world.religions.map.GetPlot(location);
    if (!plot) return;
    const auto key = world.plots.at(plot->index).purchased;
    if (!key || key->owner == -1 || key->id == UINT32_MAX) return;
    const auto owner = world.players.find(key->owner);
    if (owner == world.players.end()) return;
    const auto found = owner->second.cities.find(key->id);
    if (found == owner->second.cities.end()) return;
    const auto damage = manager.unit.modifiers.GetDirectLoyaltyDamage();
    if (!damage) return;
    if (!world.identities) throw std::invalid_argument("Spread Dissent requires the city identity context");
    auto& city = found->second;
    city.identity.ChangeLoyalty(*world.identities, whole(negate(damage)));
    manager.Send({ops::EventType(0x45b517d6), 0, negate(damage), {}, city.view.location});
    manager.Send({ops::EventType::activity, 0, 0x3f4e561a});
    manager.Send({ops::EventType::started, GetHash(), 0});
    ChangeActionCharges(unit, -1, manager.effects);
    if (unit.GetActionCharges() > 0) {
        if (!manager.formation || !manager.unit.formation)
            throw std::invalid_argument("Spread Dissent requires the acting unit's formation");
        manager.formation->CompleteMovement();
        world.grants.players.at(unit.owner).movement.FinishFormationMoves(
            *manager.unit.formation, world.grants.reports);
    } else {
        manager.Send({ops::EventType(0xc1300ee7), 0, 0});
        const auto relic = unit.religion.IsRelicUponDeath();
        if (relic != -1) rules.relics(unit.owner).CreateRelic(unit.operations.location, Hash(relic));
        world.DelayedDestroy(&unit);
    }
    BaseHandler::Start(source, command);
}

} // namespace c6::religious_actions

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::CondemnHeretic
// XP2 pending 0x2d7f970
c6::religious_actions::CondemnHeretic::~CondemnHeretic() {
    /* XP2 assembly
    0x2d7f970: push   rbx
    0x2d7f971: mov    rbx,rdi
    0x2d7f974: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d7f979: mov    rdi,rbx
    0x2d7f97c: pop    rbx
    0x2d7f97d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d7f970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::SpreadDissent
// XP2 pending 0x2d914e0
c6::religious_actions::SpreadDissent::~SpreadDissent() {
    /* XP2 assembly
    0x2d914e0: push   rbx
    0x2d914e1: mov    rbx,rdi
    0x2d914e4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d914e9: mov    rdi,rbx
    0x2d914ec: pop    rbx
    0x2d914ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d914e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::XP2::CondemnHeretic
// XP2 pending 0x2d930e0
c6::religious_actions::XP2CondemnHeretic::~XP2CondemnHeretic() {
    /* XP2 assembly
    0x2d930e0: push   rbx
    0x2d930e1: mov    rbx,rdi
    0x2d930e4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d930e9: mov    rdi,rbx
    0x2d930ec: pop    rbx
    0x2d930ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d930e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ReligiousHeal
// XP2 pending 0x2da8ab0
c6::religious_actions::ReligiousHeal::~ReligiousHeal() {
    /* XP2 assembly
    0x2da8ab0: push   rbx
    0x2da8ab1: mov    rbx,rdi
    0x2da8ab4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da8ab9: mov    rdi,rbx
    0x2da8abc: pop    rbx
    0x2da8abd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2da8ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAnyoneCondemnsFavor
// XP2 pending 0x2437430
c6::religious_actions::AdjustAnyoneCondemnsFavor::~AdjustAnyoneCondemnsFavor() {
    /* XP2 assembly
    0x2437430: push   rbx
    0x2437431: mov    rbx,rdi
    0x2437434: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437439: mov    rdi,rbx
    0x243743c: pop    rbx
    0x243743d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437430";
}
// XP2 pending 0x25e5430
c6::religious_actions::AdjustAnyoneCondemnsFavor::AdjustAnyoneCondemnsFavor() {
    /* XP2 assembly
    0x25e5430: push   rbx
    0x25e5431: mov    rbx,rdi
    0x25e5434: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25e5439: mov    rax,QWORD PTR [rip+0x153b0d0]        # 3b20510 <vtable for GameEffects::Effects::AdjustAnyoneCondemnsFavor+0xc83d8>
    0x25e5440: add    rax,0x10
    0x25e5444: mov    QWORD PTR [rbx],rax
    0x25e5447: pop    rbx
    0x25e5448: ret
    */
    throw "TODO: reconstruct 0x25e5430";
}
// XP2 pending 0x23cd9a0
const char * c6::religious_actions::AdjustAnyoneCondemnsFavor::GetTypeName() {
    /* XP2 assembly
    0x23cd9a0: lea    rax,[rip+0xad4712]        # 2ea20b9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc989>
    0x23cd9a7: ret
    */
    throw "TODO: reconstruct 0x23cd9a0";
}
// XP2 pending 0x23cd9b0
void c6::religious_actions::AdjustAnyoneCondemnsFavor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cd9b0: ret
    */
    throw "TODO: reconstruct 0x23cd9b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligionIgnoreCombat
// XP2 pending 0x2435b90
c6::religious_actions::AdjustCityReligionIgnoreCombat::~AdjustCityReligionIgnoreCombat() {
    /* XP2 assembly
    0x2435b90: push   rbx
    0x2435b91: mov    rbx,rdi
    0x2435b94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435b99: mov    rdi,rbx
    0x2435b9c: pop    rbx
    0x2435b9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435b90";
}
// XP2 pending 0x257c2d0
c6::religious_actions::AdjustCityReligionIgnoreCombat::AdjustCityReligionIgnoreCombat() {
    /* XP2 assembly
    0x257c2d0: push   rbx
    0x257c2d1: mov    rbx,rdi
    0x257c2d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257c2d9: mov    rax,QWORD PTR [rip+0x15a27c8]        # 3b1eaa8 <vtable for GameEffects::Effects::AdjustCityReligionIgnoreCombat+0xcdcb0>
    0x257c2e0: add    rax,0x10
    0x257c2e4: mov    QWORD PTR [rbx],rax
    0x257c2e7: pop    rbx
    0x257c2e8: ret
    */
    throw "TODO: reconstruct 0x257c2d0";
}
// XP2 pending 0x23a3560
const char * c6::religious_actions::AdjustCityReligionIgnoreCombat::GetTypeName() {
    /* XP2 assembly
    0x23a3560: lea    rax,[rip+0xafa9e1]        # 2e9df48 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8818>
    0x23a3567: ret
    */
    throw "TODO: reconstruct 0x23a3560";
}
// XP2 pending 0x23a3570
void c6::religious_actions::AdjustCityReligionIgnoreCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3570: ret
    */
    throw "TODO: reconstruct 0x23a3570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligiousCombatBonus
// XP2 pending 0x2435bf0
c6::religious_actions::AdjustCityReligiousCombatBonus::~AdjustCityReligiousCombatBonus() {
    /* XP2 assembly
    0x2435bf0: push   rbx
    0x2435bf1: mov    rbx,rdi
    0x2435bf4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435bf9: mov    rdi,rbx
    0x2435bfc: pop    rbx
    0x2435bfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435bf0";
}
// XP2 pending 0x257d2f0
c6::religious_actions::AdjustCityReligiousCombatBonus::AdjustCityReligiousCombatBonus() {
    /* XP2 assembly
    0x257d2f0: push   rbx
    0x257d2f1: mov    rbx,rdi
    0x257d2f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257d2f9: mov    rax,QWORD PTR [rip+0x1589a90]        # 3b06d90 <vtable for GameEffects::Effects::AdjustCityReligiousCombatBonus+0xb5db8>
    0x257d300: add    rax,0x10
    0x257d304: mov    QWORD PTR [rbx],rax
    0x257d307: pop    rbx
    0x257d308: ret
    */
    throw "TODO: reconstruct 0x257d2f0";
}
// XP2 pending 0x23a37e0
const char * c6::religious_actions::AdjustCityReligiousCombatBonus::GetTypeName() {
    /* XP2 assembly
    0x23a37e0: lea    rax,[rip+0xafa7b7]        # 2e9df9e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x886e>
    0x23a37e7: ret
    */
    throw "TODO: reconstruct 0x23a37e0";
}
// XP2 pending 0x23a37f0
void c6::religious_actions::AdjustCityReligiousCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a37f0: ret
    */
    throw "TODO: reconstruct 0x23a37f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCondemnProhibited
// XP2 pending 0x2437810
c6::religious_actions::AdjustCondemnProhibited::~AdjustCondemnProhibited() {
    /* XP2 assembly
    0x2437810: push   rbx
    0x2437811: mov    rbx,rdi
    0x2437814: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437819: mov    rdi,rbx
    0x243781c: pop    rbx
    0x243781d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437810";
}
// XP2 pending 0x25efaa0
c6::religious_actions::AdjustCondemnProhibited::AdjustCondemnProhibited() {
    /* XP2 assembly
    0x25efaa0: push   rbx
    0x25efaa1: mov    rbx,rdi
    0x25efaa4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25efaa9: mov    rax,QWORD PTR [rip+0x152c458]        # 3b1bf08 <vtable for GameEffects::Effects::AdjustCondemnProhibited+0xc2a90>
    0x25efab0: add    rax,0x10
    0x25efab4: mov    QWORD PTR [rbx],rax
    0x25efab7: pop    rbx
    0x25efab8: ret
    */
    throw "TODO: reconstruct 0x25efaa0";
}
// XP2 pending 0x23cfa80
const char * c6::religious_actions::AdjustCondemnProhibited::GetTypeName() {
    /* XP2 assembly
    0x23cfa80: lea    rax,[rip+0xad2add]        # 2ea2564 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce34>
    0x23cfa87: ret
    */
    throw "TODO: reconstruct 0x23cfa80";
}
// XP2 pending 0x23cfa90
void c6::religious_actions::AdjustCondemnProhibited::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cfa90: ret
    */
    throw "TODO: reconstruct 0x23cfa90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligiousCombatLoss
// XP2 pending 0x24328e0
c6::religious_actions::AdjustReligiousCombatLoss::~AdjustReligiousCombatLoss() {
    /* XP2 assembly
    0x24328e0: push   rbx
    0x24328e1: mov    rbx,rdi
    0x24328e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24328e9: mov    rdi,rbx
    0x24328ec: pop    rbx
    0x24328ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24328e0";
}
// XP2 pending 0x24a99a0
c6::religious_actions::AdjustReligiousCombatLoss::AdjustReligiousCombatLoss() {
    /* XP2 assembly
    0x24a99a0: push   rbx
    0x24a99a1: mov    rbx,rdi
    0x24a99a4: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x24a99a9: mov    rax,QWORD PTR [rip+0x16638c0]        # 3b0d270 <vtable for GameEffects::Effects::AdjustReligiousCombatLoss+0xcc2a8>
    0x24a99b0: add    rax,0x10
    0x24a99b4: mov    QWORD PTR [rbx],rax
    0x24a99b7: pop    rbx
    0x24a99b8: ret
    */
    throw "TODO: reconstruct 0x24a99a0";
}
// XP2 pending 0x2353980
const char * c6::religious_actions::AdjustReligiousCombatLoss::GetTypeName() {
    /* XP2 assembly
    0x2353980: lea    rax,[rip+0xb44e5e]        # 2e987e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x30b5>
    0x2353987: ret
    */
    throw "TODO: reconstruct 0x2353980";
}
// XP2 pending 0x2353990
void c6::religious_actions::AdjustReligiousCombatLoss::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353990: ret
    */
    throw "TODO: reconstruct 0x2353990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDirectLoyaltyDamage
// XP2 pending 0x2436520
c6::religious_actions::AdjustUnitDirectLoyaltyDamage::~AdjustUnitDirectLoyaltyDamage() {
    /* XP2 assembly
    0x2436520: push   rbx
    0x2436521: mov    rbx,rdi
    0x2436524: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436529: mov    rdi,rbx
    0x243652c: pop    rbx
    0x243652d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436520";
}
// XP2 pending 0x2594880
c6::religious_actions::AdjustUnitDirectLoyaltyDamage::AdjustUnitDirectLoyaltyDamage() {
    /* XP2 assembly
    0x2594880: push   rbx
    0x2594881: mov    rbx,rdi
    0x2594884: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2594889: mov    rax,QWORD PTR [rip+0x157f4b0]        # 3b13d40 <vtable for GameEffects::Effects::AdjustUnitDirectLoyaltyDamage+0xc0238>
    0x2594890: add    rax,0x10
    0x2594894: mov    QWORD PTR [rbx],rax
    0x2594897: pop    rbx
    0x2594898: ret
    */
    throw "TODO: reconstruct 0x2594880";
}
// XP2 pending 0x23a9350
const char * c6::religious_actions::AdjustUnitDirectLoyaltyDamage::GetTypeName() {
    /* XP2 assembly
    0x23a9350: lea    rax,[rip+0xa69e4f]        # 2e131a6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16f6>
    0x23a9357: ret
    */
    throw "TODO: reconstruct 0x23a9350";
}
// XP2 pending 0x23a9360
void c6::religious_actions::AdjustUnitDirectLoyaltyDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9360: ret
    */
    throw "TODO: reconstruct 0x23a9360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType
// XP2 pending 0x24386c0
c6::religious_actions::AdjustUnitsReligiousStrengthByReligionType::~AdjustUnitsReligiousStrengthByReligionType() {
    /* XP2 assembly
    0x24386c0: push   rbx
    0x24386c1: mov    rbx,rdi
    0x24386c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24386c9: mov    rdi,rbx
    0x24386cc: pop    rbx
    0x24386cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24386c0";
}
// XP2 pending 0x2615900
c6::religious_actions::AdjustUnitsReligiousStrengthByReligionType::AdjustUnitsReligiousStrengthByReligionType() {
    /* XP2 assembly
    0x2615900: push   rbx
    0x2615901: mov    rbx,rdi
    0x2615904: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2615909: mov    rax,QWORD PTR [rip+0x1501858]        # 3b17168 <vtable for GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType+0xb96f0>
    0x2615910: add    rax,0x10
    0x2615914: mov    QWORD PTR [rbx],rax
    0x2615917: pop    rbx
    0x2615918: ret
    */
    throw "TODO: reconstruct 0x2615900";
}
// XP2 pending 0x23d8740
const char * c6::religious_actions::AdjustUnitsReligiousStrengthByReligionType::GetTypeName() {
    /* XP2 assembly
    0x23d8740: lea    rax,[rip+0xacb75e]        # 2ea3ea5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe775>
    0x23d8747: ret
    */
    throw "TODO: reconstruct 0x23d8740";
}
// XP2 pending 0x23d8750
void c6::religious_actions::AdjustUnitsReligiousStrengthByReligionType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8750: ret
    */
    throw "TODO: reconstruct 0x23d8750";
}
#endif // XP2 scaffold
