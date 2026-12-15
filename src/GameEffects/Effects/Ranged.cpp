#include "GameEffects/Effects/Ranged.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355970
bool AdjustUnitBypassCombatUnit::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Bypass = args.GetBooleanValue("Bypass", false);
    return true;
}

// Linux XP2 RVA 0x23559e0
bool AdjustUnitBypassCombatUnit::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    auto& moving = unit->roster->players.at(unit->GetOwner()).movement.units.at(unit->GetID());
    Simulation::RangedOperations::SetBypassCombatUnits(moving, m_Bypass != 0);
    return true;
}

// Linux XP2 RVA 0x2355a10
bool AdjustUnitBypassCombatUnit::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    auto& moving = unit->roster->players.at(unit->GetOwner()).movement.units.at(unit->GetID());
    Simulation::RangedOperations::SetBypassCombatUnits(moving, m_Bypass == 0);
    return true;
}

// Linux XP2 RVA 0x23d7e70
bool AdjustUnitFightWhileEmbarked::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bCanFight = args.GetBooleanValue("CanFight", false);
    return true;
}

// Linux XP2 RVA 0x23d7ee0
bool AdjustUnitFightWhileEmbarked::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    auto& moving = unit->roster->players.at(unit->GetOwner()).movement.units.at(unit->GetID());
    Simulation::RangedOperations::SetFightWhileEmbarked(moving, m_bCanFight != 0);
    unit->EditCombatModifiers().can_fight_embarked = moving.fight_while_embarked;
    return true;
}

// Linux XP2 RVA 0x23d7f10
bool AdjustUnitFightWhileEmbarked::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    auto& moving = unit->roster->players.at(unit->GetOwner()).movement.units.at(unit->GetID());
    Simulation::RangedOperations::SetFightWhileEmbarked(moving, m_bCanFight == 0);
    unit->EditCombatModifiers().can_fight_embarked = moving.fight_while_embarked;
    return true;
}

// Linux XP2 RVA 0x2355950
const char* AdjustUnitBypassCombatUnit::GetTypeName() { return "EFFECT_ADJUST_UNIT_BYPASS_COMBAT_UNIT"; }

// Linux XP2 RVA 0x2355960
void AdjustUnitBypassCombatUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d7e50
const char* AdjustUnitFightWhileEmbarked::GetTypeName() { return "EFFECT_ADJUST_UNIT_FIGHT_WHILE_EMBARKED"; }

// Linux XP2 RVA 0x23d7e60
void AdjustUnitFightWhileEmbarked::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
