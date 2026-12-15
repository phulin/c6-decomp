#include "GameEffects/Effects/UnitActions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Manager.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9610
bool AdjustUnitParadropAbility::Initialize(std::optional<bool> can_drop) {
    enabled = can_drop.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a9670
bool AdjustUnitParadropAbility::Apply(Simulation::Movement::Unit& unit) const {
    unit.modifiers.SetCanParadrop(enabled);
    return true;
}

// Linux XP2 RVA 0x23a9690
bool AdjustUnitParadropAbility::Remove(Simulation::Movement::Unit& unit) const {
    unit.modifiers.SetCanParadrop(!enabled);
    return true;
}

// Linux XP2 RVA 0x23d8230
bool AdjustUnitJumpAbility::Initialize(std::optional<Simulation::RelocationCommands::Int> range_q8) {
    range = range_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d82b0
bool AdjustUnitJumpAbility::Apply(Simulation::Movement::Unit& unit) const {
    unit.modifiers.SetJumpRange(range);
    return true;
}

// Linux XP2 RVA 0x23d82d0
bool AdjustUnitJumpAbility::Remove(Simulation::Movement::Unit& unit) const {
    unit.modifiers.SetJumpRange(range == 0);
    return true;
}

// Linux XP2 RVA 0x23d8210
const char* AdjustUnitJumpAbility::GetTypeName() { return "EFFECT_ADJUST_UNIT_JUMP_ABILITY"; }

// Linux XP2 RVA 0x23d8220
void AdjustUnitJumpAbility::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2614360
void AdjustUnitJumpAbility::Construct() {
    /* XP2 assembly
    0x2614360: push   rbx
    0x2614361: mov    rbx,rdi
    0x2614364: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2614369: mov    rax,QWORD PTR [rip+0x14f3620]        # 3b07990 <vtable for GameEffects::Effects::AdjustUnitJumpAbility+0xaa188>
    0x2614370: add    rax,0x10
    0x2614374: mov    QWORD PTR [rbx],rax
    0x2614377: pop    rbx
    0x2614378: ret
    */
    ::xp2::unimplemented(0x2614360);
}

// Linux XP2 RVA 0x23a95f0
const char* AdjustUnitParadropAbility::GetTypeName() { return "EFFECT_ADJUST_UNIT_PARADROP_ABILITY"; }

// Linux XP2 RVA 0x23a9600
void AdjustUnitParadropAbility::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25958a0
void AdjustUnitParadropAbility::Construct() {
    /* XP2 assembly
    0x25958a0: push   rbx
    0x25958a1: mov    rbx,rdi
    0x25958a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x25958a9: mov    rax,QWORD PTR [rip+0x15780a8]        # 3b0d958 <vtable for GameEffects::Effects::AdjustUnitParadropAbility+0xb9c70>
    0x25958b0: add    rax,0x10
    0x25958b4: mov    QWORD PTR [rbx],rax
    0x25958b7: pop    rbx
    0x25958b8: ret
    */
    ::xp2::unimplemented(0x25958a0);
}

// Linux XP2 RVA 0x235ae60
bool AdjustUnitRaiding::Initialize(bool can_raid, Simulation::CoastalRaid::Id bonus_q8) {
    enabled = can_raid;
    bonus = bonus_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235af10
bool AdjustUnitRaiding::Apply(Simulation::CoastalRaid::Modifiers& unit) const {
    unit.SetConductRaid(enabled);
    unit.ChangeRaidBonus(bonus);
    return true;
}

// Linux XP2 RVA 0x235af50
bool AdjustUnitRaiding::Remove(Simulation::CoastalRaid::Modifiers& unit) const {
    unit.SetConductRaid(!enabled);
    unit.ChangeRaidBonus(Simulation::CoastalRaid::Id(0u - Simulation::CoastalRaid::Hash(bonus)));
    return true;
}

// Linux XP2 RVA 0x23d7610
bool AdjustUnitAdvancedCoastalRaid::Initialize(bool use_advanced) {
    enabled = use_advanced;
    return true;
}

// Linux XP2 RVA 0x23d7670
bool AdjustUnitAdvancedCoastalRaid::Apply(Simulation::CoastalRaid::Modifiers& unit) const {
    unit.ChangeAdvancedCoastalRaid(enabled ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d76a0
bool AdjustUnitAdvancedCoastalRaid::Remove(Simulation::CoastalRaid::Modifiers& unit) const {
    unit.ChangeAdvancedCoastalRaid(enabled ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23d75f0
const char* AdjustUnitAdvancedCoastalRaid::GetTypeName() { return "EFFECT_ADJUST_UNIT_ADVANCED_COASTAL_RAID"; }

// Linux XP2 RVA 0x23d7600
void AdjustUnitAdvancedCoastalRaid::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x260fd80
void AdjustUnitAdvancedCoastalRaid::Construct() {
    /* XP2 assembly
    0x260fd80: push   rbx
    0x260fd81: mov    rbx,rdi
    0x260fd84: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260fd89: mov    rax,QWORD PTR [rip+0x150a098]        # 3b19e28 <vtable for GameEffects::Effects::AdjustUnitAdvancedCoastalRaid+0xbce40>
    0x260fd90: add    rax,0x10
    0x260fd94: mov    QWORD PTR [rbx],rax
    0x260fd97: pop    rbx
    0x260fd98: ret
    */
    ::xp2::unimplemented(0x260fd80);
}

// Linux XP2 RVA 0x235ae40
const char* AdjustUnitRaiding::GetTypeName() { return "EFFECT_ADJUST_UNIT_RAIDING"; }

// Linux XP2 RVA 0x235ae50
void AdjustUnitRaiding::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c7010
void AdjustUnitRaiding::Construct() {
    /* XP2 assembly
    0x24c7010: push   rbx
    0x24c7011: mov    rbx,rdi
    0x24c7014: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c7019: mov    rax,QWORD PTR [rip+0x164b448]        # 3b12468 <vtable for GameEffects::Effects::AdjustUnitRaiding+0xcde60>
    0x24c7020: add    rax,0x10
    0x24c7024: mov    QWORD PTR [rbx],rax
    0x24c7027: pop    rbx
    0x24c7028: ret
    */
    ::xp2::unimplemented(0x24c7010);
}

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
    for (const auto& key : occupants) {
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

// Linux XP2 RVA 0x2343d90
bool AddExpendedGreatPersonTiles::Initialize(std::optional<Simulation::GreatPeople::Q8> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2343e10
bool AddExpendedGreatPersonTiles::Apply(Simulation::GreatPeople::ActivationCity& target) const {
    target.ChangeExpendedGreatPersonTiles(amount);
    return true;
}

// Linux XP2 RVA 0x2343e30
bool AddExpendedGreatPersonTiles::Remove(Simulation::GreatPeople::ActivationCity& target) const {
    target.ChangeExpendedGreatPersonTiles(Simulation::GreatPeople::Int(0u - Simulation::GreatPeople::Hash(amount)));
    return true;
}

// Linux XP2 RVA 0x2343d70
const char* AddExpendedGreatPersonTiles::GetTypeName() { return "EFFECT_ADD_EXPENDED_GREAT_PERSON_TILES"; }

// Linux XP2 RVA 0x2343d80
void AddExpendedGreatPersonTiles::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2469ab0
void AddExpendedGreatPersonTiles::Construct() {
    /* XP2 assembly
    0x2469ab0: push   rbx
    0x2469ab1: mov    rbx,rdi
    0x2469ab4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2469ab9: mov    rax,QWORD PTR [rip+0x16a5fd0]        # 3b0fa90 <vtable for GameEffects::Effects::AddExpendedGreatPersonTiles+0xd5fb8>
    0x2469ac0: add    rax,0x10
    0x2469ac4: mov    QWORD PTR [rbx],rax
    0x2469ac7: pop    rbx
    0x2469ac8: ret
    */
    ::xp2::unimplemented(0x2469ab0);
}

} // namespace GameEffects::Effects
