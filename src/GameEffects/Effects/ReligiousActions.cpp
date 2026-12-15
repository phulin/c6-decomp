#include "GameEffects/Effects/ReligiousActions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/City/Founding.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace Simulation::ReligiousActions {
namespace {

Id negate(Id value) { return Id(0u - Hash(value)); }

GameCore::Game::ReligionData* subject(GameCore::ReligionTypes type) {
    if (type == GameCore::ReligionTypes(-1) || type == GameCore::ReligionTypes(0)) return nullptr;
    auto* active = GameCore::Context::Globals::GetGame();
    auto* game = active && active->components ? GameCore::Game::Religion::Edit(*active->components) : nullptr;
    return game ? game->EditReligion(static_cast<int>(type)) : nullptr;
}

} // namespace
} // namespace Simulation::ReligiousActions

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cd9c0
bool AdjustAnyoneCondemnsFavor::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 256));
    m_eReligion = static_cast<GameCore::ReligionTypes>(
        args.GetDefinitionIndex("ReligionType", GameCore::Definitions::GetReligionDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23cda80
bool AdjustAnyoneCondemnsFavor::Apply(const ModifierObjectReference&, int) {
    auto* data = Simulation::ReligiousActions::subject(m_eReligion);
    if (!data) return false;
    data->ChangeAnyoneCondemnsFavor(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23cdac0
bool AdjustAnyoneCondemnsFavor::Remove(const ModifierObjectReference&, int) {
    auto* data = Simulation::ReligiousActions::subject(m_eReligion);
    if (!data) return false;
    data->ChangeAnyoneCondemnsFavor(Simulation::ReligiousActions::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23cfaa0
bool AdjustCondemnProhibited::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Prohibited = GameCore::FixedPoint::AsInt(args.GetNumericValue("Prohibited", 256)) != 0;
    m_eReligion = static_cast<GameCore::ReligionTypes>(
        args.GetDefinitionIndex("ReligionType", GameCore::Definitions::GetReligionDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23cfb60
bool AdjustCondemnProhibited::Apply(const ModifierObjectReference&, int) {
    auto* data = Simulation::ReligiousActions::subject(m_eReligion);
    if (!data) return false;
    data->SetCondemnProhibited(m_Prohibited);
    return true;
}

// Linux XP2 RVA 0x23cfba0
bool AdjustCondemnProhibited::Remove(const ModifierObjectReference&, int) {
    auto* data = Simulation::ReligiousActions::subject(m_eReligion);
    if (!data) return false;
    data->SetCondemnProhibited(!m_Prohibited);
    return true;
}

// Linux XP2 RVA 0x23539a0
bool AdjustReligiousCombatLoss::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iReductionPercent = GameCore::FixedPoint::AsInt(args.GetNumericValue("ReductionPercent", 0));
    return true;
}

// Linux XP2 RVA 0x2353a20
bool AdjustReligiousCombatLoss::Apply(BeliefReference belief) {
    auto& player = GameCore::Context::Globals::GetPlayer(std::get<0>(std::get<1>(belief)));
    player.EditReligion()->ChangeCombatLoss(Simulation::ReligiousActions::negate(m_iReductionPercent));
    return true;
}

// Linux XP2 RVA 0x2353a60
bool AdjustReligiousCombatLoss::Remove(BeliefReference belief) {
    auto& player = GameCore::Context::Globals::GetPlayer(std::get<0>(std::get<1>(belief)));
    player.EditReligion()->ChangeCombatLoss(m_iReductionPercent);
    return true;
}

// Linux XP2 RVA 0x2353aa0
bool AdjustReligiousCombatLoss::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a3800
bool AdjustCityReligiousCombatBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a3880
bool AdjustCityReligiousCombatBonus::Apply(CityReference city) {
    city->EditReligion().ChangeReligiousCombatBonus(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a38a0
bool AdjustCityReligiousCombatBonus::Remove(CityReference city) {
    city->EditReligion().ChangeReligiousCombatBonus(Simulation::ReligiousActions::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d8760
bool AdjustUnitsReligiousStrengthByRelionType::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_eReligion = static_cast<GameCore::ReligionTypes>(
        args.GetDefinitionIndex("ReligionType", GameCore::Definitions::GetReligionDefinitions(), UINT32_MAX));
    return true;
}

// Both native effects return zero after changing the indexed strength.
// Linux XP2 RVA 0x23d8820
bool AdjustUnitsReligiousStrengthByRelionType::Apply(PlayerReference player) {
    player->EditReligion()->ChangeUnitsReligionStrengthByReligion(static_cast<int>(m_eReligion), m_Amount);
    return false;
}

// Linux XP2 RVA 0x23d8840
bool AdjustUnitsReligiousStrengthByRelionType::Remove(PlayerReference player) {
    player->EditReligion()->ChangeUnitsReligionStrengthByReligion(
        static_cast<int>(m_eReligion), Simulation::ReligiousActions::negate(m_Amount));
    return false;
}

// Linux XP2 RVA 0x23a3580
bool AdjustCityReligionIgnoreCombat::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bEnable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x23a35e0
bool AdjustCityReligionIgnoreCombat::Apply(CityReference city) {
    city->EditReligion().SetReligionIgnoreCombat(m_bEnable);
    return true;
}

// Linux XP2 RVA 0x23a3600
bool AdjustCityReligionIgnoreCombat::Remove(CityReference city) {
    city->EditReligion().SetReligionIgnoreCombat(!m_bEnable);
    return true;
}

// Linux XP2 RVA 0x23a9370
bool AdjustUnitDirectLoyaltyDamage::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a93f0
bool AdjustUnitDirectLoyaltyDamage::Apply(UnitReference unit) {
    unit->EditCombatModifiers().ChangeDirectLoyaltyDamage(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23a9410
bool AdjustUnitDirectLoyaltyDamage::Remove(UnitReference unit) {
    unit->EditCombatModifiers().ChangeDirectLoyaltyDamage(Simulation::ReligiousActions::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23cd9a0
const char* AdjustAnyoneCondemnsFavor::GetTypeName() { return "EFFECT_ADJUST_RELIGION_ANYONE_CONDEMNS_FAVOR"; }

// Linux XP2 RVA 0x23cd9b0
void AdjustAnyoneCondemnsFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a3560
const char* AdjustCityReligionIgnoreCombat::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_IGNORE_COMBAT"; }

// Linux XP2 RVA 0x23a3570
void AdjustCityReligionIgnoreCombat::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a37e0
const char* AdjustCityReligiousCombatBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGIOUS_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23a37f0
void AdjustCityReligiousCombatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cfa80
const char* AdjustCondemnProhibited::GetTypeName() { return "EFFECT_ADJUST_RELIGION_CONDEMN_PROHIBITED"; }

// Linux XP2 RVA 0x23cfa90
void AdjustCondemnProhibited::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2353980
const char* AdjustReligiousCombatLoss::GetTypeName() { return "EFFECT_ADJUST_RELIGIOUS_COMBAT_LOSS"; }

// Linux XP2 RVA 0x2353990
void AdjustReligiousCombatLoss::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a9350
const char* AdjustUnitDirectLoyaltyDamage::GetTypeName() { return "EFFECT_ADJUST_UNIT_DIRECT_LOYALTY_DAMAGE"; }

// Linux XP2 RVA 0x23a9360
void AdjustUnitDirectLoyaltyDamage::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d8740
const char* AdjustUnitsReligiousStrengthByRelionType::GetTypeName() { return "EFFECT_ADJUST_UNITS_RELIGIOUS_STRENGTH_BY_RELIGION_TYPE"; }

// Linux XP2 RVA 0x23d8750
void AdjustUnitsReligiousStrengthByRelionType::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a5520
bool AdjustInquisitionStartCharges::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", -256));
    return true;
}

// Linux XP2 RVA 0x23a55b0
bool AdjustInquisitionStartCharges::Apply(PlayerReference player) {
    player->EditReligion()->SetStartInquisitionCharges(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23a55d0
bool AdjustInquisitionStartCharges::Remove(PlayerReference player) {
    player->EditReligion()->SetStartInquisitionCharges(-1);
    return true;
}

// Linux XP2 RVA 0x23a55f0
bool AdjustInquisitionStartCharges::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23568d0
bool AdjustUnitConvertsBarbarians::Initialize(std::optional<bool> value) {
    converts = value.value_or(false);
    return true;
}

// Linux XP2 RVA 0x2356940
bool AdjustUnitConvertsBarbarians::Apply(Simulation::ApostleOperations::Unit& unit) const {
    unit.religion.SetConvertsBarbarians(converts != 0);
    return true;
}

// Linux XP2 RVA 0x2356970
bool AdjustUnitConvertsBarbarians::Remove(Simulation::ApostleOperations::Unit& unit) const {
    unit.religion.SetConvertsBarbarians(converts == 0);
    return true;
}

// Linux XP2 RVA 0x23a5500
const char* AdjustInquisitionStartCharges::GetTypeName() { return "EFFECT_ADJUST_INQUISITION_START_CHARGES"; }

// Linux XP2 RVA 0x23a5510
void AdjustInquisitionStartCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23568b0
const char* AdjustUnitConvertsBarbarians::GetTypeName() { return "EFFECT_ADJUST_UNIT_CONVERTS_BARBARIANS"; }

// Linux XP2 RVA 0x23568c0
void AdjustUnitConvertsBarbarians::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b4710
void AdjustUnitConvertsBarbarians::Construct() {
    /* XP2 assembly
    0x24b4710: push   rbx
    0x24b4711: mov    rbx,rdi
    0x24b4714: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b4719: mov    rax,QWORD PTR [rip+0x1665f38]        # 3b1a658 <vtable for GameEffects::Effects::AdjustUnitConvertsBarbarians+0xd82a0>
    0x24b4720: add    rax,0x10
    0x24b4724: mov    QWORD PTR [rbx],rax
    0x24b4727: xorps  xmm0,xmm0
    0x24b472a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24b472e: pop    rbx
    0x24b472f: ret
    */
    ::xp2::unimplemented(0x24b4710);
}

} // namespace GameEffects::Effects
