#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Unit/GreatPerson/Activation.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/UnitActions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Manager.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9610
bool AdjustUnitParadropAbility::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_CanParadrop = args.GetBooleanValue("CanDrop", false);
    return true;
}

// Linux XP2 RVA 0x23a9670
bool AdjustUnitParadropAbility::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    unit->EditMovementModifiers().SetCanParadrop(m_CanParadrop);
    return true;
}

// Linux XP2 RVA 0x23a9690
bool AdjustUnitParadropAbility::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    unit->EditMovementModifiers().SetCanParadrop(!m_CanParadrop);
    return true;
}

// Linux XP2 RVA 0x23d8230
bool AdjustUnitJumpAbility::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iJumpRange = GameCore::FixedPoint::AsInt(args.GetNumericValue("Range", 0));
    return true;
}

// Linux XP2 RVA 0x23d82b0
bool AdjustUnitJumpAbility::Apply(UnitReference unit) {
    if (!unit->roster) return false;
    unit->EditMovementModifiers().SetJumpRange(m_iJumpRange);
    return true;
}

// Linux XP2 RVA 0x23d82d0
bool AdjustUnitJumpAbility::Remove(UnitReference unit) {
    if (!unit->roster) return false;
    unit->EditMovementModifiers().SetJumpRange(!m_iJumpRange);
    return true;
}

// Linux XP2 RVA 0x23d8210
const char* AdjustUnitJumpAbility::GetTypeName() { return "EFFECT_ADJUST_UNIT_JUMP_ABILITY"; }

// Linux XP2 RVA 0x23d8220
void AdjustUnitJumpAbility::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a95f0
const char* AdjustUnitParadropAbility::GetTypeName() { return "EFFECT_ADJUST_UNIT_PARADROP_ABILITY"; }

// Linux XP2 RVA 0x23a9600
void AdjustUnitParadropAbility::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235ae60
bool AdjustUnitRaiding::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bCanRaid = args.GetBooleanValue("CanRaid", false);
    m_iRaidBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("Bonus", 0));
    return true;
}

// Linux XP2 RVA 0x235af10
bool AdjustUnitRaiding::Apply(UnitReference unit) {
    auto& raid = unit->EditCombatModifiers().raid;
    raid.SetConductRaid(m_bCanRaid);
    raid.ChangeRaidBonus(m_iRaidBonus);
    return true;
}

// Linux XP2 RVA 0x235af50
bool AdjustUnitRaiding::Remove(UnitReference unit) {
    auto& raid = unit->EditCombatModifiers().raid;
    raid.SetConductRaid(!m_bCanRaid);
    raid.ChangeRaidBonus(int(0u - m_iRaidBonus));
    return true;
}

// Linux XP2 RVA 0x23d7610
bool AdjustUnitAdvancedCoastalRaid::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_UseAdvancedCoastalRaid = args.GetBooleanValue("UseAdvancedCoastalRaid", false);
    return true;
}

// Linux XP2 RVA 0x23d7670
bool AdjustUnitAdvancedCoastalRaid::Apply(UnitReference unit) {
    unit->EditCombatModifiers().raid.ChangeAdvancedCoastalRaid(m_UseAdvancedCoastalRaid ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d76a0
bool AdjustUnitAdvancedCoastalRaid::Remove(UnitReference unit) {
    unit->EditCombatModifiers().raid.ChangeAdvancedCoastalRaid(m_UseAdvancedCoastalRaid ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23d75f0
const char* AdjustUnitAdvancedCoastalRaid::GetTypeName() { return "EFFECT_ADJUST_UNIT_ADVANCED_COASTAL_RAID"; }

// Linux XP2 RVA 0x23d7600
void AdjustUnitAdvancedCoastalRaid::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235ae40
const char* AdjustUnitRaiding::GetTypeName() { return "EFFECT_ADJUST_UNIT_RAIDING"; }

// Linux XP2 RVA 0x235ae50
void AdjustUnitRaiding::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235eee0
bool CityLevyUnitsInTerritory::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eUnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    m_iTurnDuration = GameCore::FixedPoint::AsInt(args.GetNumericValue("Duration", 0));
    return true;
}

// Linux XP2 RVA 0x235efa0
bool CityLevyUnitsInTerritory::Apply(CityReference city) {
    if (!city->districts.world) return false;
    auto services = city->districts.world->grants.unit_services.lock();
    if (!services || !services->dismissal) return false;
    auto& state = *services->dismissal;
    auto& lifetime = state.owners.lifetime;
    const auto& grants = lifetime.world.grants;
    std::vector<GameCore::Player::ComponentID> occupants;
    using Hex = Simulation::FoundCity::CityHexspace;
    const auto count = Hex::GetNumPlots();
    for (Simulation::DismissalCommands::Hash i = 0; i < count; ++i) {
        const auto* plot = Hex::GetPlotFromCityIndex(*grants.game.map, *city, i);
        if (!plot) continue;
        const auto working = lifetime.world.plots.at(plot->index).working;
        if (!working || working->id != city->key.id) continue;
        const auto& units = grants.occupants.GetUnits(plot->location);
        occupants.insert(occupants.end(), units.begin(), units.end());
    }
    for (const auto& key : occupants) {
        auto* old = lifetime.EditUnit(key);
        if (!old || old->type != int(m_eUnitType)) continue;
        Simulation::DismissalCommands::Unit* next = nullptr;
        state.owners.ChangeOwner(old, city->key.owner, true, false, &next);
        if (!next) continue;
        next->levy_start = grants.game.GetCurrentGameTurn();
        next->levy_duration = m_iTurnDuration;
        if (state.report_unit) state.report_unit(Simulation::UnitLifetime::GetComponentID(*next), 0);
        if (state.report_player) state.report_player(city->key.owner);
    }
    return true;
}

// Linux XP2 RVA 0x235f280
bool CityLevyUnitsInTerritory::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x235f290
bool CityLevyUnitsInTerritory::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x235eec0
const char* CityLevyUnitsInTerritory::GetTypeName() { return "EFFECT_CITY_LEVY_UNITS_IN_TERRITORY"; }

// Linux XP2 RVA 0x235eed0
void CityLevyUnitsInTerritory::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2343d90
bool AddExpendedGreatPersonTiles::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2343e10
bool AddExpendedGreatPersonTiles::Apply(CityReference city) {
    Simulation::GreatPeople::ActivationCity{*city}.ChangeExpendedGreatPersonTiles(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2343e30
bool AddExpendedGreatPersonTiles::Remove(CityReference city) {
    Simulation::GreatPeople::ActivationCity{*city}.ChangeExpendedGreatPersonTiles(int(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x2343d70
const char* AddExpendedGreatPersonTiles::GetTypeName() { return "EFFECT_ADD_EXPENDED_GREAT_PERSON_TILES"; }

// Linux XP2 RVA 0x2343d80
void AddExpendedGreatPersonTiles::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
