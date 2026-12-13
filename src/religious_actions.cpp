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
    throw "TODO: reconstruct 0x2d7f970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::SpreadDissent
// XP2 pending 0x2d914e0
c6::religious_actions::SpreadDissent::~SpreadDissent() {
    throw "TODO: reconstruct 0x2d914e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::XP2::CondemnHeretic
// XP2 pending 0x2d930e0
c6::religious_actions::XP2CondemnHeretic::~XP2CondemnHeretic() {
    throw "TODO: reconstruct 0x2d930e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ReligiousHeal
// XP2 pending 0x2da8ab0
c6::religious_actions::ReligiousHeal::~ReligiousHeal() {
    throw "TODO: reconstruct 0x2da8ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAnyoneCondemnsFavor
// XP2 pending 0x2437430
c6::religious_actions::AdjustAnyoneCondemnsFavor::~AdjustAnyoneCondemnsFavor() {
    throw "TODO: reconstruct 0x2437430";
}
// XP2 pending 0x25e5430
c6::religious_actions::AdjustAnyoneCondemnsFavor::AdjustAnyoneCondemnsFavor() {
    throw "TODO: reconstruct 0x25e5430";
}
// XP2 pending 0x23cd9a0
const char * c6::religious_actions::AdjustAnyoneCondemnsFavor::GetTypeName() {
    throw "TODO: reconstruct 0x23cd9a0";
}
// XP2 pending 0x23cd9b0
void c6::religious_actions::AdjustAnyoneCondemnsFavor::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cd9b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligionIgnoreCombat
// XP2 pending 0x2435b90
c6::religious_actions::AdjustCityReligionIgnoreCombat::~AdjustCityReligionIgnoreCombat() {
    throw "TODO: reconstruct 0x2435b90";
}
// XP2 pending 0x257c2d0
c6::religious_actions::AdjustCityReligionIgnoreCombat::AdjustCityReligionIgnoreCombat() {
    throw "TODO: reconstruct 0x257c2d0";
}
// XP2 pending 0x23a3560
const char * c6::religious_actions::AdjustCityReligionIgnoreCombat::GetTypeName() {
    throw "TODO: reconstruct 0x23a3560";
}
// XP2 pending 0x23a3570
void c6::religious_actions::AdjustCityReligionIgnoreCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a3570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligiousCombatBonus
// XP2 pending 0x2435bf0
c6::religious_actions::AdjustCityReligiousCombatBonus::~AdjustCityReligiousCombatBonus() {
    throw "TODO: reconstruct 0x2435bf0";
}
// XP2 pending 0x257d2f0
c6::religious_actions::AdjustCityReligiousCombatBonus::AdjustCityReligiousCombatBonus() {
    throw "TODO: reconstruct 0x257d2f0";
}
// XP2 pending 0x23a37e0
const char * c6::religious_actions::AdjustCityReligiousCombatBonus::GetTypeName() {
    throw "TODO: reconstruct 0x23a37e0";
}
// XP2 pending 0x23a37f0
void c6::religious_actions::AdjustCityReligiousCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a37f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCondemnProhibited
// XP2 pending 0x2437810
c6::religious_actions::AdjustCondemnProhibited::~AdjustCondemnProhibited() {
    throw "TODO: reconstruct 0x2437810";
}
// XP2 pending 0x25efaa0
c6::religious_actions::AdjustCondemnProhibited::AdjustCondemnProhibited() {
    throw "TODO: reconstruct 0x25efaa0";
}
// XP2 pending 0x23cfa80
const char * c6::religious_actions::AdjustCondemnProhibited::GetTypeName() {
    throw "TODO: reconstruct 0x23cfa80";
}
// XP2 pending 0x23cfa90
void c6::religious_actions::AdjustCondemnProhibited::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cfa90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligiousCombatLoss
// XP2 pending 0x24328e0
c6::religious_actions::AdjustReligiousCombatLoss::~AdjustReligiousCombatLoss() {
    throw "TODO: reconstruct 0x24328e0";
}
// XP2 pending 0x24a99a0
c6::religious_actions::AdjustReligiousCombatLoss::AdjustReligiousCombatLoss() {
    throw "TODO: reconstruct 0x24a99a0";
}
// XP2 pending 0x2353980
const char * c6::religious_actions::AdjustReligiousCombatLoss::GetTypeName() {
    throw "TODO: reconstruct 0x2353980";
}
// XP2 pending 0x2353990
void c6::religious_actions::AdjustReligiousCombatLoss::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2353990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDirectLoyaltyDamage
// XP2 pending 0x2436520
c6::religious_actions::AdjustUnitDirectLoyaltyDamage::~AdjustUnitDirectLoyaltyDamage() {
    throw "TODO: reconstruct 0x2436520";
}
// XP2 pending 0x2594880
c6::religious_actions::AdjustUnitDirectLoyaltyDamage::AdjustUnitDirectLoyaltyDamage() {
    throw "TODO: reconstruct 0x2594880";
}
// XP2 pending 0x23a9350
const char * c6::religious_actions::AdjustUnitDirectLoyaltyDamage::GetTypeName() {
    throw "TODO: reconstruct 0x23a9350";
}
// XP2 pending 0x23a9360
void c6::religious_actions::AdjustUnitDirectLoyaltyDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a9360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType
// XP2 pending 0x24386c0
c6::religious_actions::AdjustUnitsReligiousStrengthByReligionType::~AdjustUnitsReligiousStrengthByReligionType() {
    throw "TODO: reconstruct 0x24386c0";
}
// XP2 pending 0x2615900
c6::religious_actions::AdjustUnitsReligiousStrengthByReligionType::AdjustUnitsReligiousStrengthByReligionType() {
    throw "TODO: reconstruct 0x2615900";
}
// XP2 pending 0x23d8740
const char * c6::religious_actions::AdjustUnitsReligiousStrengthByReligionType::GetTypeName() {
    throw "TODO: reconstruct 0x23d8740";
}
// XP2 pending 0x23d8750
void c6::religious_actions::AdjustUnitsReligiousStrengthByReligionType::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d8750";
}
#endif // XP2 scaffold
