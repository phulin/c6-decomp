#include "GameCore/Unit/Operations/ReligiousActions.hpp"

#include "GameCore/Player/EventManager.hpp"

#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/City/Buildings/Relics.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::Game {

// Linux XP2 RVA 0x2a16cf0
ReligionData* Religion::EditReligion(Simulation::Religion::Id type) {
    for (auto& data : religions.Edit()) if (data.type == type) return &data;
    return nullptr;
}

// Linux XP2 RVA 0x2d930b0
bool ReligionData::IsAnyoneCondemns() const { return anyone_condemns_favor > 0; }

// Linux XP2 RVA 0x2d930d0
Simulation::Religion::Id ReligionData::GetAnyoneCondemnsFavor() const { return anyone_condemns_favor; }

// Linux XP2 RVA 0x242afd0
void ReligionData::ChangeAnyoneCondemnsFavor(Simulation::Religion::Id delta) {
    anyone_condemns_favor = Simulation::Religion::Id(std::uint32_t(anyone_condemns_favor) + delta);
}

// Linux XP2 RVA 0x2d930c0
bool ReligionData::IsCondemnProhibited() const { return condemn_prohibited; }

// Linux XP2 RVA 0x242b5e0
void ReligionData::SetCondemnProhibited(bool value) { condemn_prohibited = value; }

} // namespace GameCore::Game

namespace GameCore::Player {

// Linux XP2 RVA 0x2b62610
Simulation::Religion::Id Religion::GetCombatLoss() const { return combat_loss; }

// Linux XP2 RVA 0x2422270
void Religion::ChangeCombatLoss(Simulation::Religion::Id delta) { combat_loss = Simulation::Religion::Id(std::uint32_t(combat_loss) + delta); }

} // namespace GameCore::Player

namespace GameCore::City {

// Linux XP2 RVA 0x2428680
void Religion::ChangeReligiousCombatBonus(Simulation::Religion::Id delta) {
    religious_combat_bonus = Simulation::Religion::Id(std::uint32_t(religious_combat_bonus) + delta);
}

// Linux XP2 RVA 0x2be22e0
Simulation::Religion::Id Religion::GetReligiousCombatBonus() const { return religious_combat_bonus; }

} // namespace GameCore::City

namespace GameCore::Player {

// Linux XP2 RVA 0x242cfe0
void Religion::ChangeUnitsReligionStrengthByReligion(Simulation::Religion::Id index, Simulation::Religion::Id delta) {
    auto& value = strength_by_religion.at(index);
    value = Simulation::Religion::Id(std::uint32_t(value) + delta);
}

// The caller resolves the definition collection index for a nonempty religion.
// Linux XP2 RVA 0x2b61740
Simulation::Religion::Id Religion::GetUnitsReligionStrengthByReligion(Simulation::Religion::Id type, Simulation::Religion::Id index) const {
    return type == Simulation::Religion::none ? 0 : strength_by_religion.at(index);
}

} // namespace GameCore::Player

namespace GameCore::City {

// Linux XP2 RVA 0x2b62620
bool Religion::IsReligionIgnoreCombat() const { return ignore_combat; }

// Linux XP2 RVA 0x2428620
void Religion::SetReligionIgnoreCombat(bool value) { ignore_combat = value; }

} // namespace GameCore::City

namespace GameCore::Unit {

// Linux XP2 RVA 0x2d914c0
std::int32_t MovementModifiers::GetDirectLoyaltyDamage() const { return direct_loyalty_damage; }

// Linux XP2 RVA 0x2428f80
void MovementModifiers::ChangeDirectLoyaltyDamage(std::int32_t delta, std::int32_t maximum) {
    const auto sum = std::int32_t(std::uint32_t(direct_loyalty_damage) + delta);
    direct_loyalty_damage = sum < 0 ? 0 : std::min(sum, maximum);
}

} // namespace GameCore::Unit

namespace Simulation::ReligiousActions {
namespace {

Id negate(Id value) { return Id(0u - Hash(value)); }
Id whole(Id value) { return Id(Hash(value) << 8); }

GameCore::Game::ReligionData* subject(GameCore::Game::Religion& game, Id type) {
    return type == -1 || type == 0 ? nullptr : game.EditReligion(type);
}

Simulation::Movement::Unit& moving(const Rules& rules, const GameCore::Unit::Instance& unit) {
    return rules.lifetime.world.grants.players.at(unit.owner).movement.units.at(unit.id);
}

GameCore::Unit::Instance& actor(const Rules& rules, const GameCore::Unit::Operations::Manager& manager) {
    auto* unit = rules.lifetime.EditUnit({std::int16_t(manager.context.owner), 1, manager.context.unit_id});
    if (!unit || &unit->operations != &manager.operations || &moving(rules, *unit) != &manager.unit)
        throw std::invalid_argument("religious action requires live unit and queue");
    return *unit;
}

void finish(const Rules& rules, const GameCore::Unit::Instance& unit) {
    auto& grants = rules.lifetime.world.grants;
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
}

void report_location(const Rules& rules, GameCore::Unit::Operations::Manager& manager) {
    const auto location = manager.operations.location;
    if (rules.observer_can_see && rules.observer_can_see(manager.context.owner))
        manager.Send({ops::EventType(0xb6b48d9c), 0, location.x, location.y});
}

void report_heal(const Rules& rules, ops::Effects& effects, const GameCore::Unit::Instance& unit, Hash subtype) {
    const bool visible = rules.local_visibility && rules.local_visibility(unit.operations.location);
    effects.Send(unit.owner, unit.id, {ops::EventType(0x981a9186), subtype, visible});
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cd9c0
bool AdjustAnyoneCondemnsFavor::Initialize(std::optional<Simulation::ReligiousActions::Id> amount_q8, Simulation::ReligiousActions::Id religion) {
    amount = amount_q8.value_or(256) >> 8;
    type = religion;
    return true;
}

// Linux XP2 RVA 0x23cda80
bool AdjustAnyoneCondemnsFavor::Apply(GameCore::Game::Religion& game) const {
    auto* data = Simulation::ReligiousActions::subject(game, type);
    if (!data) return false;
    data->ChangeAnyoneCondemnsFavor(amount);
    return true;
}

// Linux XP2 RVA 0x23cdac0
bool AdjustAnyoneCondemnsFavor::Remove(GameCore::Game::Religion& game) const {
    auto* data = Simulation::ReligiousActions::subject(game, type);
    if (!data) return false;
    data->ChangeAnyoneCondemnsFavor(Simulation::ReligiousActions::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cfaa0
bool AdjustCondemnProhibited::Initialize(std::optional<Simulation::ReligiousActions::Id> prohibited_q8, Simulation::ReligiousActions::Id religion) {
    prohibited = (prohibited_q8.value_or(256) >> 8) != 0;
    type = religion;
    return true;
}

// Linux XP2 RVA 0x23cfb60
bool AdjustCondemnProhibited::Apply(GameCore::Game::Religion& game) const {
    auto* data = Simulation::ReligiousActions::subject(game, type);
    if (!data) return false;
    data->SetCondemnProhibited(prohibited);
    return true;
}

// Linux XP2 RVA 0x23cfba0
bool AdjustCondemnProhibited::Remove(GameCore::Game::Religion& game) const {
    auto* data = Simulation::ReligiousActions::subject(game, type);
    if (!data) return false;
    data->SetCondemnProhibited(!prohibited);
    return true;
}

// Linux XP2 RVA 0x23539a0
bool AdjustReligiousCombatLoss::Initialize(std::optional<Simulation::ReligiousActions::Id> reduction_q8) {
    reduction = reduction_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2353a20
bool AdjustReligiousCombatLoss::Apply(GameCore::Player::Religion& founder) const {
    founder.ChangeCombatLoss(Simulation::ReligiousActions::negate(reduction));
    return true;
}

// Linux XP2 RVA 0x2353a60
bool AdjustReligiousCombatLoss::Remove(GameCore::Player::Religion& founder) const {
    founder.ChangeCombatLoss(reduction);
    return true;
}

// Linux XP2 RVA 0x2353aa0
bool AdjustReligiousCombatLoss::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a3800
bool AdjustCityReligiousCombatBonus::Initialize(std::optional<Simulation::ReligiousActions::Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a3880
bool AdjustCityReligiousCombatBonus::Apply(GameCore::City::Religion& city) const {
    city.ChangeReligiousCombatBonus(amount);
    return true;
}

// Linux XP2 RVA 0x23a38a0
bool AdjustCityReligiousCombatBonus::Remove(GameCore::City::Religion& city) const {
    city.ChangeReligiousCombatBonus(Simulation::ReligiousActions::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d8760
bool AdjustUnitsReligiousStrengthByRelionType::Initialize(std::optional<Simulation::ReligiousActions::Id> amount_q8, Simulation::ReligiousActions::Id religion_index) {
    amount = amount_q8.value_or(0) >> 8;
    index = religion_index;
    return true;
}

// Both native effects return zero after changing the indexed strength.
// Linux XP2 RVA 0x23d8820
bool AdjustUnitsReligiousStrengthByRelionType::Apply(GameCore::Player::Religion& player) const {
    player.ChangeUnitsReligionStrengthByReligion(index, amount);
    return false;
}

// Linux XP2 RVA 0x23d8840
bool AdjustUnitsReligiousStrengthByRelionType::Remove(GameCore::Player::Religion& player) const {
    player.ChangeUnitsReligionStrengthByReligion(index, Simulation::ReligiousActions::negate(amount));
    return false;
}

// Linux XP2 RVA 0x23a3580
bool AdjustCityReligionIgnoreCombat::Initialize(std::optional<bool> enabled) {
    enable = enabled.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a35e0
bool AdjustCityReligionIgnoreCombat::Apply(GameCore::City::Religion& city) const {
    city.SetReligionIgnoreCombat(enable);
    return true;
}

// Linux XP2 RVA 0x23a3600
bool AdjustCityReligionIgnoreCombat::Remove(GameCore::City::Religion& city) const {
    city.SetReligionIgnoreCombat(!enable);
    return true;
}

// Linux XP2 RVA 0x23a9370
bool AdjustUnitDirectLoyaltyDamage::Initialize(std::optional<Simulation::ReligiousActions::Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a93f0
bool AdjustUnitDirectLoyaltyDamage::Apply(Simulation::Movement::Unit& unit, Simulation::ReligiousActions::Id maximum) const {
    unit.modifiers.ChangeDirectLoyaltyDamage(amount, maximum);
    return true;
}

// Linux XP2 RVA 0x23a9410
bool AdjustUnitDirectLoyaltyDamage::Remove(Simulation::Movement::Unit& unit, Simulation::ReligiousActions::Id maximum) const {
    unit.modifiers.ChangeDirectLoyaltyDamage(Simulation::ReligiousActions::negate(amount), maximum);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::ReligiousActions {

// Linux XP2 RVA 0x2b5efd0
void Rules::SpreadReligiousPressure(Id winner, Id loser, PlotCoord origin, Id responsible,
                                    Id gain, Id loss_q8, Id radius) const {
    const auto& game = lifetime.world.religions;
    const auto& map = game.map;
    const GameCore::Player::Religion* owner = nullptr;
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

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da8340
ReligiousHeal::ReligiousHeal(Simulation::ReligiousActions::Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2da8a80
Simulation::ReligiousActions::Hash ReligiousHeal::GetOperationHash() { return 0xb2bdb074; }

// Linux XP2 RVA 0x2da8310
Simulation::ReligiousActions::Id ReligiousHeal::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da8790
Simulation::SkipTurn::Request ReligiousHeal::MakeRequest(const Simulation::SkipTurn::Context& context) {
    return {{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2da82d0
std::unique_ptr<ReligiousHeal> ReligiousHeal::Create(Simulation::ReligiousActions::Rules& rules) {
    return std::make_unique<ReligiousHeal>(rules);
}

// Linux XP2 RVA 0x2da82a0
bool ReligiousHeal::Register(Simulation::UnitOperations::Registry& registry, Simulation::ReligiousActions::Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2da87b0
std::vector<GameCore::Player::ComponentID> ReligiousHeal::GetHealTargets(const Manager& manager) const {
    const auto& unit = Simulation::ReligiousActions::actor(rules, manager);
    const auto& world = rules.lifetime.world;
    const auto type = GameCore::Unit::Religion::GetReligionType(manager.unit);
    std::vector<GameCore::Player::ComponentID> result;
    const auto scan = [&](Simulation::PlotCoord location) {
        for (const auto key : world.grants.occupants.GetUnits(location, unit.layer)) {
            const auto* target = rules.lifetime.EditUnit(key);
            if (!target) continue;
            const auto& state = Simulation::ReligiousActions::moving(rules, *target);
            if (GameCore::Unit::Religion::GetReligiousStrength(state) > 0 &&
                GameCore::Unit::Religion::GetReligionType(state) == type && target->health.damage > 0)
                result.push_back(key);
        }
    };
    scan(unit.operations.location);
    for (Simulation::ReligiousActions::Id direction = 0; direction < 6; ++direction) {
        const auto* plot = world.religions.map.GetAdjacentPlot(unit.operations.location, direction);
        if (plot) scan(plot->location);
    }
    return result;
}

// Linux XP2 RVA 0x2da8370
bool ReligiousHeal::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&,
                              std::optional<Simulation::PlotCoord>, bool preview) const {
    return Simulation::ReligiousActions::actor(rules, manager).religion.GetReligiousHealCharges() > 0 && manager.unit.CanMove() &&
           (preview || !GetHealTargets(manager).empty());
}

// Linux XP2 RVA 0x2da8400
void ReligiousHeal::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    auto& unit = Simulation::ReligiousActions::actor(rules, manager);
    Simulation::ReligiousActions::report_location(rules, manager);
    Simulation::ReligiousActions::report_heal(rules, manager.effects, unit, 0xfc565fbe);
    const auto targets = GetHealTargets(manager);
    const auto delta = Simulation::ReligiousActions::negate(rules.heal_amount);
    if (!targets.empty()) {
        for (const auto key : targets) {
            auto* target = rules.lifetime.EditUnit(key);
            if (!target) continue;
            target->health.ChangeDamage(delta, rules.health);
            Simulation::ReligiousActions::report_heal(rules, manager.effects, *target, 0x8cda1c06);
        }
        unit.religion.ChangeReligiousHealCharges(-1, manager.effects);
        rules.lifetime.world.grants.game.GetSignals().unit_religious_heal.Emit(&unit, Simulation::ReligiousActions::Id(targets.size()));
        if (unit.religion.GetReligiousHealCharges() > 0) Simulation::ReligiousActions::finish(rules, unit);
        else {
            manager.Send({Simulation::SkipTurn::EventType(0xc1300ee7), 0, 0});
            rules.lifetime.world.DelayedDestroy(&unit);
        }
    }
    data.action = !targets.empty();
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7f1f0
CondemnHeretic::CondemnHeretic(Simulation::ReligiousActions::Rules& rules) : BaseHandler(Simulation::ReligiousActions::condemn), rules(rules) {}

// Linux XP2 RVA 0x2d7f1b0
std::unique_ptr<CondemnHeretic> CondemnHeretic::Create(Simulation::ReligiousActions::Rules& rules) {
    return std::make_unique<CondemnHeretic>(rules);
}

// Linux XP2 RVA 0x2d7f130
void CondemnHeretic::Register(Simulation::ReligiousActions::Rules& rules) { rules.commands.Register(Create(rules)); }

// Linux XP2 RVA 0x2d7f910
Request CondemnHeretic::MakeRequest(const GameCore::XP2::Unit::Commands::Manager& manager) {
    Request request;
    request.runtime_id = manager.GetHandlerIDFromHash(Simulation::ReligiousActions::condemn);
    return request;
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d92860
CondemnHeretic::CondemnHeretic(Simulation::ReligiousActions::Rules& rules) : GameCore::Unit::Commands::CondemnHeretic(rules) {}

// Linux XP2 RVA 0x2d927f0
std::unique_ptr<CondemnHeretic> CondemnHeretic::Create(Simulation::ReligiousActions::Rules& rules) {
    return std::make_unique<CondemnHeretic>(rules);
}

// Linux XP2 RVA 0x2d92770
void CondemnHeretic::Register(Simulation::ReligiousActions::Rules& rules) { rules.commands.Register(Create(rules)); }

} // namespace GameCore::Unit::Commands::XP2

namespace GameCore::Unit::Commands {

bool CondemnHeretic::CheckTargets(const Simulation::UnitCommands::Actor& source, bool preview, Simulation::UnitCommands::Values* results,
                                  bool expansion) const {
    const auto& unit = source.unit;
    const auto& state = source.operations.unit;
    if (unit.operations.IsDelayedDeath() ||
        (source.operations.context.unit_human && state.activity != Simulation::SkipTurn::awake) ||
        !state.CanMove() || !Simulation::Fortify::IsCombat(state) || state.domain == 1 ||
        (state.embarked && !(expansion && state.fight_while_embarked))) return false;
    const auto& world = rules.lifetime.world;
    const auto* plot = world.religions.map.GetPlot(unit.operations.location);
    if (!plot) return false;
    const auto& targets = world.grants.occupants.GetUnits(plot->location, 3);
    if (std::ranges::none_of(targets, [&](GameCore::Player::ComponentID key) { return key.owner != unit.owner; })) return false;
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
        const auto type = GameCore::Unit::Religion::GetReligionType(Simulation::ReligiousActions::moving(rules, *target));
        const auto* data = expansion && type != -1 ? world.religions.GetReligion(type) : nullptr;
        if (type == player.GetReligionTypeCreated(world.religions)) same = true;
        else if (data && data->IsAnyoneCondemns()) eligible = true;
        else if (data && data->IsCondemnProhibited()) banned = true;
        else if (!expansion || rules.lifetime.at_war(unit.owner, target->owner)) eligible = true;
        else peace = true;
    }
    if (!eligible && results) {
        if (banned) results->strings[Simulation::ReligiousActions::failures].push_back("LOC_UNITCOMMAND_CONDEMN_HERETIC_BANNED_WORLD_CONGRESS");
        if (peace) results->strings[Simulation::ReligiousActions::failures].push_back("LOC_UNITCOMMAND_CONDEMN_HERETIC_REQUIRES_WAR_DECLARATION");
        if (same) results->strings[Simulation::ReligiousActions::failures].push_back("LOC_UNITCOMMAND_CONDEMN_HERETIC_STARTED_THIS_RELIGION");
    }
    return eligible;
}

// Linux XP2 RVA 0x2d7f210
bool CondemnHeretic::CanStart(const Simulation::UnitCommands::Actor& source, const Command&, bool preview,
                              Simulation::UnitCommands::Values* results) {
    return CheckTargets(source, preview, results, false);
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d92880
bool CondemnHeretic::CanStart(const Simulation::UnitCommands::Actor& source, const GameCore::Unit::Commands::Command&, bool preview,
                                 Simulation::UnitCommands::Values* results) {
    return CheckTargets(source, preview, results, true);
}

} // namespace GameCore::Unit::Commands::XP2

namespace GameCore::Unit::Commands {

void CondemnHeretic::Execute(Simulation::UnitCommands::Actor& source, const Command& command, bool expansion) {
    const auto& unit = source.unit;
    auto& world = rules.lifetime.world;
    const auto* plot = world.religions.map.GetPlot(unit.operations.location);
    if (!plot) return;
    Simulation::ReligiousActions::report_location(rules, source.operations);
    const auto& player = world.grants.players.at(unit.owner).religion;
    const auto& layer = world.grants.occupants.GetUnits(plot->location, 3);
    // Both loops cache end before Kill. Erase shifts the live prefix left
    // (0x2a4f060) and leaves the old tail untouched (0x243c170).
    std::vector<GameCore::Player::ComponentID> slots(layer.begin(), layer.end());
    for (const auto key : slots) {
        auto* target = rules.lifetime.EditUnit(key);
        if (!target || target->owner == unit.owner) continue;
        if (!expansion && !rules.lifetime.at_war(unit.owner, target->owner)) continue;
        const auto type = GameCore::Unit::Religion::GetReligionType(Simulation::ReligiousActions::moving(rules, *target));
        const auto* data = expansion && type != -1 ? world.religions.GetReligion(type) : nullptr;
        // The XP2 Start loop requires an existing religion but does not repeat the prohibition check.
        if (expansion && (!data || (!data->IsAnyoneCondemns() &&
                                    !rules.lifetime.at_war(unit.owner, target->owner)))) continue;
        if (type == player.GetReligionTypeCreated(world.religions)) continue;
        rules.lifetime.Kill(target, true, unit.owner);
        if (rules.notify) rules.notify({key, Simulation::UnitLifetime::GetComponentID(unit), unit.operations.location});
        rules.ApplyReligiousCombatImpact(-1, GameCore::Unit::Religion::GetReligionType(Simulation::ReligiousActions::moving(rules, *target)),
                                         unit.operations.location, unit.owner, true);
        if (expansion) {
            const auto* current = world.religions.GetReligion(type);
            if (current && current->IsAnyoneCondemns())
                rules.congress(unit.owner).ChangeDiplomaticFavor(current->GetAnyoneCondemnsFavor(), 1);
        }
        const auto& live = world.grants.occupants.GetUnits(plot->location, 3);
        if (live.empty()) break;
        std::copy_n(live.begin(), std::min<std::size_t>(live.size(), slots.size()), slots.begin());
    }
    Simulation::ReligiousActions::finish(rules, unit);
    BaseHandler::Start(source, command);
}

// Linux XP2 RVA 0x2d7f530
void CondemnHeretic::Start(Simulation::UnitCommands::Actor& source, const Command& command) {
    Execute(source, command, false);
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d92c70
void CondemnHeretic::Start(Simulation::UnitCommands::Actor& source, const GameCore::Unit::Commands::Command& command) {
    Execute(source, command, true);
}

} // namespace GameCore::Unit::Commands::XP2

namespace Simulation::ReligiousActions {

// Linux XP2 RVA 0x2c28c00
void ChangeActionCharges(GameCore::Unit::Instance& unit, Id delta, ops::Effects& effects) {
    const auto previous = unit.GetActionCharges();
    unit.action_charges = std::max(0, Id(Hash(previous) + delta));
    if (delta) effects.Send(unit.owner, unit.id, {ops::EventType(0xb2176dc4), 0, unit.action_charges, previous});
}

}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d90d90
SpreadDissent::SpreadDissent(Simulation::ReligiousActions::Rules& rules) : BaseHandler(Simulation::ReligiousActions::dissent), rules(rules) {}

// Linux XP2 RVA 0x2d90d30
std::unique_ptr<SpreadDissent> SpreadDissent::Create(Simulation::ReligiousActions::Rules& rules) {
    return std::make_unique<SpreadDissent>(rules);
}

// Linux XP2 RVA 0x2d90cb0
void SpreadDissent::Register(Simulation::ReligiousActions::Rules& rules) { rules.commands.Register(Create(rules)); }

// Linux XP2 RVA 0x2d90d70
Simulation::ReligiousActions::Id SpreadDissent::GetCommandType(const GameCore::XP2::Unit::Commands::Manager& manager) {
    return manager.GetHandlerIDFromHash(Simulation::ReligiousActions::dissent);
}

// Linux XP2 RVA 0x2d914d0
Simulation::ReligiousActions::Location& SpreadDissent::EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return dynamic_cast<Simulation::ReligiousActions::Location&>(*parameters);
}

// Linux XP2 RVA 0x2d91300
std::shared_ptr<Simulation::UnitCommands::Parameters> SpreadDissent::MakeParameters() const {
    return std::make_shared<Simulation::ReligiousActions::Location>();
}

// Linux XP2 RVA 0x2d91270
bool SpreadDissent::MakeRequests(const GameCore::XP2::Unit::Commands::Manager& manager, Simulation::PlotCoord location, Request& request) {
    request.runtime_id = GetCommandType(manager);
    if (!manager.MakeParameters(request) || !request.parameters) return false;
    EditParameters(request.parameters).SetAsLocation(location);
    return true;
}

// Linux XP2 RVA 0x2d91460
void SpreadDissent::InspectTarget(const GameCore::Unit::Instance& unit, const GameCore::Map::IInstance::Plot& plot, bool& found) const {
    const auto& world = rules.lifetime.world;
    const auto& tile = world.plots.at(plot.index);
    if (tile.district != -1 && tile.district == world.center_district && tile.owner != unit.owner)
        found = true;
}

// Linux XP2 RVA 0x2d90db0
bool SpreadDissent::CanStart(const Simulation::UnitCommands::Actor& source, const Command&, bool preview, Simulation::UnitCommands::Values* results) {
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
        results->strings[Simulation::ReligiousActions::failures].push_back("LOC_UNITCOMMAND_SPREAD_DISSENT_FAILURE_REQUIRES_ENEMY_CITY");
    return found;
}

// Linux XP2 RVA 0x2d90f60
void SpreadDissent::Start(Simulation::UnitCommands::Actor& source, const Command& command) {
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
    city.identity.ChangeLoyalty(*world.identities, Simulation::ReligiousActions::whole(Simulation::ReligiousActions::negate(damage)));
    manager.Send({Simulation::SkipTurn::EventType(0x45b517d6), 0, Simulation::ReligiousActions::negate(damage), {}, city.view.location});
    manager.Send({Simulation::SkipTurn::EventType::activity, 0, 0x3f4e561a});
    manager.Send({Simulation::SkipTurn::EventType::started, GetHash(), 0});
    Simulation::ReligiousActions::ChangeActionCharges(unit, -1, manager.effects);
    if (unit.GetActionCharges() > 0) {
        if (!manager.formation || !manager.unit.formation)
            throw std::invalid_argument("Spread Dissent requires the acting unit's formation");
        manager.formation->CompleteMovement();
        world.grants.players.at(unit.owner).movement.FinishFormationMoves(
            *manager.unit.formation, world.grants.reports);
    } else {
        manager.Send({Simulation::SkipTurn::EventType(0xc1300ee7), 0, 0});
        const auto relic = unit.religion.IsRelicUponDeath();
        if (relic != -1) rules.relics(unit.owner).CreateRelic(unit.operations.location, Simulation::ReligiousActions::Hash(relic));
        world.DelayedDestroy(&unit);
    }
    BaseHandler::Start(source, command);
}

// Linux XP2 RVA 0x2d7f970
CondemnHeretic::~CondemnHeretic() = default;

// Linux XP2 RVA 0x2d914e0
SpreadDissent::~SpreadDissent() = default;

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d930e0
CondemnHeretic::~CondemnHeretic() = default;

} // namespace GameCore::Unit::Commands::XP2

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da8ab0
ReligiousHeal::~ReligiousHeal() = default;

} // namespace GameCore::Unit::Operations

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cd9a0
const char* AdjustAnyoneCondemnsFavor::GetTypeName() { return "EFFECT_ADJUST_RELIGION_ANYONE_CONDEMNS_FAVOR"; }

// Linux XP2 RVA 0x23cd9b0
void AdjustAnyoneCondemnsFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e5430
void AdjustAnyoneCondemnsFavor::Construct() {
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
    ::xp2::unimplemented(0x25e5430);
}

// Linux XP2 RVA 0x23a3560
const char* AdjustCityReligionIgnoreCombat::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_IGNORE_COMBAT"; }

// Linux XP2 RVA 0x23a3570
void AdjustCityReligionIgnoreCombat::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257c2d0
void AdjustCityReligionIgnoreCombat::Construct() {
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
    ::xp2::unimplemented(0x257c2d0);
}

// Linux XP2 RVA 0x23a37e0
const char* AdjustCityReligiousCombatBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGIOUS_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23a37f0
void AdjustCityReligiousCombatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257d2f0
void AdjustCityReligiousCombatBonus::Construct() {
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
    ::xp2::unimplemented(0x257d2f0);
}

// Linux XP2 RVA 0x23cfa80
const char* AdjustCondemnProhibited::GetTypeName() { return "EFFECT_ADJUST_RELIGION_CONDEMN_PROHIBITED"; }

// Linux XP2 RVA 0x23cfa90
void AdjustCondemnProhibited::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25efaa0
void AdjustCondemnProhibited::Construct() {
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
    ::xp2::unimplemented(0x25efaa0);
}

// Linux XP2 RVA 0x2353980
const char* AdjustReligiousCombatLoss::GetTypeName() { return "EFFECT_ADJUST_RELIGIOUS_COMBAT_LOSS"; }

// Linux XP2 RVA 0x2353990
void AdjustReligiousCombatLoss::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a99a0
void AdjustReligiousCombatLoss::Construct() {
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
    ::xp2::unimplemented(0x24a99a0);
}

// Linux XP2 RVA 0x23a9350
const char* AdjustUnitDirectLoyaltyDamage::GetTypeName() { return "EFFECT_ADJUST_UNIT_DIRECT_LOYALTY_DAMAGE"; }

// Linux XP2 RVA 0x23a9360
void AdjustUnitDirectLoyaltyDamage::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2594880
void AdjustUnitDirectLoyaltyDamage::Construct() {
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
    ::xp2::unimplemented(0x2594880);
}

// Linux XP2 RVA 0x23d8740
const char* AdjustUnitsReligiousStrengthByRelionType::GetTypeName() { return "EFFECT_ADJUST_UNITS_RELIGIOUS_STRENGTH_BY_RELIGION_TYPE"; }

// Linux XP2 RVA 0x23d8750
void AdjustUnitsReligiousStrengthByRelionType::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2615900
void AdjustUnitsReligiousStrengthByRelionType::Construct() {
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
    ::xp2::unimplemented(0x2615900);
}

} // namespace GameEffects::Effects
