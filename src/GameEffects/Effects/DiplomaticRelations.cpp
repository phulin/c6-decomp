#include "GameEffects/Effects/DiplomaticRelations.hpp"

#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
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
bool AdjustPlayerEnforceBorders::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x234e640
bool AdjustPlayerEnforceBorders::Apply(GameCore::Player::Diplomacy& target) const {
    target.SetCanEnforceBorders(enable);
    return true;
}

// Linux XP2 RVA 0x234e660
bool AdjustPlayerEnforceBorders::Remove(GameCore::Player::Diplomacy& target) const {
    target.SetCanEnforceBorders(!enable);
    return true;
}

// Linux XP2 RVA 0x23ce0d0
bool AdjustBlockEntryUnitType::Initialize(Simulation::Diplomacy::Int unit) {
    unit_type = unit;
    return true;
}

// Linux XP2 RVA 0x23ce140
bool AdjustBlockEntryUnitType::Apply(GameCore::Player::Diplomacy& target) const {
    target.SetBlockedEntry(unit_type, true);
    return true;
}

// Linux XP2 RVA 0x23ce160
bool AdjustBlockEntryUnitType::Remove(GameCore::Player::Diplomacy& target) const {
    target.SetBlockedEntry(unit_type, false);
    return true;
}

// Linux XP2 RVA 0x23ce180
bool AdjustBlockEntryUnitType::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234f690
bool AdjustPlayerOtherGovernmentIntolerance::Initialize(Simulation::Diplomacy::Int multiplier_q8, Simulation::Diplomacy::Int flat_bonus_q8) {
    multiplier = Simulation::PlayerEffects::AsInt(multiplier_q8);
    flat_bonus = Simulation::PlayerEffects::AsInt(flat_bonus_q8);
    return true;
}

// Linux XP2 RVA 0x234f760
bool AdjustPlayerOtherGovernmentIntolerance::Apply(GameCore::Player::Culture& target) const {
    target.ChangeOtherGovernmentIntoleranceMultiplier(multiplier);
    target.ChangeOtherGovernmentIntoleranceModifier(flat_bonus);
    return true;
}

// Linux XP2 RVA 0x234f7a0
bool AdjustPlayerOtherGovernmentIntolerance::Remove(GameCore::Player::Culture& target) const {
    target.ChangeOtherGovernmentIntoleranceMultiplier(Simulation::Diplomacy::negate(multiplier));
    target.ChangeOtherGovernmentIntoleranceModifier(Simulation::Diplomacy::negate(flat_bonus));
    return true;
}

// Linux XP2 RVA 0x25911e0
AdjustPlayerWarmongerMultiplier::AdjustPlayerWarmongerMultiplier() : amount_q8(0) {}

// Linux XP2 RVA 0x23a83e0
bool AdjustPlayerWarmongerMultiplier::Initialize(Simulation::Diplomacy::Int value_q8) {
    // AsFloat followed by assignment from float rounds to binary32. The
    // powers of two cancel, but 0x7fffffff rounds up and wraps on assignment.
    amount_q8 = Simulation::Diplomacy::Int(std::int64_t(static_cast<float>(value_q8)));
    return true;
}

// Linux XP2 RVA 0x23a8470
bool AdjustPlayerWarmongerMultiplier::Apply(GameCore::Player::Diplomacy& target) const {
    target.SetWarmongerScalingMultiplier(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a84b0
bool AdjustPlayerWarmongerMultiplier::Remove(GameCore::Player::Diplomacy&) const { return false; }

// Linux XP2 RVA 0x23a84c0
bool AdjustPlayerWarmongerMultiplier::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x234dfe0
bool AdjustPlayerAlliedWarWarmongerDiscount::Initialize(Simulation::Diplomacy::Int discount_q8) {
    discount = Simulation::PlayerEffects::AsInt(discount_q8);
    return true;
}

// Linux XP2 RVA 0x234e060
bool AdjustPlayerAlliedWarWarmongerDiscount::Apply(GameCore::Player::Diplomacy& target) const {
    target.ChangeAlliedWarWarmongerDiscount(discount);
    return true;
}

// Linux XP2 RVA 0x234e080
bool AdjustPlayerAlliedWarWarmongerDiscount::Remove(GameCore::Player::Diplomacy& target) const {
    target.ChangeAlliedWarWarmongerDiscount(Simulation::Diplomacy::negate(discount));
    return true;
}

// Linux XP2 RVA 0x234f1a0
bool AdjustPlayerJointWarExperience::Initialize(Simulation::Diplomacy::Int range_q8) {
    range = Simulation::PlayerEffects::AsInt(range_q8);
    return true;
}

// Linux XP2 RVA 0x234f220
bool AdjustPlayerJointWarExperience::Apply(GameCore::Player::Diplomacy& target) const {
    target.ChangeJointWarExperienceRange(range);
    return true;
}

// Linux XP2 RVA 0x234f240
bool AdjustPlayerJointWarExperience::Remove(GameCore::Player::Diplomacy& target) const {
    target.ChangeJointWarExperienceRange(Simulation::Diplomacy::negate(range));
    return true;
}

// Linux XP2 RVA 0x234f280
bool AdjustPlayerJointWarPlunder::Initialize(Simulation::Diplomacy::Int multiplier_q8) {
    multiplier = Simulation::PlayerEffects::AsInt(multiplier_q8);
    return true;
}

// Linux XP2 RVA 0x234f300
bool AdjustPlayerJointWarPlunder::Apply(GameCore::Player::Diplomacy& target) const {
    target.ChangeJointWarPlunderMultiplier(multiplier);
    return true;
}

// Linux XP2 RVA 0x234f320
bool AdjustPlayerJointWarPlunder::Remove(GameCore::Player::Diplomacy& target) const {
    target.ChangeJointWarPlunderMultiplier(Simulation::Diplomacy::negate(multiplier));
    return true;
}

// Linux XP2 RVA 0x234f440
bool AdjustPlayerMaxWarmongerPercent::Initialize(Simulation::Diplomacy::Int max_percent_q8) {
    max_percent = Simulation::PlayerEffects::AsInt(max_percent_q8);
    return true;
}

// Linux XP2 RVA 0x234f4c0
bool AdjustPlayerMaxWarmongerPercent::Apply(GameCore::Player::Diplomacy& target) const {
    target.SetMaxWarmongerPercent(max_percent);
    return true;
}

// Linux XP2 RVA 0x234f4e0
bool AdjustPlayerMaxWarmongerPercent::Remove(GameCore::Player::Diplomacy& target) const {
    target.SetMaxWarmongerPercent(0);
    return true;
}

// Linux XP2 RVA 0x235c460
bool AdjustWarWeariness::Initialize(Simulation::Diplomacy::Int amount_q8, bool vs_enemy, bool at_home, bool everywhere) {
    enemy = vs_enemy;
    domestic = at_home;
    overall = everywhere;
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x235c560
bool AdjustWarWeariness::Apply(GameCore::Player::Diplomacy& target) const {
    if (enemy) target.ChangeEnemyWarWearinessMultiplier(amount);
    else if (domestic) target.ChangeDomesticWarWearinessMultiplier(amount);
    else if (overall) target.ChangeOverallWarWearinessMultiplier(amount);
    return true;
}

// Linux XP2 RVA 0x235c5c0
bool AdjustWarWeariness::Remove(GameCore::Player::Diplomacy& target) const {
    if (enemy) target.ChangeEnemyWarWearinessMultiplier(Simulation::Diplomacy::negate(amount));
    else if (domestic) target.ChangeDomesticWarWearinessMultiplier(Simulation::Diplomacy::negate(amount));
    else if (overall) target.ChangeOverallWarWearinessMultiplier(Simulation::Diplomacy::negate(amount));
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
bool DisableGrievanceDecay::Initialize(bool value) {
    disable = value;
    return true;
}

// Linux XP2 RVA 0x23dc7c0
bool DisableGrievanceDecay::Apply(GameCore::Player::Diplomacy& target) const {
    target.SetGrievanceDecayDisabled(disable);
    return true;
}

// Linux XP2 RVA 0x23dc7e0
bool DisableGrievanceDecay::Remove(GameCore::Player::Diplomacy& target) const {
    target.SetGrievanceDecayDisabled(!disable);
    return true;
}

// Linux XP2 RVA 0x23dc810
bool DisableGrievanceDecay::SupportsRemove() const {
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa1f0
bool AlliancePlayerCultureSharingWithAlly::Initialize(Simulation::Diplomacy::Int amount_q8,
        std::shared_ptr<const void> context) {
    owner = std::move(context);
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23aa2d0
bool AlliancePlayerCultureSharingWithAlly::Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const {
    first.SetAllianceCultureMultiplier(amount);
    second.SetAllianceCultureMultiplier(amount);
    return true;
}

// Linux XP2 RVA 0x23aa310
bool AlliancePlayerCultureSharingWithAlly::Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const {
    first.SetAllianceCultureMultiplier(0);
    second.SetAllianceCultureMultiplier(0);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa360
bool AlliancePlayerEnvoyPointsPerAllyTributary::Initialize(Simulation::Diplomacy::Int amount_q8,
        std::shared_ptr<const void> context) {
    owner = std::move(context);
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23aa440
bool AlliancePlayerEnvoyPointsPerAllyTributary::Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const {
    first.SetAllianceEnvoysIncrease(amount);
    second.SetAllianceEnvoysIncrease(amount);
    return true;
}

// Linux XP2 RVA 0x23aa480
bool AlliancePlayerEnvoyPointsPerAllyTributary::Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const {
    first.SetAllianceEnvoysIncrease(0);
    second.SetAllianceEnvoysIncrease(0);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa4d0
bool AlliancePlayerReligiousPressure::Initialize(Simulation::Diplomacy::Int amount_q8,
        std::shared_ptr<const void> context) {
    owner = std::move(context);
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23aa5b0
bool AlliancePlayerReligiousPressure::Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const {
    first.SetAllianceReligiousPressureIncrease(amount);
    second.SetAllianceReligiousPressureIncrease(amount);
    return true;
}

// Linux XP2 RVA 0x23aa5f0
bool AlliancePlayerReligiousPressure::Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const {
    first.SetAllianceReligiousPressureIncrease(0);
    second.SetAllianceReligiousPressureIncrease(0);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa640
bool AlliancePlayerResearchAgreement::Initialize(const Simulation::Eras::Speed& speed, Simulation::Diplomacy::Int amount_q8,
        std::shared_ptr<const void> context) {
    owner = std::move(context);
    amount = speed.AdjustForGameSpeed(Simulation::PlayerEffects::AsInt(amount_q8), 0xafc894aa);
    return true;
}

// Linux XP2 RVA 0x23aa730
bool AlliancePlayerResearchAgreement::Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const {
    first.SetAllianceResearchTurns(amount);
    second.SetAllianceResearchTurns(amount);
    return true;
}

// Linux XP2 RVA 0x23aa770
bool AlliancePlayerResearchAgreement::Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const {
    first.SetAllianceResearchTurns(0);
    second.SetAllianceResearchTurns(0);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa7c0
bool AlliancePlayerScienceForAllyTechs::Initialize(Simulation::Diplomacy::Int amount_q8,
        std::shared_ptr<const void> context) {
    owner = std::move(context);
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23aa8a0
bool AlliancePlayerScienceForAllyTechs::Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const {
    first.SetAllianceScienceMultiplier(amount);
    second.SetAllianceScienceMultiplier(amount);
    return true;
}

// Linux XP2 RVA 0x23aa8e0
bool AlliancePlayerScienceForAllyTechs::Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const {
    first.SetAllianceScienceMultiplier(0);
    second.SetAllianceScienceMultiplier(0);
    return true;
}

// Linux XP2 RVA 0x23aa930
bool AlliancePlayerTourismSharingWithAlly::Initialize(Simulation::Diplomacy::Int amount_q8,
        std::shared_ptr<const void> context) {
    owner = std::move(context);
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23aaa10
bool AlliancePlayerTourismSharingWithAlly::Apply(Simulation::Tourism::Player& first, Simulation::Tourism::Player& second) const {
    first.SetAllianceTourismMultiplier(amount);
    second.SetAllianceTourismMultiplier(amount);
    return true;
}

// Linux XP2 RVA 0x23aaa50
bool AlliancePlayerTourismSharingWithAlly::Remove(Simulation::Tourism::Player& first, Simulation::Tourism::Player& second) const {
    first.SetAllianceTourismMultiplier(0);
    second.SetAllianceTourismMultiplier(0);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aaaa0
bool AlliancePlayerFaithIncomeFromAllyReligion::Initialize(Simulation::Diplomacy::Int amount_q8,
        std::shared_ptr<const void> context) {
    owner = std::move(context);
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23aab80
bool AlliancePlayerFaithIncomeFromAllyReligion::Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const {
    first.SetAllianceFaithFromCitizens(amount);
    second.SetAllianceFaithFromCitizens(amount);
    return true;
}

// Linux XP2 RVA 0x23aabc0
bool AlliancePlayerFaithIncomeFromAllyReligion::Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const {
    first.SetAllianceFaithFromCitizens(0);
    second.SetAllianceFaithFromCitizens(0);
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

// XP2 pending 0x25e7480
void AdjustBlockEntryUnitType::Construct() {
    /* XP2 assembly
    0x25e7480: push   rbx
    0x25e7481: mov    rbx,rdi
    0x25e7484: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e7489: mov    rax,QWORD PTR [rip+0x1528418]        # 3b0f8a8 <vtable for GameEffects::Effects::AdjustBlockEntryUnitType+0xb73c0>
    0x25e7490: add    rax,0x10
    0x25e7494: mov    QWORD PTR [rbx],rax
    0x25e7497: pop    rbx
    0x25e7498: ret
    */
    ::xp2::unimplemented(0x25e7480);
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

// XP2 pending 0x24926a0
void AdjustPlayerAlliedWarWarmongerDiscount::Construct() {
    /* XP2 assembly
    0x24926a0: push   rbx
    0x24926a1: mov    rbx,rdi
    0x24926a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24926a9: mov    rax,QWORD PTR [rip+0x1679e80]        # 3b0c530 <vtable for GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount+0xcdf18>
    0x24926b0: add    rax,0x10
    0x24926b4: mov    QWORD PTR [rbx],rax
    0x24926b7: pop    rbx
    0x24926b8: ret
    */
    ::xp2::unimplemented(0x24926a0);
}

// Linux XP2 RVA 0x234e5b0
const char* AdjustPlayerEnforceBorders::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ENFORCE_BORDERS"; }

// Linux XP2 RVA 0x234e5c0
void AdjustPlayerEnforceBorders::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24946e0
void AdjustPlayerEnforceBorders::Construct() {
    /* XP2 assembly
    0x24946e0: push   rbx
    0x24946e1: mov    rbx,rdi
    0x24946e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24946e9: mov    rax,QWORD PTR [rip+0x1677338]        # 3b0ba28 <vtable for GameEffects::Effects::AdjustPlayerEnforceBorders+0xcd050>
    0x24946f0: add    rax,0x10
    0x24946f4: mov    QWORD PTR [rbx],rax
    0x24946f7: pop    rbx
    0x24946f8: ret
    */
    ::xp2::unimplemented(0x24946e0);
}

// Linux XP2 RVA 0x234f180
const char* AdjustPlayerJointWarExperience::GetTypeName() { return "EFFECT_ADJUST_PLAYER_JOINTWAR_EXPERIENCE"; }

// Linux XP2 RVA 0x234f190
void AdjustPlayerJointWarExperience::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2497820
void AdjustPlayerJointWarExperience::Construct() {
    /* XP2 assembly
    0x2497820: push   rbx
    0x2497821: mov    rbx,rdi
    0x2497824: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2497829: mov    rax,QWORD PTR [rip+0x168a0c0]        # 3b218f0 <vtable for GameEffects::Effects::AdjustPlayerJointWarExperience+0xe2978>
    0x2497830: add    rax,0x10
    0x2497834: mov    QWORD PTR [rbx],rax
    0x2497837: pop    rbx
    0x2497838: ret
    */
    ::xp2::unimplemented(0x2497820);
}

// Linux XP2 RVA 0x234f260
const char* AdjustPlayerJointWarPlunder::GetTypeName() { return "EFFECT_ADJUST_PLAYER_JOINTWAR_PLUNDER"; }

// Linux XP2 RVA 0x234f270
void AdjustPlayerJointWarPlunder::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2497d80
void AdjustPlayerJointWarPlunder::Construct() {
    /* XP2 assembly
    0x2497d80: push   rbx
    0x2497d81: mov    rbx,rdi
    0x2497d84: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2497d89: mov    rax,QWORD PTR [rip+0x16772d0]        # 3b0f060 <vtable for GameEffects::Effects::AdjustPlayerJointWarPlunder+0xd0048>
    0x2497d90: add    rax,0x10
    0x2497d94: mov    QWORD PTR [rbx],rax
    0x2497d97: pop    rbx
    0x2497d98: ret
    */
    ::xp2::unimplemented(0x2497d80);
}

// Linux XP2 RVA 0x234f420
const char* AdjustPlayerMaxWarmongerPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_MAX_WARMONGER_PERCENT"; }

// Linux XP2 RVA 0x234f430
void AdjustPlayerMaxWarmongerPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2498840
void AdjustPlayerMaxWarmongerPercent::Construct() {
    /* XP2 assembly
    0x2498840: push   rbx
    0x2498841: mov    rbx,rdi
    0x2498844: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2498849: mov    rax,QWORD PTR [rip+0x1688f38]        # 3b21788 <vtable for GameEffects::Effects::AdjustPlayerMaxWarmongerPercent+0xe2630>
    0x2498850: add    rax,0x10
    0x2498854: mov    QWORD PTR [rbx],rax
    0x2498857: pop    rbx
    0x2498858: ret
    */
    ::xp2::unimplemented(0x2498840);
}

// Linux XP2 RVA 0x234f670
const char* AdjustPlayerOtherGovernmentIntolerance::GetTypeName() { return "EFFECT_ADJUST_PLAYER_OTHER_GOVERNMENT_INTOLERANCE"; }

// Linux XP2 RVA 0x234f680
void AdjustPlayerOtherGovernmentIntolerance::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2499860
void AdjustPlayerOtherGovernmentIntolerance::Construct() {
    /* XP2 assembly
    0x2499860: push   rbx
    0x2499861: mov    rbx,rdi
    0x2499864: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2499869: mov    rax,QWORD PTR [rip+0x167c220]        # 3b15a90 <vtable for GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance+0xd6758>
    0x2499870: add    rax,0x10
    0x2499874: mov    QWORD PTR [rbx],rax
    0x2499877: pop    rbx
    0x2499878: ret
    */
    ::xp2::unimplemented(0x2499860);
}

// Linux XP2 RVA 0x23a83c0
const char* AdjustPlayerWarmongerMultiplier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_WARMONGER_MULTIPLIER"; }

// Linux XP2 RVA 0x23a83d0
void AdjustPlayerWarmongerMultiplier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235c440
const char* AdjustWarWeariness::GetTypeName() { return "EFFECT_ADJUST_WAR_WEARINESS"; }

// Linux XP2 RVA 0x235c450
void AdjustWarWeariness::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24ccba0
void AdjustWarWeariness::Construct() {
    /* XP2 assembly
    0x24ccba0: push   rbx
    0x24ccba1: mov    rbx,rdi
    0x24ccba4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ccba9: mov    rax,QWORD PTR [rip+0x1645a60]        # 3b12610 <vtable for GameEffects::Effects::AdjustWarWeariness+0xcd568>
    0x24ccbb0: add    rax,0x10
    0x24ccbb4: mov    QWORD PTR [rbx],rax
    0x24ccbb7: pop    rbx
    0x24ccbb8: ret
    */
    ::xp2::unimplemented(0x24ccba0);
}

// Linux XP2 RVA 0x23aa1d0
const char* AlliancePlayerCultureSharingWithAlly::GetTypeName() { return "EFFECT_ALLIANCE_CULTURE_SHARING"; }

// Linux XP2 RVA 0x23aa1e0
void AlliancePlayerCultureSharingWithAlly::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2597e90
void AlliancePlayerCultureSharingWithAlly::Construct() {
    /* XP2 assembly
    0x2597e90: push   rbx
    0x2597e91: mov    rbx,rdi
    0x2597e94: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2597e99: mov    rax,QWORD PTR [rip+0x1577668]        # 3b0f508 <vtable for GameEffects::Effects::AlliancePlayerCultureSharingWithAlly+0xbb330>
    0x2597ea0: add    rax,0x10
    0x2597ea4: mov    QWORD PTR [rbx],rax
    0x2597ea7: xorps  xmm0,xmm0
    0x2597eaa: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2597eae: pop    rbx
    0x2597eaf: ret
    */
    ::xp2::unimplemented(0x2597e90);
}

// Linux XP2 RVA 0x23aa340
const char* AlliancePlayerEnvoyPointsPerAllyTributary::GetTypeName() { return "EFFECT_ALLIANCE_ENVOY_POINTS_FROM_ALLY_TRIBUTARIES"; }

// Linux XP2 RVA 0x23aa350
void AlliancePlayerEnvoyPointsPerAllyTributary::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25983f0
void AlliancePlayerEnvoyPointsPerAllyTributary::Construct() {
    /* XP2 assembly
    0x25983f0: push   rbx
    0x25983f1: mov    rbx,rdi
    0x25983f4: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x25983f9: mov    rax,QWORD PTR [rip+0x156fcb0]        # 3b080b0 <vtable for GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary+0xb3e38>
    0x2598400: add    rax,0x10
    0x2598404: mov    QWORD PTR [rbx],rax
    0x2598407: xorps  xmm0,xmm0
    0x259840a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259840e: pop    rbx
    0x259840f: ret
    */
    ::xp2::unimplemented(0x25983f0);
}

// Linux XP2 RVA 0x23aaa80
const char* AlliancePlayerFaithIncomeFromAllyReligion::GetTypeName() { return "EFFECT_ALLIANCE_YIELD_INCOME_FROM_ALLY_RELIGION"; }

// Linux XP2 RVA 0x23aaa90
void AlliancePlayerFaithIncomeFromAllyReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2599ed0
void AlliancePlayerFaithIncomeFromAllyReligion::Construct() {
    /* XP2 assembly
    0x2599ed0: push   rbx
    0x2599ed1: mov    rbx,rdi
    0x2599ed4: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2599ed9: mov    rax,QWORD PTR [rip+0x1575360]        # 3b0f240 <vtable for GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion+0xbaca8>
    0x2599ee0: add    rax,0x10
    0x2599ee4: mov    QWORD PTR [rbx],rax
    0x2599ee7: xorps  xmm0,xmm0
    0x2599eea: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2599eee: pop    rbx
    0x2599eef: ret
    */
    ::xp2::unimplemented(0x2599ed0);
}

// Linux XP2 RVA 0x23aa4b0
const char* AlliancePlayerReligiousPressure::GetTypeName() { return "EFFECT_ALLIANCE_PRESSURE_FROM_NO_ALLY_RELIGION"; }

// Linux XP2 RVA 0x23aa4c0
void AlliancePlayerReligiousPressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2598950
void AlliancePlayerReligiousPressure::Construct() {
    /* XP2 assembly
    0x2598950: push   rbx
    0x2598951: mov    rbx,rdi
    0x2598954: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2598959: mov    rax,QWORD PTR [rip+0x157b3d0]        # 3b13d30 <vtable for GameEffects::Effects::AlliancePlayerReligiousPressure+0xbfa18>
    0x2598960: add    rax,0x10
    0x2598964: mov    QWORD PTR [rbx],rax
    0x2598967: xorps  xmm0,xmm0
    0x259896a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259896e: pop    rbx
    0x259896f: ret
    */
    ::xp2::unimplemented(0x2598950);
}

// Linux XP2 RVA 0x23aa620
const char* AlliancePlayerResearchAgreement::GetTypeName() { return "EFFECT_ALLIANCE_RESEARCH_AGREEMENT"; }

// Linux XP2 RVA 0x23aa630
void AlliancePlayerResearchAgreement::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2598eb0
void AlliancePlayerResearchAgreement::Construct() {
    /* XP2 assembly
    0x2598eb0: push   rbx
    0x2598eb1: mov    rbx,rdi
    0x2598eb4: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2598eb9: mov    rax,QWORD PTR [rip+0x1584c08]        # 3b1dac8 <vtable for GameEffects::Effects::AlliancePlayerResearchAgreement+0xc9710>
    0x2598ec0: add    rax,0x10
    0x2598ec4: mov    QWORD PTR [rbx],rax
    0x2598ec7: xorps  xmm0,xmm0
    0x2598eca: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2598ece: pop    rbx
    0x2598ecf: ret
    */
    ::xp2::unimplemented(0x2598eb0);
}

// Linux XP2 RVA 0x23aa7a0
const char* AlliancePlayerScienceForAllyTechs::GetTypeName() { return "EFFECT_ALLIANCE_SCIENCE_SHARING"; }

// Linux XP2 RVA 0x23aa7b0
void AlliancePlayerScienceForAllyTechs::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2599410
void AlliancePlayerScienceForAllyTechs::Construct() {
    /* XP2 assembly
    0x2599410: push   rbx
    0x2599411: mov    rbx,rdi
    0x2599414: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2599419: mov    rax,QWORD PTR [rip+0x1582e58]        # 3b1c278 <vtable for GameEffects::Effects::AlliancePlayerScienceForAllyTechs+0xc7e20>
    0x2599420: add    rax,0x10
    0x2599424: mov    QWORD PTR [rbx],rax
    0x2599427: xorps  xmm0,xmm0
    0x259942a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259942e: pop    rbx
    0x259942f: ret
    */
    ::xp2::unimplemented(0x2599410);
}

// Linux XP2 RVA 0x23aa910
const char* AlliancePlayerTourismSharingWithAlly::GetTypeName() { return "EFFECT_ALLIANCE_TOURISM_SHARING"; }

// Linux XP2 RVA 0x23aa920
void AlliancePlayerTourismSharingWithAlly::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2599970
void AlliancePlayerTourismSharingWithAlly::Construct() {
    /* XP2 assembly
    0x2599970: push   rbx
    0x2599971: mov    rbx,rdi
    0x2599974: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2599979: mov    rax,QWORD PTR [rip+0x1580800]        # 3b1a180 <vtable for GameEffects::Effects::AlliancePlayerTourismSharingWithAlly+0xc5c88>
    0x2599980: add    rax,0x10
    0x2599984: mov    QWORD PTR [rbx],rax
    0x2599987: xorps  xmm0,xmm0
    0x259998a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259998e: pop    rbx
    0x259998f: ret
    */
    ::xp2::unimplemented(0x2599970);
}

// Linux XP2 RVA 0x23dc710
const char* DisableGrievanceDecay::GetTypeName() { return "EFFECT_DISABLE_PLAYER_GRIEVANCE_DECAY"; }

// Linux XP2 RVA 0x23dc720
void DisableGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Disable")
        .ArgumentType("bool")
        .IsRequired();
}

// XP2 pending 0x261d500
void DisableGrievanceDecay::Construct() {
    /* XP2 assembly
    0x261d500: push   rbx
    0x261d501: mov    rbx,rdi
    0x261d504: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x261d509: mov    rax,QWORD PTR [rip+0x14f0ca8]        # 3b0e1b8 <vtable for GameEffects::Effects::DisableGrievanceDecay+0xaf800>
    0x261d510: add    rax,0x10
    0x261d514: mov    QWORD PTR [rbx],rax
    0x261d517: pop    rbx
    0x261d518: ret
    */
    ::xp2::unimplemented(0x261d500);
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
