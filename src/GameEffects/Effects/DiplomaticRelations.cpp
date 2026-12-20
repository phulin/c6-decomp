#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/DiplomaticRelations.hpp"

#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameEffects/TypeInfo.hpp"

#include <algorithm>
#include <cmath>
#include <memory>
#include <string>
#include <utility>

namespace Simulation::Diplomacy {
namespace {
Int negate(Int value) { return static_cast<Int>(0u - static_cast<Id>(value)); }
}
} // namespace Simulation::Diplomacy

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dd500
bool PlayerAdjustFavorFromDelegations::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23dd580
bool PlayerAdjustFavorFromDelegations::Apply(PlayerReference player) {
    player->EditDiplomacy()->ChangeFavorPerDelegation(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23dd5a0
bool PlayerAdjustFavorFromDelegations::Remove(PlayerReference player) {
    player->EditDiplomacy()->ChangeFavorPerDelegation(Simulation::Diplomacy::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23dd5e0
bool PlayerAdjustFavorFromEmbassies::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23dd660
bool PlayerAdjustFavorFromEmbassies::Apply(PlayerReference player) {
    player->EditDiplomacy()->ChangeFavorPerEmbassy(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23dd680
bool PlayerAdjustFavorFromEmbassies::Remove(PlayerReference player) {
    player->EditDiplomacy()->ChangeFavorPerEmbassy(Simulation::Diplomacy::negate(m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234e5d0
bool AdjustPlayerEnforceBorders::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bEnable = args.GetBooleanValue("Enable", true);
    return true;
}

// Linux XP2 RVA 0x234e640
bool AdjustPlayerEnforceBorders::Apply(PlayerReference player) {
    player->EditDiplomacy()->SetCanEnforceBorders(m_bEnable);
    return true;
}

// Linux XP2 RVA 0x234e660
bool AdjustPlayerEnforceBorders::Remove(PlayerReference player) {
    player->EditDiplomacy()->SetCanEnforceBorders(!m_bEnable);
    return true;
}

// Linux XP2 RVA 0x23ce0d0
bool AdjustBlockEntryUnitType::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eUnitType = static_cast<GameCore::UnitTypes>(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23ce140
bool AdjustBlockEntryUnitType::Apply(PlayerReference player) {
    player->EditDiplomacy()->SetBlockedEntry(int(m_eUnitType), true);
    return true;
}

// Linux XP2 RVA 0x23ce160
bool AdjustBlockEntryUnitType::Remove(PlayerReference player) {
    player->EditDiplomacy()->SetBlockedEntry(int(m_eUnitType), false);
    return true;
}

// Linux XP2 RVA 0x23ce180
bool AdjustBlockEntryUnitType::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234f690
bool AdjustPlayerOtherGovernmentIntolerance::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iOtherGovernmentIntoleranceMod1 = GameCore::FixedPoint::AsInt(args.GetNumericValue("IntoleranceMultiplier", 256));
    m_iOtherGovernmentIntoleranceMod2 = GameCore::FixedPoint::AsInt(args.GetNumericValue("SameEraIntoleranceFlatBonus", 0));
    return true;
}

// Linux XP2 RVA 0x234f760
bool AdjustPlayerOtherGovernmentIntolerance::Apply(PlayerReference player) {
    player->EditCulture()->ChangeOtherGovernmentIntoleranceMultiplier(m_iOtherGovernmentIntoleranceMod1);
    player->EditCulture()->ChangeOtherGovernmentIntoleranceModifier(m_iOtherGovernmentIntoleranceMod2);
    return true;
}

// Linux XP2 RVA 0x234f7a0
bool AdjustPlayerOtherGovernmentIntolerance::Remove(PlayerReference player) {
    player->EditCulture()->ChangeOtherGovernmentIntoleranceMultiplier(Simulation::Diplomacy::negate(m_iOtherGovernmentIntoleranceMod1));
    player->EditCulture()->ChangeOtherGovernmentIntoleranceModifier(Simulation::Diplomacy::negate(m_iOtherGovernmentIntoleranceMod2));
    return true;
}

// Linux XP2 RVA 0x25911e0
AdjustPlayerWarmongerMultiplier::AdjustPlayerWarmongerMultiplier() = default;

// Linux XP2 RVA 0x23a83e0
bool AdjustPlayerWarmongerMultiplier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_amount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 256)).AsFloat();
    return true;
}

// Linux XP2 RVA 0x23a8470
bool AdjustPlayerWarmongerMultiplier::Apply(PlayerReference player) {
    player->EditDiplomacy()->SetWarmongerScalingMultiplier(m_amount.GetRaw());
    return true;
}

// Linux XP2 RVA 0x23a84b0
bool AdjustPlayerWarmongerMultiplier::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x23a84c0
bool AdjustPlayerWarmongerMultiplier::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x234dfe0
bool AdjustPlayerAlliedWarWarmongerDiscount::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Discount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Discount", 0));
    return true;
}

// Linux XP2 RVA 0x234e060
bool AdjustPlayerAlliedWarWarmongerDiscount::Apply(PlayerReference player) {
    player->EditDiplomacy()->ChangeAlliedWarWarmongerDiscount(m_Discount);
    return true;
}

// Linux XP2 RVA 0x234e080
bool AdjustPlayerAlliedWarWarmongerDiscount::Remove(PlayerReference player) {
    player->EditDiplomacy()->ChangeAlliedWarWarmongerDiscount(Simulation::Diplomacy::negate(m_Discount));
    return true;
}

// Linux XP2 RVA 0x234f1a0
bool AdjustPlayerJointWarExperience::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Range = GameCore::FixedPoint::AsInt(args.GetNumericValue("Range", 0));
    return true;
}

// Linux XP2 RVA 0x234f220
bool AdjustPlayerJointWarExperience::Apply(PlayerReference player) {
    player->EditDiplomacy()->ChangeJointWarExperienceRange(m_Range);
    return true;
}

// Linux XP2 RVA 0x234f240
bool AdjustPlayerJointWarExperience::Remove(PlayerReference player) {
    player->EditDiplomacy()->ChangeJointWarExperienceRange(Simulation::Diplomacy::negate(m_Range));
    return true;
}

// Linux XP2 RVA 0x234f280
bool AdjustPlayerJointWarPlunder::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Multiplier = GameCore::FixedPoint::AsInt(args.GetNumericValue("Multiplier", 0));
    return true;
}

// Linux XP2 RVA 0x234f300
bool AdjustPlayerJointWarPlunder::Apply(PlayerReference player) {
    player->EditDiplomacy()->ChangeJointWarPlunderMultiplier(m_Multiplier);
    return true;
}

// Linux XP2 RVA 0x234f320
bool AdjustPlayerJointWarPlunder::Remove(PlayerReference player) {
    player->EditDiplomacy()->ChangeJointWarPlunderMultiplier(Simulation::Diplomacy::negate(m_Multiplier));
    return true;
}

// Linux XP2 RVA 0x234f440
bool AdjustPlayerMaxWarmongerPercent::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_MaxPercent = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxPercent", 0));
    return true;
}

// Linux XP2 RVA 0x234f4c0
bool AdjustPlayerMaxWarmongerPercent::Apply(PlayerReference player) {
    player->EditDiplomacy()->SetMaxWarmongerPercent(m_MaxPercent);
    return true;
}

// Linux XP2 RVA 0x234f4e0
bool AdjustPlayerMaxWarmongerPercent::Remove(PlayerReference player) {
    player->EditDiplomacy()->SetMaxWarmongerPercent(0);
    return true;
}

// Linux XP2 RVA 0x235c460
bool AdjustWarWeariness::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bEnemy = args.GetBooleanValue("Enemy", false);
    m_bDomestic = args.GetBooleanValue("Domestic", false);
    m_bOverall = args.GetBooleanValue("Overall", false);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x235c560
bool AdjustWarWeariness::Apply(PlayerReference player) {
    if (m_bEnemy) player->EditDiplomacy()->ChangeEnemyWarWearinessMultiplier(m_iAmount);
    else if (m_bDomestic) player->EditDiplomacy()->ChangeDomesticWarWearinessMultiplier(m_iAmount);
    else if (m_bOverall) player->EditDiplomacy()->ChangeOverallWarWearinessMultiplier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x235c5c0
bool AdjustWarWeariness::Remove(PlayerReference player) {
    if (m_bEnemy) player->EditDiplomacy()->ChangeEnemyWarWearinessMultiplier(Simulation::Diplomacy::negate(m_iAmount));
    else if (m_bDomestic) player->EditDiplomacy()->ChangeDomesticWarWearinessMultiplier(Simulation::Diplomacy::negate(m_iAmount));
    else if (m_bOverall) player->EditDiplomacy()->ChangeOverallWarWearinessMultiplier(Simulation::Diplomacy::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23a5720
bool AdjustPlayerAlliancePointsForCommonEnemyModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_AlliancePoints = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a57a0
bool AdjustPlayerAlliancePointsForCommonEnemyModifier::Apply(PlayerReference player) {
    player->EditDiplomacy()->ChangeAlliancePointsForCommonEnemyModifier(m_AlliancePoints);
    return true;
}

// Linux XP2 RVA 0x23a57c0
bool AdjustPlayerAlliancePointsForCommonEnemyModifier::Remove(PlayerReference player) {
    player->EditDiplomacy()->ChangeAlliancePointsForCommonEnemyModifier(Simulation::Diplomacy::negate(m_AlliancePoints));
    return true;
}

// Linux XP2 RVA 0x23a5800
bool AdjustPlayerAlliancePointsForModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_AlliancePoints = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a5880
bool AdjustPlayerAlliancePointsForModifier::Apply(PlayerReference player) {
    player->EditDiplomacy()->ChangeAlliancePointsModifier(m_AlliancePoints);
    return true;
}

// Linux XP2 RVA 0x23a58a0
bool AdjustPlayerAlliancePointsForModifier::Remove(PlayerReference player) {
    player->EditDiplomacy()->ChangeAlliancePointsModifier(Simulation::Diplomacy::negate(m_AlliancePoints));
    return true;
}

// Linux XP2 RVA 0x23a58e0
bool AdjustPlayerAlliancePointsForTradeModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_AlliancePoints = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a5960
bool AdjustPlayerAlliancePointsForTradeModifier::Apply(PlayerReference player) {
    player->EditDiplomacy()->ChangeAlliancePointsForTradeModifier(m_AlliancePoints);
    return true;
}

// Linux XP2 RVA 0x23a5980
bool AdjustPlayerAlliancePointsForTradeModifier::Remove(PlayerReference player) {
    player->EditDiplomacy()->ChangeAlliancePointsForTradeModifier(Simulation::Diplomacy::negate(m_AlliancePoints));
    return true;
}

// Linux XP2 RVA 0x23d1510
bool AdjustGrievanceDecay::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d1590
bool AdjustGrievanceDecay::Apply(PlayerReference player) {
    player->EditDiplomacy()->ChangeGrievanceDecayModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d15b0
bool AdjustGrievanceDecay::Remove(PlayerReference player) {
    player->EditDiplomacy()->ChangeGrievanceDecayModifier(Simulation::Diplomacy::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d15d0
bool AdjustGrievanceDecay::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d1620
bool AdjustGrievanceGeneration::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d16a0
bool AdjustGrievanceGeneration::Apply(PlayerReference player) {
    player->EditDiplomacy()->ChangeGrievanceGenerationModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d16c0
bool AdjustGrievanceGeneration::Remove(PlayerReference player) {
    player->EditDiplomacy()->ChangeGrievanceGenerationModifier(Simulation::Diplomacy::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d16e0
bool AdjustGrievanceGeneration::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23dc750
bool DisableGrievanceDecay::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Disable = args.GetBooleanValue("Disable", true);
    return true;
}

// Linux XP2 RVA 0x23dc7c0
bool DisableGrievanceDecay::Apply(PlayerReference player) {
    player->EditDiplomacy()->SetGrievanceDecayDisabled(m_Disable);
    return true;
}

// Linux XP2 RVA 0x23dc7e0
bool DisableGrievanceDecay::Remove(PlayerReference player) {
    player->EditDiplomacy()->SetGrievanceDecayDisabled(!m_Disable);
    return true;
}

// Linux XP2 RVA 0x23dc810
bool DisableGrievanceDecay::SupportsRemove() const {
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa1f0
bool AlliancePlayerCultureSharingWithAlly::Initialize(const EffectParameters& parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23aa2d0
bool AlliancePlayerCultureSharingWithAlly::Apply(PlayerReference first, PlayerReference second) {
    first->EditDiplomacy()->SetAllianceCultureMultiplier(m_Amount);
    second->EditDiplomacy()->SetAllianceCultureMultiplier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23aa310
bool AlliancePlayerCultureSharingWithAlly::Remove(PlayerReference first, PlayerReference second) {
    first->EditDiplomacy()->SetAllianceCultureMultiplier(0);
    second->EditDiplomacy()->SetAllianceCultureMultiplier(0);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa360
bool AlliancePlayerEnvoyPointsPerAllyTributary::Initialize(const EffectParameters& parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23aa440
bool AlliancePlayerEnvoyPointsPerAllyTributary::Apply(PlayerReference first, PlayerReference second) {
    first->EditDiplomacy()->SetAllianceEnvoysIncrease(m_Amount);
    second->EditDiplomacy()->SetAllianceEnvoysIncrease(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23aa480
bool AlliancePlayerEnvoyPointsPerAllyTributary::Remove(PlayerReference first, PlayerReference second) {
    first->EditDiplomacy()->SetAllianceEnvoysIncrease(0);
    second->EditDiplomacy()->SetAllianceEnvoysIncrease(0);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa4d0
bool AlliancePlayerReligiousPressure::Initialize(const EffectParameters& parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23aa5b0
bool AlliancePlayerReligiousPressure::Apply(PlayerReference first, PlayerReference second) {
    first->EditDiplomacy()->SetAllianceReligiousPressureIncrease(m_Amount);
    second->EditDiplomacy()->SetAllianceReligiousPressureIncrease(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23aa5f0
bool AlliancePlayerReligiousPressure::Remove(PlayerReference first, PlayerReference second) {
    first->EditDiplomacy()->SetAllianceReligiousPressureIncrease(0);
    second->EditDiplomacy()->SetAllianceReligiousPressureIncrease(0);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa640
bool AlliancePlayerResearchAgreement::Initialize(const EffectParameters& parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    auto* game = Simulation::Diplomacy::ActiveGame();
    auto* relations = game ? Simulation::Diplomacy::Relations(*game) : nullptr;
    if (!relations) return false;
    m_Amount = relations->speed.AdjustForGameSpeed(
        GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0)), 0xafc894aa);
    return true;
}

// Linux XP2 RVA 0x23aa730
bool AlliancePlayerResearchAgreement::Apply(PlayerReference first, PlayerReference second) {
    first->EditDiplomacy()->SetAllianceResearchTurns(m_Amount);
    second->EditDiplomacy()->SetAllianceResearchTurns(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23aa770
bool AlliancePlayerResearchAgreement::Remove(PlayerReference first, PlayerReference second) {
    first->EditDiplomacy()->SetAllianceResearchTurns(0);
    second->EditDiplomacy()->SetAllianceResearchTurns(0);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa7c0
bool AlliancePlayerScienceForAllyTechs::Initialize(const EffectParameters& parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23aa8a0
bool AlliancePlayerScienceForAllyTechs::Apply(PlayerReference first, PlayerReference second) {
    first->EditDiplomacy()->SetAllianceScienceMultiplier(m_Amount);
    second->EditDiplomacy()->SetAllianceScienceMultiplier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23aa8e0
bool AlliancePlayerScienceForAllyTechs::Remove(PlayerReference first, PlayerReference second) {
    first->EditDiplomacy()->SetAllianceScienceMultiplier(0);
    second->EditDiplomacy()->SetAllianceScienceMultiplier(0);
    return true;
}

// Linux XP2 RVA 0x23aa930
bool AlliancePlayerTourismSharingWithAlly::Initialize(const EffectParameters& parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23aaa10
bool AlliancePlayerTourismSharingWithAlly::Apply(PlayerReference first, PlayerReference second) {
    auto* a = first->EditDiplomacy();
    auto* b = second->EditDiplomacy();
    auto* firstTourism = a && a->state ? a->state->tourism.at(a->player) : nullptr;
    auto* secondTourism = b && b->state ? b->state->tourism.at(b->player) : nullptr;
    if (!firstTourism || !secondTourism) return false;
    firstTourism->SetAllianceTourismMultiplier(m_Amount);
    secondTourism->SetAllianceTourismMultiplier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23aaa50
bool AlliancePlayerTourismSharingWithAlly::Remove(PlayerReference first, PlayerReference second) {
    auto* a = first->EditDiplomacy();
    auto* b = second->EditDiplomacy();
    auto* firstTourism = a && a->state ? a->state->tourism.at(a->player) : nullptr;
    auto* secondTourism = b && b->state ? b->state->tourism.at(b->player) : nullptr;
    if (!firstTourism || !secondTourism) return false;
    firstTourism->SetAllianceTourismMultiplier(0);
    secondTourism->SetAllianceTourismMultiplier(0);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aaaa0
bool AlliancePlayerFaithIncomeFromAllyReligion::Initialize(const EffectParameters& parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23aab80
bool AlliancePlayerFaithIncomeFromAllyReligion::Apply(PlayerReference first, PlayerReference second) {
    first->EditDiplomacy()->SetAllianceFaithFromCitizens(m_Amount);
    second->EditDiplomacy()->SetAllianceFaithFromCitizens(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23aabc0
bool AlliancePlayerFaithIncomeFromAllyReligion::Remove(PlayerReference first, PlayerReference second) {
    first->EditDiplomacy()->SetAllianceFaithFromCitizens(0);
    second->EditDiplomacy()->SetAllianceFaithFromCitizens(0);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce080
const char* AdjustBlockEntryUnitType::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BLOCK_UNIT_ENTRY"; }

// Linux XP2 RVA 0x23ce090
void AdjustBlockEntryUnitType::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("UnitType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
}

// Linux XP2 RVA 0x23d14d0
const char* AdjustGrievanceDecay::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GRIEVANCE_DECAY"; }

// Linux XP2 RVA 0x23d14e0
void AdjustGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x23d15e0
const char* AdjustGrievanceGeneration::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GRIEVANCE_GENERATION"; }

// Linux XP2 RVA 0x23d15f0
void AdjustGrievanceGeneration::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x23a5700
const char* AdjustPlayerAlliancePointsForCommonEnemyModifier::GetTypeName() { return "EFFECT_ADJUST_ALLIANCE_POINTS_FOR_COMMON_ENEMY_MODIFIER"; }

// Linux XP2 RVA 0x23a5710
void AdjustPlayerAlliancePointsForCommonEnemyModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a57e0
const char* AdjustPlayerAlliancePointsForModifier::GetTypeName() { return "EFFECT_ADJUST_ALLIANCE_POINTS_FOR_MODIFIER"; }

// Linux XP2 RVA 0x23a57f0
void AdjustPlayerAlliancePointsForModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a58c0
const char* AdjustPlayerAlliancePointsForTradeModifier::GetTypeName() { return "EFFECT_ADJUST_ALLIANCE_POINTS_FOR_TRADE_MODIFIER"; }

// Linux XP2 RVA 0x23a58d0
void AdjustPlayerAlliancePointsForTradeModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234dfc0
const char* AdjustPlayerAlliedWarWarmongerDiscount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALLIED_WAR_DISCOUNT"; }

// Linux XP2 RVA 0x234dfd0
void AdjustPlayerAlliedWarWarmongerDiscount::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234e5b0
const char* AdjustPlayerEnforceBorders::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ENFORCE_BORDERS"; }

// Linux XP2 RVA 0x234e5c0
void AdjustPlayerEnforceBorders::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234f180
const char* AdjustPlayerJointWarExperience::GetTypeName() { return "EFFECT_ADJUST_PLAYER_JOINTWAR_EXPERIENCE"; }

// Linux XP2 RVA 0x234f190
void AdjustPlayerJointWarExperience::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234f260
const char* AdjustPlayerJointWarPlunder::GetTypeName() { return "EFFECT_ADJUST_PLAYER_JOINTWAR_PLUNDER"; }

// Linux XP2 RVA 0x234f270
void AdjustPlayerJointWarPlunder::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234f420
const char* AdjustPlayerMaxWarmongerPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_MAX_WARMONGER_PERCENT"; }

// Linux XP2 RVA 0x234f430
void AdjustPlayerMaxWarmongerPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234f670
const char* AdjustPlayerOtherGovernmentIntolerance::GetTypeName() { return "EFFECT_ADJUST_PLAYER_OTHER_GOVERNMENT_INTOLERANCE"; }

// Linux XP2 RVA 0x234f680
void AdjustPlayerOtherGovernmentIntolerance::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a83c0
const char* AdjustPlayerWarmongerMultiplier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_WARMONGER_MULTIPLIER"; }

// Linux XP2 RVA 0x23a83d0
void AdjustPlayerWarmongerMultiplier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235c440
const char* AdjustWarWeariness::GetTypeName() { return "EFFECT_ADJUST_WAR_WEARINESS"; }

// Linux XP2 RVA 0x235c450
void AdjustWarWeariness::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23aa1d0
const char* AlliancePlayerCultureSharingWithAlly::GetTypeName() { return "EFFECT_ALLIANCE_CULTURE_SHARING"; }

// Linux XP2 RVA 0x23aa1e0
void AlliancePlayerCultureSharingWithAlly::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23aa340
const char* AlliancePlayerEnvoyPointsPerAllyTributary::GetTypeName() { return "EFFECT_ALLIANCE_ENVOY_POINTS_FROM_ALLY_TRIBUTARIES"; }

// Linux XP2 RVA 0x23aa350
void AlliancePlayerEnvoyPointsPerAllyTributary::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23aaa80
const char* AlliancePlayerFaithIncomeFromAllyReligion::GetTypeName() { return "EFFECT_ALLIANCE_YIELD_INCOME_FROM_ALLY_RELIGION"; }

// Linux XP2 RVA 0x23aaa90
void AlliancePlayerFaithIncomeFromAllyReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23aa4b0
const char* AlliancePlayerReligiousPressure::GetTypeName() { return "EFFECT_ALLIANCE_PRESSURE_FROM_NO_ALLY_RELIGION"; }

// Linux XP2 RVA 0x23aa4c0
void AlliancePlayerReligiousPressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23aa620
const char* AlliancePlayerResearchAgreement::GetTypeName() { return "EFFECT_ALLIANCE_RESEARCH_AGREEMENT"; }

// Linux XP2 RVA 0x23aa630
void AlliancePlayerResearchAgreement::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23aa7a0
const char* AlliancePlayerScienceForAllyTechs::GetTypeName() { return "EFFECT_ALLIANCE_SCIENCE_SHARING"; }

// Linux XP2 RVA 0x23aa7b0
void AlliancePlayerScienceForAllyTechs::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23aa910
const char* AlliancePlayerTourismSharingWithAlly::GetTypeName() { return "EFFECT_ALLIANCE_TOURISM_SHARING"; }

// Linux XP2 RVA 0x23aa920
void AlliancePlayerTourismSharingWithAlly::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23dc710
const char* DisableGrievanceDecay::GetTypeName() { return "EFFECT_DISABLE_PLAYER_GRIEVANCE_DECAY"; }

// Linux XP2 RVA 0x23dc720
void DisableGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Disable")
        .ArgumentType("bool")
        .IsRequired();
}

// Linux XP2 RVA 0x23dd4e0
const char* PlayerAdjustFavorFromDelegations::GetTypeName() { return "EFFECT_PLAYER_ADJUST_FAVOR_FROM_DELEGATIONS"; }

// Linux XP2 RVA 0x23dd4f0
void PlayerAdjustFavorFromDelegations::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23dd5c0
const char* PlayerAdjustFavorFromEmbassies::GetTypeName() { return "EFFECT_PLAYER_ADJUST_FAVOR_FROM_EMBASSIES"; }

// Linux XP2 RVA 0x23dd5d0
void PlayerAdjustFavorFromEmbassies::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
