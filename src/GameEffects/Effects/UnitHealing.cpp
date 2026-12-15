#include "GameEffects/Effects/UnitHealing.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace Simulation {
namespace {

using Int = std::int32_t;

Int add(Int left, Int right) {
    return static_cast<Int>(static_cast<std::int64_t>(left) + right);
}

Int negate(Int value) {
    return static_cast<Int>(-static_cast<std::int64_t>(value));
}

} // namespace

} // namespace Simulation

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358080
bool AdjustUnitHeal::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2358100
bool AdjustUnitHeal::Apply(UnitReference unit) {
    auto& health = unit->health;
    if (health.damage > 0) {
        auto data = unit->unit_services.lock();
        auto* effects = data ? data->health : nullptr;
        if (!effects && unit->roster) {
            auto* owner = unit->roster->game.players.at(unit->GetOwner()).roster;
            if (owner) effects = owner->manager.unit_end;
        }
        if (!effects) return false;
        health.SetDamage(std::max(0, Simulation::add(health.damage, Simulation::negate(m_Amount))), *effects);
    }
    return false;
}

// Linux XP2 RVA 0x2358140
bool AdjustUnitHeal::Remove(UnitReference) { return false; }

// Linux XP2 RVA 0x2358150
bool AdjustUnitHeal::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24bc830
AdjustUnitHealingModifiers::AdjustUnitHealingModifiers() = default;

// Linux XP2 RVA 0x2358180
bool AdjustUnitHealingModifiers::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    const auto type = args.GetStringValue("Type", "");
    using enum GameCore::TerritoryTypes;
    if (type == "ALL") m_Territory = ALL_TERRITORIES;
    else if (type == "FRIENDLY") m_Territory = FRIENDLY_TERRITORY;
    else if (type == "NEUTRAL") m_Territory = NEUTRAL_TERRITORY;
    else if (type == "ENEMY") m_Territory = ENEMY_TERRITORY;
    else return false;
    return true;
}

// Linux XP2 RVA 0x23583b0
bool AdjustUnitHealingModifiers::Apply(UnitReference unit) {
    if (unit) unit->ChangeTerritoryHealing(m_Territory, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23583d0
bool AdjustUnitHealingModifiers::Remove(UnitReference unit) {
    if (unit) unit->ChangeTerritoryHealing(m_Territory, Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2358410
bool AdjustUnitHealingReligionModifiers::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    const auto type = args.GetStringValue("Type", "");
    using enum GameCore::TerritoryTypes;
    if (type == "ALL") m_Territory = ALL_TERRITORIES;
    else if (type == "FRIENDLY") m_Territory = FRIENDLY_TERRITORY;
    else if (type == "NEUTRAL") m_Territory = NEUTRAL_TERRITORY;
    else if (type == "ENEMY") m_Territory = ENEMY_TERRITORY;
    else return false;
    return true;
}

// Linux XP2 RVA 0x2358640
bool AdjustUnitHealingReligionModifiers::Apply(UnitReference unit) {
    if (unit) unit->health.ChangeTerritoryHealingReligion(Simulation::Combat::Territory(m_Territory), m_Amount);
    return true;
}

// Linux XP2 RVA 0x2358660
bool AdjustUnitHealingReligionModifiers::Remove(UnitReference unit) {
    if (unit) unit->health.ChangeTerritoryHealingReligion(Simulation::Combat::Territory(m_Territory), Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a38e0
bool AdjustCityReligiousHeal::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a3960
bool AdjustCityReligiousHeal::Apply(CityReference city) {
    city->EditReligion().ChangeExtraReligiousHeal(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a3980
bool AdjustCityReligiousHeal::Remove(CityReference city) {
    city->EditReligion().ChangeExtraReligiousHeal(Simulation::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a4600
bool AdjustDisableHealing::Initialize(std::optional<bool> disabled, std::optional<bool> abroad) {
    disable = disabled.value_or(false);
    foreign = abroad.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a4690
bool AdjustDisableHealing::Apply(Simulation::Combat::PlayerHealing& player) const {
    if (foreign) player.SetNoForeignHeal(disable);
    else player.SetNoNeutralHeal(disable);
    return true;
}

// Linux XP2 RVA 0x23a46d0
bool AdjustDisableHealing::Remove(Simulation::Combat::PlayerHealing& player) const {
    if (foreign) player.SetNoForeignHeal(!disable);
    else player.SetNoNeutralHeal(!disable);
    return true;
}

// Linux XP2 RVA 0x23a4720
bool AdjustDisableHealing::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x236b9c0
bool GrantHealAfterAction::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    auto& moving = unit->roster->players.at(unit->GetOwner()).movement.units.at(unit->GetID());
    Simulation::Combat::SetHealAfterAction(moving, true);
    return true;
}

// Linux XP2 RVA 0x236b9e0
bool GrantHealAfterAction::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    auto& moving = unit->roster->players.at(unit->GetOwner()).movement.units.at(unit->GetID());
    Simulation::Combat::SetHealAfterAction(moving, false);
    return true;
}

// Linux XP2 RVA 0x236ba00
bool GrantHealAfterAction::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x235a150
bool AdjustUnitPostCombatHeal::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iHealAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x235a1d0
bool AdjustUnitPostCombatHeal::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangePostCombatHeal(m_iHealAmount);
    return true;
}

// Linux XP2 RVA 0x235a1f0
bool AdjustUnitPostCombatHeal::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangePostCombatHeal(Simulation::negate(m_iHealAmount));
    return true;
}

// Linux XP2 RVA 0x23a38c0
const char* AdjustCityReligiousHeal::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGIOUS_HEAL"; }

// Linux XP2 RVA 0x23a38d0
void AdjustCityReligiousHeal::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a45e0
const char* AdjustDisableHealing::GetTypeName() { return "EFFECT_ADJUST_DISABLE_HEALING"; }

// Linux XP2 RVA 0x23a45f0
void AdjustDisableHealing::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2580910
void AdjustDisableHealing::Construct() {
    /* XP2 assembly
    0x2580910: push   rbx
    0x2580911: mov    rbx,rdi
    0x2580914: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2580919: mov    rax,QWORD PTR [rip+0x15917f0]        # 3b12110 <vtable for GameEffects::Effects::AdjustDisableHealing+0xc0b18>
    0x2580920: add    rax,0x10
    0x2580924: mov    QWORD PTR [rbx],rax
    0x2580927: pop    rbx
    0x2580928: ret
    */
    ::xp2::unimplemented(0x2580910);
}

// Linux XP2 RVA 0x2358060
const char* AdjustUnitHeal::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEAL"; }

// Linux XP2 RVA 0x2358070
void AdjustUnitHeal::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2358160
const char* AdjustUnitHealingModifiers::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEALING_MODIFIERS"; }

// Linux XP2 RVA 0x2358170
void AdjustUnitHealingModifiers::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23583f0
const char* AdjustUnitHealingReligionModifiers::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEALING_RELIGION_MODIFIERS"; }

// Linux XP2 RVA 0x2358400
void AdjustUnitHealingReligionModifiers::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235a130
const char* AdjustUnitPostCombatHeal::GetTypeName() { return "EFFECT_ADJUST_UNIT_POST_COMBAT_HEAL"; }

// Linux XP2 RVA 0x235a140
void AdjustUnitPostCombatHeal::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236b9a0
const char* GrantHealAfterAction::GetTypeName() { return "EFFECT_GRANT_HEAL_AFTER_ACTION"; }

// Linux XP2 RVA 0x236b9b0
void GrantHealAfterAction::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
