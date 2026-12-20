#include "GameCore/City/Instance.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Effects/Espionage.hpp"

#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include <utility>

namespace Simulation::SpyOperations {
namespace {

auto& grants(const GameCore::Rules::Espionage::Shared::Instance& world) { return world.placement().terrain.builder.game.grants; }

} // namespace
} // namespace Simulation::SpyOperations

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aea60
bool KillEmergencyTargetSpyInCity::Initialize(const EffectParameters& parameters) {
    m_Owner = parameters.Owner;
    return true;
}

// Linux XP2 RVA 0x23aeac0
bool KillEmergencyTargetSpyInCity::Apply(CityReference city) {
    auto* view = m_Owner ? m_Owner->QueryInterface<IEmergencyInterface>() : nullptr;
    auto* placement = city->EditDistricts().world;
    if (!view || !placement) return false;
    const auto [target, type, start] = view->GetEmergency();
    const auto* source = dynamic_cast<const Objects::Emergency*>(view);
    auto* game = placement->grants.game.components;
    const auto* manager = game && game->emergency_index < game->GetComponentCount()
        ? GameCore::Emergency::Manager::Get(*game) : nullptr;
    const auto* store = manager ? &manager->Session().emergencies : source ? &source->emergencies() : nullptr;
    if (!store) return false;
    const auto* event = store->GetEmergency(int(target), int(type), start);
    if (!event) return true;
    auto services = placement->grants.unit_services.lock();
    if (!services || !services->spies) return false;
    auto& world = *services->spies;
    auto& roster = Simulation::SpyOperations::grants(world);
    for (auto entry : roster.occupants.GetUnits(city->identity.location, 2)) {
        if (int(entry.GetOwner()) == -1 || entry.GetID() == UINT32_MAX) continue;
        const auto* unit = roster.players.at(int(entry.GetOwner())).FindByID(entry.GetID());
        if (unit && unit->owner == event->target)
            world.CaptureSpy(Simulation::TeleportOperations::GetOperation(unit->GetEspionage()), world.manager(unit->owner, unit->id), nullptr);
    }
    return true;
}

// Linux XP2 RVA 0x23aec60
bool KillEmergencyTargetSpyInCity::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x23aec70
bool KillEmergencyTargetSpyInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2347b50
bool AdjustCitySpyBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2347bd0
bool AdjustCitySpyBonus::Apply(CityReference city) {
    city->ChangeEspionageDefenseBonus(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2347bf0
bool AdjustCitySpyBonus::Remove(CityReference city) {
    city->ChangeEspionageDefenseBonus(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x234adf0
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234ae70
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Apply(DistrictReference district) {
    district->ChangeWithinOneHexEspionageDefenseBonus(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x234ae90
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Remove(DistrictReference district) {
    district->ChangeWithinOneHexEspionageDefenseBonus(-m_iAmount);
    return true;
}

// Linux XP2 RVA 0x236d1b0
bool GrantSpy::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236d230
bool GrantSpy::Apply(PlayerReference player) {
    auto* turn = player->EditTurnManager();
    if (!turn) return false;
    if (!turn->IsMajor()) return true;
    auto* espionage = player->EditEspionage();
    if (!espionage) return false;
    espionage->ChangeSpyCapacity(m_Amount);
    return true;
}

// Linux XP2 RVA 0x236d270
bool GrantSpy::Remove(PlayerReference player) {
    auto* espionage = player->EditEspionage();
    if (!espionage) return false;
    espionage->ChangeSpyCapacity(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x2350070
bool AdjustPlayerSpyBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bOffense = args.GetBooleanValue("Offense", true);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2350120
bool AdjustPlayerSpyBonus::Apply(PlayerReference player) {
    auto* espionage = player->EditEspionage();
    if (!espionage) return false;
    if (m_bOffense) espionage->ChangeGlobalOffenseBonus(m_iAmount);
    else espionage->ChangeGlobalDefenseBonus(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2350160
bool AdjustPlayerSpyBonus::Remove(PlayerReference player) {
    auto* espionage = player->EditEspionage();
    if (!espionage) return false;
    if (m_bOffense) espionage->ChangeGlobalOffenseBonus(static_cast<int>(0u - m_iAmount));
    else espionage->ChangeGlobalDefenseBonus(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23501c0
bool AdjustPlayerStealTechBoosts::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2350240
bool AdjustPlayerStealTechBoosts::Apply(PlayerReference player) {
    player->EditEspionage()->ChangeExtraStealTechBoosts(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2350260
bool AdjustPlayerStealTechBoosts::Remove(PlayerReference player) {
    player->EditEspionage()->ChangeExtraStealTechBoosts(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x234b5e0
bool AdjustEscapeBoost::Initialize(const EffectParameters& parameters) {
    (void)GameCore::Definitions::GetUnitOperationDefinitions();
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234b680
bool AdjustEscapeBoost::Apply(UnitReference unit) {
    unit->EditEspionage().ChangeEscapeBoost(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x234b6a0
bool AdjustEscapeBoost::Remove(UnitReference unit) {
    unit->EditEspionage().ChangeEscapeBoost(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23ce1b0
bool AdjustBoostAllSpies::Initialize(const EffectParameters& parameters) {
    (void)GameCore::Definitions::GetUnitOperationDefinitions();
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_bDefense = args.GetBooleanValue("Defense", false);
    return true;
}

// Linux XP2 RVA 0x23ce270
bool AdjustBoostAllSpies::Apply(UnitReference unit) {
    if (m_bDefense) unit->EditEspionage().ChangeNerfAllEnemySpies(m_iAmount);
    else unit->EditEspionage().ChangeBoostAllSpies(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23ce2b0
bool AdjustBoostAllSpies::Remove(UnitReference unit) {
    if (m_bDefense) unit->EditEspionage().ChangeNerfAllEnemySpies(static_cast<int>(0u - m_iAmount));
    else unit->EditEspionage().ChangeBoostAllSpies(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x234e380
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_PerXLevel = GameCore::FixedPoint::AsInt(args.GetNumericValue("PerXLevels", 0));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234e480
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Apply(PlayerReference player) {
    auto* espionage = player->EditEspionage();
    if (!espionage) return false;
    espionage->AddCounterSpyYieldAwardPerLevel(int(m_Yield), m_Amount, m_PerXLevel);
    return true;
}

// Linux XP2 RVA 0x234e4b0
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Remove(PlayerReference player) {
    auto* espionage = player->EditEspionage();
    if (!espionage) return false;
    espionage->RemoveCounterSpyYieldAwardPerLevel(int(m_Yield), m_Amount, m_PerXLevel);
    return true;
}

// Linux XP2 RVA 0x23509b0
bool AdjustPlayerTargetCitySpyYieldPercent::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Percent = GameCore::FixedPoint::AsInt(args.GetNumericValue("Percent", 0));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2350a70
bool AdjustPlayerTargetCitySpyYieldPercent::Apply(PlayerReference player) {
    auto* espionage = player->EditEspionage();
    if (!espionage) return false;
    espionage->ChangeTargetCitySpyYieldPercent(m_Yield, m_Percent);
    return true;
}

// Linux XP2 RVA 0x2350a90
bool AdjustPlayerTargetCitySpyYieldPercent::Remove(PlayerReference player) {
    auto* espionage = player->EditEspionage();
    if (!espionage) return false;
    espionage->ChangeTargetCitySpyYieldPercent(m_Yield, static_cast<int>(0u - m_Percent));
    return true;
}

// Linux XP2 RVA 0x2354370
bool AdjustSpyOperationChance::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eOperationType = GameCore::UnitOperationTypes(
        args.GetDefinitionIndex("OperationType", GameCore::Definitions::GetUnitOperationDefinitions(), UINT32_MAX));
    m_bOffensive = args.GetBooleanValue("Offensive", true);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2354460
bool AdjustSpyOperationChance::Apply(UnitReference unit) {
    unit->EditEspionage().AddEspionageBonus(static_cast<unsigned>(m_eOperationType), m_bOffensive, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2354490
bool AdjustSpyOperationChance::Remove(UnitReference unit) {
    unit->EditEspionage().RemoveEspionageBonus(static_cast<unsigned>(m_eOperationType), m_bOffensive, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23544e0
bool AdjustSpyOperationTime::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eOperationType = GameCore::UnitOperationTypes(
        args.GetDefinitionIndex("OperationType", GameCore::Definitions::GetUnitOperationDefinitions(), UINT32_MAX));
    m_iReductionPercent = GameCore::FixedPoint::AsInt(args.GetNumericValue("ReductionPercent", 0));
    return true;
}

// Linux XP2 RVA 0x23545a0
bool AdjustSpyOperationTime::Apply(UnitReference unit) {
    unit->EditEspionage().AddEspionageTimeReduction(static_cast<unsigned>(m_eOperationType), m_iReductionPercent);
    return true;
}

// Linux XP2 RVA 0x23545c0
bool AdjustSpyOperationTime::Remove(UnitReference unit) {
    unit->EditEspionage().RemoveEspionageTimeReduction(static_cast<unsigned>(m_eOperationType), m_iReductionPercent);
    return true;
}

// Linux XP2 RVA 0x23a8740
bool AdjustSpyOffensiveOperationTime::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iReductionPercent = GameCore::FixedPoint::AsInt(args.GetNumericValue("ReductionPercent", 0));
    return true;
}

// Linux XP2 RVA 0x23a87c0
bool AdjustSpyOffensiveOperationTime::Apply(UnitReference unit) {
    for (const auto& row : GameCore::Definitions::GetUnitOperationDefinitions()) {
        const auto index = row->GetCollectionIndex();
        if (row->IsOffensive()) unit->EditEspionage().AddEspionageTimeReduction(index, m_iReductionPercent);
    }
    return true;
}

// Linux XP2 RVA 0x23a8850
bool AdjustSpyOffensiveOperationTime::Remove(UnitReference unit) {
    for (const auto& row : GameCore::Definitions::GetUnitOperationDefinitions()) {
        const auto index = row->GetCollectionIndex();
        if (row->IsOffensive()) unit->EditEspionage().RemoveEspionageTimeReduction(index, m_iReductionPercent);
    }
    return true;
}

// Linux XP2 RVA 0x2354270
bool AdjustSpyEstablishTime::Initialize(const EffectParameters& parameters) {
    (void)GameCore::Definitions::GetUnitOperationDefinitions();
    ArgumentProcessor args(parameters);
    m_iReductionPercent = GameCore::FixedPoint::AsInt(args.GetNumericValue("ReductionPercent", 0));
    return true;
}

// Linux XP2 RVA 0x2354310
bool AdjustSpyEstablishTime::Apply(UnitReference unit) {
    unit->EditEspionage().ChangeEstablishInCityTimeReduction(m_iReductionPercent);
    return true;
}

// Linux XP2 RVA 0x2354330
bool AdjustSpyEstablishTime::Remove(UnitReference unit) {
    unit->EditEspionage().ChangeEstablishInCityTimeReduction(static_cast<int>(0u - m_iReductionPercent));
    return true;
}

// Linux XP2 RVA 0x23d6c40
bool AdjustSpyCounterspyAdjacentLevelBoost::Initialize(const EffectParameters& parameters) {
    (void)GameCore::Definitions::GetUnitOperationDefinitions();
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d6ce0
bool AdjustSpyCounterspyAdjacentLevelBoost::Apply(UnitReference unit) {
    unit->EditEspionage().ChangeCounterSpyAdjacentLevelBoost(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d6d00
bool AdjustSpyCounterspyAdjacentLevelBoost::Remove(UnitReference unit) {
    unit->EditEspionage().ChangeCounterSpyAdjacentLevelBoost(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d6d40
bool AdjustSpyCounterspyEntireCity::Initialize(const EffectParameters& parameters) {
    (void)GameCore::Definitions::GetUnitOperationDefinitions();
    ArgumentProcessor args(parameters);
    m_bEntireCity = args.GetBooleanValue("EntireCity", true);
    return true;
}

// Linux XP2 RVA 0x23d6dc0
bool AdjustSpyCounterspyEntireCity::Apply(UnitReference unit) {
    unit->EditEspionage().SetCounterSpyEntireCity(m_bEntireCity);
    return true;
}

// Linux XP2 RVA 0x23d6de0
bool AdjustSpyCounterspyEntireCity::Remove(UnitReference unit) {
    unit->EditEspionage().SetCounterSpyEntireCity(!m_bEntireCity);
    return true;
}

// Linux XP2 RVA 0x23ce190
const char* AdjustBoostAllSpies::GetTypeName() { return "EFFECT_ADJUST_UNIT_BOOST_ALL_SPIES"; }

// Linux XP2 RVA 0x23ce1a0
void AdjustBoostAllSpies::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2347b30
const char* AdjustCitySpyBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_SPY_BONUS"; }

// Linux XP2 RVA 0x2347b40
void AdjustCitySpyBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234add0
const char* AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_WITHIN_ONE_HEX_ESPIONAGE_DEFENSE_BONUS"; }

// Linux XP2 RVA 0x234ade0
void AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234b5c0
const char* AdjustEscapeBoost::GetTypeName() { return "EFFECT_ADJUST_UNIT_ESCAPE_BOOST"; }

// Linux XP2 RVA 0x234b5d0
void AdjustEscapeBoost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234e360
const char* AdjustPlayerCounterSpyYieldAwardPerLevel::GetTypeName() { return "EFFECT_ADJUST_PLAYER_COUNTER_SPY_YIELD_AWARD_PER_LEVEL"; }

// Linux XP2 RVA 0x234e370
void AdjustPlayerCounterSpyYieldAwardPerLevel::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2350050
const char* AdjustPlayerSpyBonus::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SPY_BONUS"; }

// Linux XP2 RVA 0x2350060
void AdjustPlayerSpyBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23501a0
const char* AdjustPlayerStealTechBoosts::GetTypeName() { return "EFFECT_ADJUST_PLAYER_STEAL_TECH_BOOSTS"; }

// Linux XP2 RVA 0x23501b0
void AdjustPlayerStealTechBoosts::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2350990
const char* AdjustPlayerTargetCitySpyYieldPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TARGET_CITY_SPY_YIELD_PERCENT"; }

// Linux XP2 RVA 0x23509a0
void AdjustPlayerTargetCitySpyYieldPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d6c20
const char* AdjustSpyCounterspyAdjacentLevelBoost::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_COUNTERSPY_ADJACENT_LEVEL_BOOST"; }

// Linux XP2 RVA 0x23d6c30
void AdjustSpyCounterspyAdjacentLevelBoost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d6d20
const char* AdjustSpyCounterspyEntireCity::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_COUNTERSPY_ENTIRE_CITY"; }

// Linux XP2 RVA 0x23d6d30
void AdjustSpyCounterspyEntireCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2354250
const char* AdjustSpyEstablishTime::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_ESTABLISH_TIME"; }

// Linux XP2 RVA 0x2354260
void AdjustSpyEstablishTime::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a8720
const char* AdjustSpyOffensiveOperationTime::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_OFFENSIVE_OPERATION_TIME"; }

// Linux XP2 RVA 0x23a8730
void AdjustSpyOffensiveOperationTime::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2354350
const char* AdjustSpyOperationChance::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_OPERATION_CHANCE"; }

// Linux XP2 RVA 0x2354360
void AdjustSpyOperationChance::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23544c0
const char* AdjustSpyOperationTime::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_OPERATION_TIME"; }

// Linux XP2 RVA 0x23544d0
void AdjustSpyOperationTime::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236d170
const char* GrantSpy::GetTypeName() { return "EFFECT_GRANT_SPY"; }

// Linux XP2 RVA 0x236d180
void GrantSpy::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x23aea40
const char* KillEmergencyTargetSpyInCity::GetTypeName() { return "EFFECT_KILL_EMERGENCY_TARGET_SPIES_IN_CITY"; }

// Linux XP2 RVA 0x23aea50
void KillEmergencyTargetSpyInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236e800
bool GrantUnitTypeUnlimitedPromotionChoices::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_UnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x236e870
bool GrantUnitTypeUnlimitedPromotionChoices::Apply(PlayerReference player) {
    auto* units = player->EditUnits();
    if (!units || !units->unit_manager || &units->unit_manager->owner != units) return false;
    units->unit_manager->promotions.AddUnlimitedPromotionChoiceUnitType(int(m_UnitType));
    return true;
}

// Linux XP2 RVA 0x236e890
bool GrantUnitTypeUnlimitedPromotionChoices::Remove(PlayerReference player) {
    auto* units = player->EditUnits();
    if (!units || !units->unit_manager || &units->unit_manager->owner != units) return false;
    units->unit_manager->promotions.RemoveUnlimitedPromotionChoiceUnitType(int(m_UnitType));
    return true;
}

// Linux XP2 RVA 0x2370e70
bool PlayerUnitsGrantRandomBasePromotion::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eUnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2370ee0
bool PlayerUnitsGrantRandomBasePromotion::Apply(PlayerReference player) {
    auto* units = player->EditUnits();
    if (!units || !units->unit_manager || &units->unit_manager->owner != units || !units->grants) return false;
    units->unit_manager->promotions.AddRandomBasePromotion(*units->grants, player->GetID(), int(m_eUnitType));
    return true;
}

// Linux XP2 RVA 0x2370f00
bool PlayerUnitsGrantRandomBasePromotion::Remove(PlayerReference) {
    return false;
}

// Linux XP2 RVA 0x236e7b0
const char* GrantUnitTypeUnlimitedPromotionChoices::GetTypeName() { return "EFFECT_GRANT_UNIT_TYPE_UNLIMITED_PROMOTION_CHOICES"; }

// Linux XP2 RVA 0x236e7c0
void GrantUnitTypeUnlimitedPromotionChoices::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("UnitType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
}

// Linux XP2 RVA 0x2370e50
const char* PlayerUnitsGrantRandomBasePromotion::GetTypeName() { return "EFFECT_GRANT_RANDOM_BASE_PROMOTION"; }

// Linux XP2 RVA 0x2370e60
void PlayerUnitsGrantRandomBasePromotion::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
