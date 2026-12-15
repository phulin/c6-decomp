#include "GameEffects/Effects/Bonuses.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/Components/PlayerManager.hpp"
#include "GameEffects/EffectParameters.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c2b0
bool AdjustFlatBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_eBonus = GameCore::GovernmentBonusTypes(GameCore::Utilities::MakeHash(args.GetStringValue("BonusType", "").c_str()));
    return true;
}

// Linux XP2 RVA 0x234c3a0
bool AdjustFlatBonus::Apply(PlayerReference player) {
    auto& manager = *player->game->components->ActiveManager();
    auto* component = GameCore::Player::Bonuses::Edit(manager, &manager.roster.at(player->GetID()));
    component->state->ChangeFlatBonus(static_cast<unsigned>(m_eBonus), m_iAmount);
    return true;
}

// Linux XP2 RVA 0x234c3c0
bool AdjustFlatBonus::Remove(PlayerReference player) {
    auto& manager = *player->game->components->ActiveManager();
    auto* component = GameCore::Player::Bonuses::Edit(manager, &manager.roster.at(player->GetID()));
    component->state->ChangeFlatBonus(static_cast<unsigned>(m_eBonus), static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x234e2a0
bool AdjustPlayerCityTiles::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234e320
bool AdjustPlayerCityTiles::Apply(PlayerReference player) {
    player->ChangeNumberOfModifiedCityTiles(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234e340
bool AdjustPlayerCityTiles::Remove(PlayerReference player) {
    player->ChangeNumberOfModifiedCityTiles(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a96e0
bool AdjustUnitPillageDistrictModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Owner = parameters.Owner;
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    if (m_Amount < 10) m_Amount = static_cast<int>(100u * m_Amount - 100u);
    return true;
}

// Linux XP2 RVA 0x23a97c0
bool AdjustUnitPillageDistrictModifier::Apply(PlayerReference player) {
    player->ChangePillageDistrictModifiers(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a97e0
bool AdjustUnitPillageDistrictModifier::Remove(PlayerReference player) {
    player->ChangePillageDistrictModifiers(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a9820
bool AdjustUnitPillageImprovementModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    if (m_Amount < 10) m_Amount = static_cast<int>(100u * m_Amount - 100u);
    return true;
}

// Linux XP2 RVA 0x23a98b0
bool AdjustUnitPillageImprovementModifier::Apply(PlayerReference player) {
    player->ChangePillageImprovementModifiers(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a98d0
bool AdjustUnitPillageImprovementModifier::Remove(PlayerReference player) {
    player->ChangePillageImprovementModifiers(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d3c80
bool AdjustPlayerHealingFromDispersal::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d3d00
bool AdjustPlayerHealingFromDispersal::Apply(PlayerReference player) {
    player->ChangeHealingFromDispersal(m_Amount);
    return false;
}

// Linux XP2 RVA 0x23d3d20
bool AdjustPlayerHealingFromDispersal::Remove(PlayerReference player) {
    player->ChangeHealingFromDispersal(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23dc860
bool FoundForeignContinentCityTradeRouteCapacity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23dc8e0
bool FoundForeignContinentCityTradeRouteCapacity::Apply(PlayerReference player) {
    player->ChangeFoundForeignContinentCityTradeRoute(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23dc900
bool FoundForeignContinentCityTradeRouteCapacity::Remove(PlayerReference player) {
    player->ChangeFoundForeignContinentCityTradeRoute(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23dc920
bool FoundForeignContinentCityTradeRouteCapacity::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23dc970
bool GoldenAgeTradeRouteCapacity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23dc9f0
bool GoldenAgeTradeRouteCapacity::Apply(PlayerReference player) {
    player->ChangeGoldenAgeAddTradeRoute(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23dca10
bool GoldenAgeTradeRouteCapacity::Remove(PlayerReference player) {
    player->ChangeGoldenAgeAddTradeRoute(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23dca30
bool GoldenAgeTradeRouteCapacity::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23dce30
bool GrantInfluenceTokenLevyMilitary::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23dceb0
bool GrantInfluenceTokenLevyMilitary::Apply(PlayerReference player) {
    player->ChangeModifiedLevyTokens(m_Amount);
    return false;
}

// Linux XP2 RVA 0x23dced0
bool GrantInfluenceTokenLevyMilitary::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x23dcee0
bool GrantInfluenceTokenLevyMilitary::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x23d3b70
bool AdjustPlayerGreatPersonFavorModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d3bf0
bool AdjustPlayerGreatPersonFavorModifier::Apply(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangGreatPersonFavorModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d3c20
bool AdjustPlayerGreatPersonFavorModifier::Remove(PlayerReference player) {
    auto* congress = GameCore::Player::Congress::Edit(*player->game->components->ActiveManager(), player->GetID());
    congress->ChangGreatPersonFavorModifier(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d3c50
bool AdjustPlayerGreatPersonFavorModifier::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x236a0b0
bool GrantCombatAdjacency::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x236a110
bool GrantCombatAdjacency::Apply(PlayerReference player) {
    player->SetCombatAdjacency(m_Enable);
    return true;
}

// Linux XP2 RVA 0x236a130
bool GrantCombatAdjacency::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x236a140
bool GrantCombatAdjacency::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x23cfc00
bool AdjustDistrictAddNavalUnit::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eDistrict = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23cfc70
bool AdjustDistrictAddNavalUnit::Apply(PlayerReference player) {
    player->SetDistrictAddNavalUnits(m_eDistrict);
    return true;
}

// Linux XP2 RVA 0x23cfc90
bool AdjustDistrictAddNavalUnit::Remove(PlayerReference player) {
    player->RemoveDistrictAddNavalUnits(m_eDistrict);
    return true;
}

// Linux XP2 RVA 0x23cfcb0
bool AdjustDistrictAddNavalUnit::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d6b60
bool AdjustSettledForeignContinentUnitClass::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eClass = GameCore::UnitPromotionClassTypes(
        args.GetDefinitionIndex("UnitPromotionClassType", GameCore::Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d6bd0
bool AdjustSettledForeignContinentUnitClass::Apply(PlayerReference player) {
    player->SetFoundForeignContinentCityAddUnitClasses(m_eClass);
    return true;
}

// Linux XP2 RVA 0x23d6bf0
bool AdjustSettledForeignContinentUnitClass::Remove(PlayerReference player) {
    player->RemoveFoundForeignContinentCityAddUnitClasses(m_eClass);
    return true;
}

// Linux XP2 RVA 0x23d6c10
bool AdjustSettledForeignContinentUnitClass::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d31a0
bool AdjustPlayerCapital::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_MoveCapitalDistrict = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_MoveCapitalProject = GameCore::ProjectTypes(
        args.GetDefinitionIndex("ProjectType", GameCore::Definitions::GetProjectDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d3250
bool AdjustPlayerCapital::Apply(PlayerReference player) {
    if (m_MoveCapitalDistrict != GameCore::DistrictTypes(-1)) player->SetMoveCapitalDistrict(m_MoveCapitalDistrict);
    if (m_MoveCapitalProject != GameCore::ProjectTypes(-1)) player->SetMoveCapitalProject(m_MoveCapitalProject);
    return true;
}

// Linux XP2 RVA 0x23d3290
bool AdjustPlayerCapital::Remove(PlayerReference player) {
    if (m_MoveCapitalDistrict != GameCore::DistrictTypes(-1)) player->SetMoveCapitalDistrict(GameCore::DistrictTypes(-1));
    if (m_MoveCapitalProject != GameCore::ProjectTypes(-1)) player->SetMoveCapitalProject(GameCore::ProjectTypes(-1));
    return true;
}

// Linux XP2 RVA 0x23d8030
bool AdjustUnitIgnoreStrategicResourceLevied::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x23d8090
bool AdjustUnitIgnoreStrategicResourceLevied::Apply(PlayerReference player) {
    player->ChangeIgnoreStrategicResourceLevied(m_Ignore ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d80c0
bool AdjustUnitIgnoreStrategicResourceLevied::Remove(PlayerReference player) {
    player->ChangeIgnoreStrategicResourceLevied(m_Ignore ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23cfbe0
const char* AdjustDistrictAddNavalUnit::GetTypeName() { return "EFFECT_DISTRICT_ADD_NAVAL_UNIT"; }

// Linux XP2 RVA 0x23cfbf0
void AdjustDistrictAddNavalUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234c290
const char* AdjustFlatBonus::GetTypeName() { return "EFFECT_ADJUST_FLAT_BONUS"; }

// Linux XP2 RVA 0x234c2a0
void AdjustFlatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d3180
const char* AdjustPlayerCapital::GetTypeName() { return "EFFECT_ADJUST_PLAYER_CAPITAL"; }

// Linux XP2 RVA 0x23d3190
void AdjustPlayerCapital::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234e280
const char* AdjustPlayerCityTiles::GetTypeName() { return "EFFECT_ADJUST_PLAYER_CITY_TILES"; }

// Linux XP2 RVA 0x234e290
void AdjustPlayerCityTiles::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d3b50
const char* AdjustPlayerGreatPersonFavorModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GREATPERSON_FAVOR_MODIFIER"; }

// Linux XP2 RVA 0x23d3b60
void AdjustPlayerGreatPersonFavorModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d3c60
const char* AdjustPlayerHealingFromDispersal::GetTypeName() { return "EFFECT_ADJUST_PLAYER_HEALING_FROM_DISPERSAL"; }

// Linux XP2 RVA 0x23d3c70
void AdjustPlayerHealingFromDispersal::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d6b40
const char* AdjustSettledForeignContinentUnitClass::GetTypeName() { return "EFFECT_SETTLED_FOREIGN_CONTINENT_UNIT_CLASS"; }

// Linux XP2 RVA 0x23d6b50
void AdjustSettledForeignContinentUnitClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d8010
const char* AdjustUnitIgnoreStrategicResourceLevied::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_STRATEGIC_RESOURCE_LEVIED"; }

// Linux XP2 RVA 0x23d8020
void AdjustUnitIgnoreStrategicResourceLevied::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a96c0
const char* AdjustUnitPillageDistrictModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PILLAGE_DISTRICT_MODIFIER"; }

// Linux XP2 RVA 0x23a96d0
void AdjustUnitPillageDistrictModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a9800
const char* AdjustUnitPillageImprovementModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PILLAGE_IMPROVEMENT_MODIFIER"; }

// Linux XP2 RVA 0x23a9810
void AdjustUnitPillageImprovementModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23dc820
const char* FoundForeignContinentCityTradeRouteCapacity::GetTypeName() { return "EFFECT_GRANT_FOUND_FOREIGN_CITY_TRADE_ROUTE_CAPACITY"; }

// Linux XP2 RVA 0x23dc830
void FoundForeignContinentCityTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x23dc930
const char* GoldenAgeTradeRouteCapacity::GetTypeName() { return "EFFECT_GRANT_GOLDEN_AGE_TRADE_ROUTE_CAPACITY"; }

// Linux XP2 RVA 0x23dc940
void GoldenAgeTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x236a090
const char* GrantCombatAdjacency::GetTypeName() { return "EFFECT_GRANT_COMBAT_ADJACENCY"; }

// Linux XP2 RVA 0x236a0a0
void GrantCombatAdjacency::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23dcdf0
const char* GrantInfluenceTokenLevyMilitary::GetTypeName() { return "EFFECT_GRANT_INFLUENCE_TOKEN_LEVY_MILITARY"; }

// Linux XP2 RVA 0x23dce00
void GrantInfluenceTokenLevyMilitary::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

} // namespace GameEffects::Effects
