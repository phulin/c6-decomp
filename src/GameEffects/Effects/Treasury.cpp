#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/Effects/Treasury.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Manager.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234dc40
bool AdjustMultiplyTreasury::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234dcd0
bool AdjustMultiplyTreasury::Apply(PlayerReference player) {
    player->EditTreasury()->MultiplyGoldBalance(m_Amount.GetRaw());
    return false;
}

// Linux XP2 RVA 0x234dd10
bool AdjustMultiplyTreasury::Remove(PlayerReference) {
    return false;
}

// Linux XP2 RVA 0x234dd20
bool AdjustMultiplyTreasury::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x234eaa0
bool AdjustPlayerGoldInterestPercent::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Percent = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Percent", 0));
    return true;
}

// Linux XP2 RVA 0x234eb30
bool AdjustPlayerGoldInterestPercent::Apply(PlayerReference player) {
    player->EditTreasury()->ChangeGoldInterestPercent(m_Percent.GetRaw());
    return true;
}

// Linux XP2 RVA 0x234eb70
bool AdjustPlayerGoldInterestPercent::Remove(PlayerReference player) {
    player->EditTreasury()->ChangeGoldInterestPercent((-m_Percent).GetRaw());
    return true;
}

// Linux XP2 RVA 0x234cd40
bool AdjustGoldDispersal::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_improvement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("Improvement", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    m_amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234ce00
bool AdjustGoldDispersal::Apply(PlayerReference player) {
    if (int(m_improvement) != -1)
        player->EditTreasury()->ChangeGoldDispersalForImprovement(int(m_improvement), GameCore::FixedPoint(m_amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x234ce50
bool AdjustGoldDispersal::Remove(PlayerReference player) {
    if (int(m_improvement) != -1)
        player->EditTreasury()->ChangeGoldDispersalForImprovement(int(m_improvement), GameCore::FixedPoint(-m_amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x2359540
bool AdjustUnitMaintenanceDiscount::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23595c0
bool AdjustUnitMaintenanceDiscount::Apply(PlayerReference player) {
    player->EditTreasury()->ChangeMaintDiscountPerUnit(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23595e0
bool AdjustUnitMaintenanceDiscount::Remove(PlayerReference player) {
    player->EditTreasury()->ChangeMaintDiscountPerUnit(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a9e90
bool AdjustWMDMaintenanceModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a9f10
bool AdjustWMDMaintenanceModifier::Apply(PlayerReference player) {
    player->EditTreasury()->ChangeMaintDiscountPerWMDModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a9f30
bool AdjustWMDMaintenanceModifier::Remove(PlayerReference player) {
    player->EditTreasury()->ChangeMaintDiscountPerWMDModifier(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x2351ea0
bool AdjustPlayerUnitUpgradeDiscountPercent::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2351f20
bool AdjustPlayerUnitUpgradeDiscountPercent::Apply(PlayerReference player) {
    player->EditTreasury()->ChangeUnitUpgradeDiscountPercent(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2351f40
bool AdjustPlayerUnitUpgradeDiscountPercent::Remove(PlayerReference player) {
    player->EditTreasury()->ChangeUnitUpgradeDiscountPercent(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d3d60
bool AdjustPlayerLeviedUnitUpgradeDiscountPercent::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d3de0
bool AdjustPlayerLeviedUnitUpgradeDiscountPercent::Apply(PlayerReference player) {
    player->EditTreasury()->ChangeLeviedUnitUpgradeDiscountPercent(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d3e00
bool AdjustPlayerLeviedUnitUpgradeDiscountPercent::Remove(PlayerReference player) {
    player->EditTreasury()->ChangeLeviedUnitUpgradeDiscountPercent(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234cd20
const char* AdjustGoldDispersal::GetTypeName() { return "EFFECT_ADJUST_GOLD_DISPERSAL"; }

// Linux XP2 RVA 0x234cd30
void AdjustGoldDispersal::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234dc20
const char* AdjustMultiplyTreasury::GetTypeName() { return "EFFECT_ADJUST_MULTIPLY_TREASURY"; }

// Linux XP2 RVA 0x234dc30
void AdjustMultiplyTreasury::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234ea80
const char* AdjustPlayerGoldInterestPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOLD_INTEREST_PERCENT"; }

// Linux XP2 RVA 0x234ea90
void AdjustPlayerGoldInterestPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d3d40
const char* AdjustPlayerLeviedUnitUpgradeDiscountPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_LEVIED_UNIT_UPGRADE_DISCOUNT_PERCENT"; }

// Linux XP2 RVA 0x23d3d50
void AdjustPlayerLeviedUnitUpgradeDiscountPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2351e80
const char* AdjustPlayerUnitUpgradeDiscountPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_UPGRADE_DISCOUNT_PERCENT"; }

// Linux XP2 RVA 0x2351e90
void AdjustPlayerUnitUpgradeDiscountPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2359520
const char* AdjustUnitMaintenanceDiscount::GetTypeName() { return "EFFECT_ADJUST_UNIT_MAINTENANCE_DISCOUNT"; }

// Linux XP2 RVA 0x2359530
void AdjustUnitMaintenanceDiscount::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a9e70
const char* AdjustWMDMaintenanceModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_WMD_MAINTENANCE_MODIFIER"; }

// Linux XP2 RVA 0x23a9e80
void AdjustWMDMaintenanceModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
