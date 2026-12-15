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

namespace Simulation {
namespace {

using Int = std::int32_t;
using Wide = std::int64_t;
constexpr Int scale = 256;

Int Subtract(Int left, Int right) {
    return static_cast<Int>(Wide{left} - right);
}

Int WholeToQ8(Int whole) {
    return static_cast<Int>(Wide{whole} * scale);
}

}  // namespace
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234dc40
bool AdjustMultiplyTreasury::Initialize(std::optional<Simulation::Int> amount_q8) {
    percent_q8 = Simulation::WholeToQ8(amount_q8.value_or(0) >> 8);
    return true;
}

// Linux XP2 RVA 0x234dcd0
bool AdjustMultiplyTreasury::Apply(GameCore::Player::Treasury& treasury) const {
    treasury.MultiplyGoldBalance(percent_q8);
    return false;
}

// Linux XP2 RVA 0x234dd10
bool AdjustMultiplyTreasury::Remove(GameCore::Player::Treasury&) const {
    return false;
}

// Linux XP2 RVA 0x234dd20
bool AdjustMultiplyTreasury::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x234eaa0
bool AdjustPlayerGoldInterestPercent::Initialize(std::optional<Simulation::Int> amount_q8) {
    percent_q8 = amount_q8.value_or(0);
    return true;
}

// Linux XP2 RVA 0x234eb30
bool AdjustPlayerGoldInterestPercent::Apply(GameCore::Player::Treasury& treasury) const {
    treasury.ChangeGoldInterestPercent(percent_q8);
    return true;
}

// Linux XP2 RVA 0x234eb70
bool AdjustPlayerGoldInterestPercent::Remove(GameCore::Player::Treasury& treasury) const {
    treasury.ChangeGoldInterestPercent(Simulation::Subtract(0, percent_q8));
    return true;
}

// Linux XP2 RVA 0x234cd40
bool AdjustGoldDispersal::Initialize(Simulation::Int type, std::optional<Simulation::Int> amount_q8) {
    improvement = type;
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x234ce00
bool AdjustGoldDispersal::Apply(GameCore::Player::Treasury& treasury) const {
    if (improvement != -1) treasury.ChangeGoldDispersalForImprovement(improvement, Simulation::WholeToQ8(amount));
    return true;
}

// Linux XP2 RVA 0x234ce50
bool AdjustGoldDispersal::Remove(GameCore::Player::Treasury& treasury) const {
    if (improvement != -1)
        treasury.ChangeGoldDispersalForImprovement(improvement, Simulation::WholeToQ8(Simulation::Subtract(0, amount)));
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

// XP2 pending 0x248d580
void AdjustGoldDispersal::Construct() {
    /* XP2 assembly
    0x248d580: push   rbx
    0x248d581: mov    rbx,rdi
    0x248d584: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248d589: mov    rax,QWORD PTR [rip+0x1687e88]        # 3b15418 <vtable for GameEffects::Effects::AdjustGoldDispersal+0xd7750>
    0x248d590: add    rax,0x10
    0x248d594: mov    QWORD PTR [rbx],rax
    0x248d597: pop    rbx
    0x248d598: ret
    */
    ::xp2::unimplemented(0x248d580);
}

// Linux XP2 RVA 0x234dc20
const char* AdjustMultiplyTreasury::GetTypeName() { return "EFFECT_ADJUST_MULTIPLY_TREASURY"; }

// Linux XP2 RVA 0x234dc30
void AdjustMultiplyTreasury::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2491670
void AdjustMultiplyTreasury::Construct() {
    /* XP2 assembly
    0x2491670: push   rbx
    0x2491671: mov    rbx,rdi
    0x2491674: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2491679: mov    rax,QWORD PTR [rip+0x168cde8]        # 3b1e468 <vtable for GameEffects::Effects::AdjustMultiplyTreasury+0xe0030>
    0x2491680: add    rax,0x10
    0x2491684: mov    QWORD PTR [rbx],rax
    0x2491687: add    rbx,0x8
    0x249168b: mov    rdi,rbx
    0x249168e: pop    rbx
    0x249168f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x2491670);
}

// Linux XP2 RVA 0x234ea80
const char* AdjustPlayerGoldInterestPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOLD_INTEREST_PERCENT"; }

// Linux XP2 RVA 0x234ea90
void AdjustPlayerGoldInterestPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24961f0
void AdjustPlayerGoldInterestPercent::Construct() {
    /* XP2 assembly
    0x24961f0: push   rbx
    0x24961f1: mov    rbx,rdi
    0x24961f4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24961f9: mov    rax,QWORD PTR [rip+0x16719e0]        # 3b07be0 <vtable for GameEffects::Effects::AdjustPlayerGoldInterestPercent+0xc8ee8>
    0x2496200: add    rax,0x10
    0x2496204: mov    QWORD PTR [rbx],rax
    0x2496207: add    rbx,0x8
    0x249620b: mov    rdi,rbx
    0x249620e: pop    rbx
    0x249620f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x24961f0);
}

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
