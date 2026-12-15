#include "GameEffects/Effects/Congress.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/Congress/Utilities.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dd6c0
bool PlayerSendOutGoldToEmergenciesOfType::Initialize(Simulation::Congress::Int value_q8, Simulation::Congress::Hash type) {
    amount_q8 = value_q8;
    emergency = type;
    return true;
}

// Linux XP2 RVA 0x23dd780
bool PlayerSendOutGoldToEmergenciesOfType::Apply(const GameCore::Player::Congress& player, const GameCore::Emergency::Manager& manager,
                                                const std::function<GameCore::Player::Treasury&(Simulation::Congress::Int)>& treasury) const {
    std::vector<const GameCore::Emergency::Instance*> current;
    manager.Session().emergencies.GetCurrentEmergencies(current, manager.Session().current_turn);
    for (const auto* e : current) {
        if (e->GetTarget() == -1 || !e->ContainsPlayerID(player.id) || e->GetTarget() == player.id) continue;
        if (e->GetType() != manager.FindEmergencyIndex(emergency)) continue;
        treasury(e->GetTarget()).ChangeGoldBalance(amount_q8);
    }
    return true;
}

// Linux XP2 RVA 0x23dd8f0
bool PlayerSendOutGoldToEmergenciesOfType::Remove(const GameCore::Player::Congress&) const { return true; }

// Linux XP2 RVA 0x23cc800
bool AddFavor::Initialize(Simulation::Congress::Int amount_q8, std::function<bool()> context) {
    amount = amount_q8 >> 8;
    is_emergency = std::move(context);
    return true;
}

// Linux XP2 RVA 0x23cc8d0
bool AddFavor::Apply(GameCore::Player::Congress& player) const {
    const Simulation::Congress::Int delta = is_emergency && is_emergency()
        ? Simulation::Congress::mul(amount, Simulation::Congress::add(100, player.GetEmergencyMemberFavorModifier())) / 100 : amount;
    player.ChangeDiplomaticFavor(delta, -1);
    return true;
}

// Linux XP2 RVA 0x23cc970
bool AddFavor::Remove(GameCore::Player::Congress&) const { return false; }

// Linux XP2 RVA 0x23cc980
bool AddFavor::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23d3030
bool AdjustPlayerBuildingFavor::Initialize(Simulation::Congress::Int building_type, Simulation::Congress::Int favor_q8) {
    building = building_type;
    favor = favor_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d30f0
bool AdjustPlayerBuildingFavor::Apply(GameCore::Player::Culture& culture) const {
    const auto current = culture.GetFavorPerTurnFromBuilding(building);
    culture.SetFavorPerTurnFromBuilding(GameCore::BuildingTypes(building), Simulation::Congress::add(current, favor));
    return true;
}

// Linux XP2 RVA 0x23d3130
bool AdjustPlayerBuildingFavor::Remove(GameCore::Player::Culture& culture) const {
    const auto current = culture.GetFavorPerTurnFromBuilding(building);
    culture.SetFavorPerTurnFromBuilding(GameCore::BuildingTypes(building), Simulation::Congress::sub(current, favor));
    return true;
}

// Linux XP2 RVA 0x23d3170
bool AdjustPlayerBuildingFavor::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d3ff0
bool AdjustPlayerPolicyFavor::Initialize(Simulation::Congress::Int policy_type, Simulation::Congress::Int favor_q8) {
    policy = policy_type;
    favor = favor_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d40b0
bool AdjustPlayerPolicyFavor::Apply(Simulation::Policies::PlayerPolicies& policies) const {
    const auto current = policies.GetFavorPerTurnFromPolicy(policy);
    policies.SetFavorPerTurnFromPolicy(GameCore::PolicyTypes(policy), Simulation::Congress::add(current, favor));
    return true;
}

// Linux XP2 RVA 0x23d40f0
bool AdjustPlayerPolicyFavor::Remove(Simulation::Policies::PlayerPolicies& policies) const {
    const auto current = policies.GetFavorPerTurnFromPolicy(policy);
    policies.SetFavorPerTurnFromPolicy(GameCore::PolicyTypes(policy), Simulation::Congress::sub(current, favor));
    return true;
}

// Linux XP2 RVA 0x23d4130
bool AdjustPlayerPolicyFavor::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d5530
bool AdjustPlayerTourismFavor::Initialize(Simulation::Congress::Int tourism_q8, Simulation::Congress::Int favor_q8) {
    tourism = tourism_q8 >> 8;
    favor = favor_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d5600
bool AdjustPlayerTourismFavor::Apply(GameCore::Player::Culture& culture) const {
    culture.AddTourismIntoFavor(tourism, favor);
    return true;
}

// Linux XP2 RVA 0x23d5620
bool AdjustPlayerTourismFavor::Remove(GameCore::Player::Culture& culture) const {
    culture.RemoveTourismIntoFavor(tourism, favor);
    return true;
}

// Linux XP2 RVA 0x23d5640
bool AdjustPlayerTourismFavor::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d0910
bool AdjustGovernmentSlotTypeGrantFavor::Initialize(Simulation::Congress::Int slot_type, Simulation::Congress::Int amount_q8) {
    slot = slot_type;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d09d0
bool AdjustGovernmentSlotTypeGrantFavor::Apply(GameCore::Player::Congress& player) const {
    player.ChangeFavorFromGovernmentSlots(amount, slot);
    return true;
}

// Linux XP2 RVA 0x23d0a00
bool AdjustGovernmentSlotTypeGrantFavor::Remove(GameCore::Player::Congress& player) const {
    player.ChangeFavorFromGovernmentSlots(Simulation::Congress::sub(0, amount), slot);
    return true;
}

// Linux XP2 RVA 0x23d3430
bool AdjustPlayerEmergencyFavorModifier::Initialize(bool for_member, bool for_target, Simulation::Congress::Int amount_q8) {
    member = for_member;
    target = for_target;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d3510
bool AdjustPlayerEmergencyFavorModifier::Apply(GameCore::Player::Congress& player) const {
    if (member) player.ChangeEmergencyMemberFavorModifier(amount);
    if (target) player.ChangeEmergencyTargetFavorModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d3570
bool AdjustPlayerEmergencyFavorModifier::Remove(GameCore::Player::Congress& player) const {
    // Both branches pass the original signed amount on removal as well.
    if (member) player.ChangeEmergencyMemberFavorModifier(amount);
    if (target) player.ChangeEmergencyTargetFavorModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d35d0
bool AdjustPlayerEmergencyFavorModifier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d3840
bool AdjustPlayerFavorRefundForSuccessfulResolution::Initialize(
    const GameCore::Congress::Manager& manager, Simulation::Congress::Int type, Simulation::Congress::Int which_effect_q8, Simulation::Congress::Int percent_q8) {
    resolution = type;
    option = which_effect_q8 >> 8;
    // The native scan ends at a matching effect or the end. Both paths,
    // including a missing definition, continue to read Percent.
    if (const auto* definition = Simulation::Congress::find_definition(manager.definitions, resolution)) {
        for (const auto& effect : definition->effects)
            if (effect.option == option) break;
    }
    percent = percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d39c0
bool AdjustPlayerFavorRefundForSuccessfulResolution::Apply(GameCore::Player::Congress& player) const {
    player.ChangeResolutionEffectRefundPercent(resolution, option, percent);
    return true;
}

// Linux XP2 RVA 0x23d39f0
bool AdjustPlayerFavorRefundForSuccessfulResolution::Remove(GameCore::Player::Congress& player) const {
    player.ChangeResolutionEffectRefundPercent(resolution, option, Simulation::Congress::sub(0, percent));
    return true;
}

// Linux XP2 RVA 0x23d3a20
bool AdjustPlayerFavorRefundForSuccessfulResolution::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x2371690
bool TooltippedTrackedValue::Initialize(const Simulation::Congress::TrackedArguments& arguments) {
    amount = arguments.amount_q8 >> 8;
    divisor = arguments.divisor_q8 >> 8;
    priority = arguments.priority_q8 >> 8;
    tooltip = arguments.tooltip;
    source = GameCore::Utilities::MakeHash(tooltip.c_str());
    return true;
}

// Linux XP2 RVA 0x2371940
Simulation::Congress::Int TooltippedTrackedValue::GetChangeAmount() {
    if (!divisor) divisor = 1;
    return Simulation::Congress::mul(amount / divisor, 256);
}

// Linux XP2 RVA 0x2371890
void TooltippedTrackedValue::UpdateTrackedValue(GameCore::Player::Stats& stats, Simulation::Congress::Int delta_q8) const {
    if (delta_q8) stats.AddDiplomaticStep(source, priority, delta_q8);
}

// Linux XP2 RVA 0x23d3390
bool AdjustPlayerDiplomaticVP::Initialize(const Simulation::Congress::TrackedArguments& arguments, bool resolution) {
    value.Initialize(arguments);
    victory_resolution = resolution;
    return true;
}

// Linux XP2 RVA 0x23d32f0
bool AdjustPlayerDiplomaticVP::Apply(GameCore::Player::Stats& stats) {
    value.UpdateTrackedValue(stats, value.GetChangeAmount());
    stats.SendDiploVPSignal(value.GetChangeAmount() >> 8, victory_resolution);
    return true;
}

// Linux XP2 RVA 0x23d3380
bool AdjustPlayerDiplomaticVP::Remove(GameCore::Player::Stats&) const { return false; }

// Linux XP2 RVA 0x23d3730
bool AdjustPlayerExtraFavorPerTurn::Initialize(Simulation::Congress::Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d37b0
bool AdjustPlayerExtraFavorPerTurn::Apply(GameCore::Player::Congress& player) const {
    player.ChangeExtraFavorPerTurn(amount);
    return true;
}

// Linux XP2 RVA 0x23d37e0
bool AdjustPlayerExtraFavorPerTurn::Remove(GameCore::Player::Congress& player) const {
    player.ChangeExtraFavorPerTurn(Simulation::Congress::sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d3810
bool AdjustPlayerExtraFavorPerTurn::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d5300
bool AdjustPlayerSuzerainFavorMultiplier::Initialize(Simulation::Congress::Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d5380
bool AdjustPlayerSuzerainFavorMultiplier::Apply(GameCore::Player::Congress& player) const {
    player.ChangeSuzerainFavorMultiplier(amount);
    return true;
}

// Linux XP2 RVA 0x23d53b0
bool AdjustPlayerSuzerainFavorMultiplier::Remove(GameCore::Player::Congress& player) const {
    player.ChangeSuzerainFavorMultiplier(Simulation::Congress::sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d53e0
bool AdjustPlayerSuzerainFavorMultiplier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d25c0
bool AdjustPlayerAllianceFavorMultiplier::Initialize(Simulation::Congress::Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d2640
bool AdjustPlayerAllianceFavorMultiplier::Apply(GameCore::Player::Congress& player) const {
    player.ChangeAllianceFavorMultiplier(amount);
    return true;
}

// Linux XP2 RVA 0x23d2670
bool AdjustPlayerAllianceFavorMultiplier::Remove(GameCore::Player::Congress& player) const {
    player.ChangeAllianceFavorMultiplier(Simulation::Congress::sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d26a0
bool AdjustPlayerAllianceFavorMultiplier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d2d20
bool AdjustPlayerBidCostModifier::Initialize(Simulation::Congress::Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d2da0
bool AdjustPlayerBidCostModifier::Apply(GameCore::Player::Congress& player) const {
    player.ChangeBidCostModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d2dd0
bool AdjustPlayerBidCostModifier::Remove(GameCore::Player::Congress& player) const {
    player.ChangeBidCostModifier(Simulation::Congress::sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d2e00
bool AdjustPlayerBidCostModifier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d51b0
bool AdjustPlayerSuzerainFavorByBonusType::Initialize(Simulation::Congress::Int amount_q8, Simulation::Congress::Int bonus_type) {
    amount = amount_q8 >> 8;
    bonus = bonus_type;
    return true;
}

// Linux XP2 RVA 0x23d5270
bool AdjustPlayerSuzerainFavorByBonusType::Apply(GameCore::Player::Congress& player) const {
    player.ChangeSuzerainFavorByBonusType(bonus, amount);
    return true;
}

// Linux XP2 RVA 0x23d52a0
bool AdjustPlayerSuzerainFavorByBonusType::Remove(GameCore::Player::Congress& player) const {
    player.ChangeSuzerainFavorByBonusType(bonus, Simulation::Congress::sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d52d0
bool AdjustPlayerSuzerainFavorByBonusType::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d4db0
bool AdjustPlayerSendInfluenceTokenFavorByBonusType::Initialize(Simulation::Congress::Int amount_q8, Simulation::Congress::Int bonus_type) {
    amount = amount_q8 >> 8;
    bonus = bonus_type;
    return true;
}

// Linux XP2 RVA 0x23d4e70
bool AdjustPlayerSendInfluenceTokenFavorByBonusType::Apply(Simulation::Influence::EnvoyPlayer& player) const {
    player.ChangeSendInfluenceTokenFavorByBonusType(bonus, amount);
    return true;
}

// Linux XP2 RVA 0x23d4ea0
bool AdjustPlayerSendInfluenceTokenFavorByBonusType::Remove(Simulation::Influence::EnvoyPlayer& player) const {
    player.ChangeSendInfluenceTokenFavorByBonusType(bonus, Simulation::Congress::sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d4ed0
bool AdjustPlayerSendInfluenceTokenFavorByBonusType::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d4f00
bool AdjustPlayerSendTradeRouteFavorByBonusType::Initialize(Simulation::Congress::Int amount_q8, Simulation::Congress::Int bonus_type) {
    amount = amount_q8 >> 8;
    bonus = bonus_type;
    return true;
}

// Linux XP2 RVA 0x23d4fc0
bool AdjustPlayerSendTradeRouteFavorByBonusType::Apply(Simulation::TradeOperations::BonusFavor& player) const {
    player.ChangeSendTradeRouteFavorByBonusType(bonus, amount);
    return true;
}

// Linux XP2 RVA 0x23d4ff0
bool AdjustPlayerSendTradeRouteFavorByBonusType::Remove(Simulation::TradeOperations::BonusFavor& player) const {
    player.ChangeSendTradeRouteFavorByBonusType(bonus, Simulation::Congress::sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d5020
bool AdjustPlayerSendTradeRouteFavorByBonusType::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d5670
bool AdjustPlayerTradeRouteByBonusTypeModifier::Initialize(Simulation::Congress::Int amount_q8, Simulation::Congress::Int bonus_type) {
    amount = amount_q8 >> 8;
    bonus = bonus_type;
    return true;
}

// Linux XP2 RVA 0x23d5730
bool AdjustPlayerTradeRouteByBonusTypeModifier::Apply(GameCore::Player::Congress& player) const {
    player.ChangeSendTradeRouteByBonusTypeModifier(bonus, amount);
    return true;
}

// Linux XP2 RVA 0x23d5760
bool AdjustPlayerTradeRouteByBonusTypeModifier::Remove(GameCore::Player::Congress& player) const {
    player.ChangeSendTradeRouteByBonusTypeModifier(bonus, Simulation::Congress::sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d5790
bool AdjustPlayerTradeRouteByBonusTypeModifier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23cc7e0
const char* AddFavor::GetTypeName() { return "EFFECT_ADD_PLAYER_FAVOR"; }

// Linux XP2 RVA 0x23cc7f0
void AddFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e1900
void AddFavor::Construct() {
    /* XP2 assembly
    0x25e1900: push   rbx
    0x25e1901: mov    rbx,rdi
    0x25e1904: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e1909: mov    rax,QWORD PTR [rip+0x1524e20]        # 3b06730 <vtable for GameEffects::Effects::AddFavor+0xaecc8>
    0x25e1910: add    rax,0x10
    0x25e1914: mov    QWORD PTR [rbx],rax
    0x25e1917: xorps  xmm0,xmm0
    0x25e191a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x25e191e: pop    rbx
    0x25e191f: ret
    */
    ::xp2::unimplemented(0x25e1900);
}

// Linux XP2 RVA 0x23d08f0
const char* AdjustGovernmentSlotTypeGrantFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOVERNMENT_SLOT_TYPE_GRANT_FAVOR"; }

// Linux XP2 RVA 0x23d0900
void AdjustGovernmentSlotTypeGrantFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f35e0
void AdjustGovernmentSlotTypeGrantFavor::Construct() {
    /* XP2 assembly
    0x25f35e0: push   rbx
    0x25f35e1: mov    rbx,rdi
    0x25f35e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f35e9: mov    rax,QWORD PTR [rip+0x151b980]        # 3b0ef70 <vtable for GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor+0xb5428>
    0x25f35f0: add    rax,0x10
    0x25f35f4: mov    QWORD PTR [rbx],rax
    0x25f35f7: pop    rbx
    0x25f35f8: ret
    */
    ::xp2::unimplemented(0x25f35e0);
}

// Linux XP2 RVA 0x23d25a0
const char* AdjustPlayerAllianceFavorMultiplier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALLIANCE_FAVOR_MULTIPLIER"; }

// Linux XP2 RVA 0x23d25b0
void AdjustPlayerAllianceFavorMultiplier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25fa430
void AdjustPlayerAllianceFavorMultiplier::Construct() {
    /* XP2 assembly
    0x25fa430: push   rbx
    0x25fa431: mov    rbx,rdi
    0x25fa434: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fa439: mov    rax,QWORD PTR [rip+0x150e860]        # 3b08ca0 <vtable for GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier+0xae4d8>
    0x25fa440: add    rax,0x10
    0x25fa444: mov    QWORD PTR [rbx],rax
    0x25fa447: pop    rbx
    0x25fa448: ret
    */
    ::xp2::unimplemented(0x25fa430);
}

// Linux XP2 RVA 0x23d2d00
const char* AdjustPlayerBidCostModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BID_COST_MODIFIER"; }

// Linux XP2 RVA 0x23d2d10
void AdjustPlayerBidCostModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25fc9b0
void AdjustPlayerBidCostModifier::Construct() {
    /* XP2 assembly
    0x25fc9b0: push   rbx
    0x25fc9b1: mov    rbx,rdi
    0x25fc9b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fc9b9: mov    rax,QWORD PTR [rip+0x150ff58]        # 3b0c918 <vtable for GameEffects::Effects::AdjustPlayerBidCostModifier+0xb1cf0>
    0x25fc9c0: add    rax,0x10
    0x25fc9c4: mov    QWORD PTR [rbx],rax
    0x25fc9c7: pop    rbx
    0x25fc9c8: ret
    */
    ::xp2::unimplemented(0x25fc9b0);
}

// Linux XP2 RVA 0x23d3010
const char* AdjustPlayerBuildingFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BUILDING_FAVOR"; }

// Linux XP2 RVA 0x23d3020
void AdjustPlayerBuildingFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25fd470
void AdjustPlayerBuildingFavor::Construct() {
    /* XP2 assembly
    0x25fd470: push   rbx
    0x25fd471: mov    rbx,rdi
    0x25fd474: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fd479: mov    rax,QWORD PTR [rip+0x151eac0]        # 3b1bf40 <vtable for GameEffects::Effects::AdjustPlayerBuildingFavor+0xc11d8>
    0x25fd480: add    rax,0x10
    0x25fd484: mov    QWORD PTR [rbx],rax
    0x25fd487: pop    rbx
    0x25fd488: ret
    */
    ::xp2::unimplemented(0x25fd470);
}

// Linux XP2 RVA 0x23d32d0
const char* AdjustPlayerDiplomaticVP::GetTypeName() { return "EFFECT_ADJUST_PLAYER_DIPLOMATIC_VICTORY_POINTS"; }

// Linux XP2 RVA 0x23d32e0
void AdjustPlayerDiplomaticVP::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25fdf90
void AdjustPlayerDiplomaticVP::Construct() {
    /* XP2 assembly
    0x25fdf90: push   r14
    0x25fdf92: push   rbx
    0x25fdf93: push   rax
    0x25fdf94: mov    rbx,rdi
    0x25fdf97: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fdf9c: lea    rdi,[rbx+0x8]
    0x25fdfa0: call   1f4ec80 <GameEffects::Effects::TooltippedTrackedValue::TooltippedTrackedValue()@plt>
    0x25fdfa5: mov    rax,QWORD PTR [rip+0x151804c]        # 3b15ff8 <vtable for GameEffects::Effects::AdjustPlayerDiplomaticVP+0xbb150>
    0x25fdfac: add    rax,0x10
    0x25fdfb0: mov    QWORD PTR [rbx],rax
    0x25fdfb3: add    rsp,0x8
    0x25fdfb7: pop    rbx
    0x25fdfb8: pop    r14
    0x25fdfba: ret
    0x25fdfbb: mov    r14,rax
    0x25fdfbe: mov    rdi,rbx
    0x25fdfc1: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x25fdfc6: mov    rdi,r14
    0x25fdfc9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x25fdf90);
}

// Linux XP2 RVA 0x23d3410
const char* AdjustPlayerEmergencyFavorModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_EMERGENCY_FAVOR_MODIFIER"; }

// Linux XP2 RVA 0x23d3420
void AdjustPlayerEmergencyFavorModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25fe550
void AdjustPlayerEmergencyFavorModifier::Construct() {
    /* XP2 assembly
    0x25fe550: push   rbx
    0x25fe551: mov    rbx,rdi
    0x25fe554: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fe559: mov    rax,QWORD PTR [rip+0x151dc60]        # 3b1c1c0 <vtable for GameEffects::Effects::AdjustPlayerEmergencyFavorModifier+0xc1258>
    0x25fe560: add    rax,0x10
    0x25fe564: mov    QWORD PTR [rbx],rax
    0x25fe567: pop    rbx
    0x25fe568: ret
    */
    ::xp2::unimplemented(0x25fe550);
}

// Linux XP2 RVA 0x23d3710
const char* AdjustPlayerExtraFavorPerTurn::GetTypeName() { return "EFFECT_ADJUST_PLAYER_EXTRA_FAVOR_PER_TURN"; }

// Linux XP2 RVA 0x23d3720
void AdjustPlayerExtraFavorPerTurn::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25ff010
void AdjustPlayerExtraFavorPerTurn::Construct() {
    /* XP2 assembly
    0x25ff010: push   rbx
    0x25ff011: mov    rbx,rdi
    0x25ff014: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25ff019: mov    rax,QWORD PTR [rip+0x150ace0]        # 3b09d00 <vtable for GameEffects::Effects::AdjustPlayerExtraFavorPerTurn+0xaec58>
    0x25ff020: add    rax,0x10
    0x25ff024: mov    QWORD PTR [rbx],rax
    0x25ff027: pop    rbx
    0x25ff028: ret
    */
    ::xp2::unimplemented(0x25ff010);
}

// Linux XP2 RVA 0x23d3820
const char* AdjustPlayerFavorRefundForSuccessfulResolution::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FAVOR_REFUND_FOR_SUCCESSFUL_RESOLUTION"; }

// Linux XP2 RVA 0x23d3830
void AdjustPlayerFavorRefundForSuccessfulResolution::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25ff570
void AdjustPlayerFavorRefundForSuccessfulResolution::Construct() {
    /* XP2 assembly
    0x25ff570: push   rbx
    0x25ff571: mov    rbx,rdi
    0x25ff574: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25ff579: mov    rax,QWORD PTR [rip+0x150f440]        # 3b0e9c0 <vtable for GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution+0xb3878>
    0x25ff580: add    rax,0x10
    0x25ff584: mov    QWORD PTR [rbx],rax
    0x25ff587: pop    rbx
    0x25ff588: ret
    */
    ::xp2::unimplemented(0x25ff570);
}

// Linux XP2 RVA 0x23d3fd0
const char* AdjustPlayerPolicyFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_POLICY_FAVOR"; }

// Linux XP2 RVA 0x23d3fe0
void AdjustPlayerPolicyFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2601b10
void AdjustPlayerPolicyFavor::Construct() {
    /* XP2 assembly
    0x2601b10: push   rbx
    0x2601b11: mov    rbx,rdi
    0x2601b14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2601b19: mov    rax,QWORD PTR [rip+0x151ebe0]        # 3b20700 <vtable for GameEffects::Effects::AdjustPlayerPolicyFavor+0xc5158>
    0x2601b20: add    rax,0x10
    0x2601b24: mov    QWORD PTR [rbx],rax
    0x2601b27: pop    rbx
    0x2601b28: ret
    */
    ::xp2::unimplemented(0x2601b10);
}

// Linux XP2 RVA 0x23d4d90
const char* AdjustPlayerSendInfluenceTokenFavorByBonusType::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SEND_INFLUENCE_TOKEN_FAVOR_BY_BONUS_TYPE"; }

// Linux XP2 RVA 0x23d4da0
void AdjustPlayerSendInfluenceTokenFavorByBonusType::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26046c0
void AdjustPlayerSendInfluenceTokenFavorByBonusType::Construct() {
    /* XP2 assembly
    0x26046c0: push   rbx
    0x26046c1: mov    rbx,rdi
    0x26046c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26046c9: mov    rax,QWORD PTR [rip+0x150e9b0]        # 3b13080 <vtable for GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType+0xb75d8>
    0x26046d0: add    rax,0x10
    0x26046d4: mov    QWORD PTR [rbx],rax
    0x26046d7: pop    rbx
    0x26046d8: ret
    */
    ::xp2::unimplemented(0x26046c0);
}

// Linux XP2 RVA 0x23d4ee0
const char* AdjustPlayerSendTradeRouteFavorByBonusType::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SEND_TRADE_ROUTE_FAVOR_BY_BONUS_TYPE"; }

// Linux XP2 RVA 0x23d4ef0
void AdjustPlayerSendTradeRouteFavorByBonusType::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2604c40
void AdjustPlayerSendTradeRouteFavorByBonusType::Construct() {
    /* XP2 assembly
    0x2604c40: push   rbx
    0x2604c41: mov    rbx,rdi
    0x2604c44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2604c49: mov    rax,QWORD PTR [rip+0x15103d8]        # 3b15028 <vtable for GameEffects::Effects::AdjustPlayerSendTradeRouteFavorByBonusType+0xb94e0>
    0x2604c50: add    rax,0x10
    0x2604c54: mov    QWORD PTR [rbx],rax
    0x2604c57: pop    rbx
    0x2604c58: ret
    */
    ::xp2::unimplemented(0x2604c40);
}

// Linux XP2 RVA 0x23d5190
const char* AdjustPlayerSuzerainFavorByBonusType::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SUZERAIN_FAVOR_BY_BONUS_TYPE"; }

// Linux XP2 RVA 0x23d51a0
void AdjustPlayerSuzerainFavorByBonusType::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2605c40
void AdjustPlayerSuzerainFavorByBonusType::Construct() {
    /* XP2 assembly
    0x2605c40: push   rbx
    0x2605c41: mov    rbx,rdi
    0x2605c44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2605c49: mov    rax,QWORD PTR [rip+0x150da40]        # 3b13690 <vtable for GameEffects::Effects::AdjustPlayerSuzerainFavorByBonusType+0xb7968>
    0x2605c50: add    rax,0x10
    0x2605c54: mov    QWORD PTR [rbx],rax
    0x2605c57: pop    rbx
    0x2605c58: ret
    */
    ::xp2::unimplemented(0x2605c40);
}

// Linux XP2 RVA 0x23d52e0
const char* AdjustPlayerSuzerainFavorMultiplier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SUZERAIN_FAVOR_MULTIPLIER"; }

// Linux XP2 RVA 0x23d52f0
void AdjustPlayerSuzerainFavorMultiplier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26061a0
void AdjustPlayerSuzerainFavorMultiplier::Construct() {
    /* XP2 assembly
    0x26061a0: push   rbx
    0x26061a1: mov    rbx,rdi
    0x26061a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26061a9: mov    rax,QWORD PTR [rip+0x150cab0]        # 3b12c60 <vtable for GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier+0xb6e98>
    0x26061b0: add    rax,0x10
    0x26061b4: mov    QWORD PTR [rbx],rax
    0x26061b7: pop    rbx
    0x26061b8: ret
    */
    ::xp2::unimplemented(0x26061a0);
}

// Linux XP2 RVA 0x23d5510
const char* AdjustPlayerTourismFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOURISM_FAVOR"; }

// Linux XP2 RVA 0x23d5520
void AdjustPlayerTourismFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2606c60
void AdjustPlayerTourismFavor::Construct() {
    /* XP2 assembly
    0x2606c60: push   rbx
    0x2606c61: mov    rbx,rdi
    0x2606c64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2606c69: mov    rax,QWORD PTR [rip+0x151a2d8]        # 3b20f48 <vtable for GameEffects::Effects::AdjustPlayerTourismFavor+0xc5040>
    0x2606c70: add    rax,0x10
    0x2606c74: mov    QWORD PTR [rbx],rax
    0x2606c77: pop    rbx
    0x2606c78: ret
    */
    ::xp2::unimplemented(0x2606c60);
}

// Linux XP2 RVA 0x23d5650
const char* AdjustPlayerTradeRouteByBonusTypeModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_BY_CITY_STATE_BONUS_TYPE_MODIFIER"; }

// Linux XP2 RVA 0x23d5660
void AdjustPlayerTradeRouteByBonusTypeModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26071c0
void AdjustPlayerTradeRouteByBonusTypeModifier::Construct() {
    /* XP2 assembly
    0x26071c0: push   rbx
    0x26071c1: mov    rbx,rdi
    0x26071c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26071c9: mov    rax,QWORD PTR [rip+0x15010e0]        # 3b082b0 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier+0xac308>
    0x26071d0: add    rax,0x10
    0x26071d4: mov    QWORD PTR [rbx],rax
    0x26071d7: pop    rbx
    0x26071d8: ret
    */
    ::xp2::unimplemented(0x26071c0);
}

// Linux XP2 RVA 0x23dd6a0
const char* PlayerSendOutGoldToEmergenciesOfType::GetTypeName() { return "EFFECT_PLAYER_SEND_GOLD_TO_EMERGENCIES_OF_TYPE"; }

// Linux XP2 RVA 0x23dd6b0
void PlayerSendOutGoldToEmergenciesOfType::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26211b0
void PlayerSendOutGoldToEmergenciesOfType::Construct() {
    /* XP2 assembly
    0x26211b0: push   rbx
    0x26211b1: mov    rbx,rdi
    0x26211b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26211b9: mov    rax,QWORD PTR [rip+0x14fbda0]        # 3b1cf60 <vtable for GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType+0xbded8>
    0x26211c0: add    rax,0x10
    0x26211c4: mov    QWORD PTR [rbx],rax
    0x26211c7: add    rbx,0x8
    0x26211cb: mov    rdi,rbx
    0x26211ce: pop    rbx
    0x26211cf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x26211b0);
}

// XP2 pending 0x25fdfd0
void TooltippedTrackedValue::Construct() {
    /* XP2 assembly
    0x25fdfd0: push   r14
    0x25fdfd2: push   rbx
    0x25fdfd3: push   rax
    0x25fdfd4: mov    DWORD PTR [rdi],0x0
    0x25fdfda: xorps  xmm0,xmm0
    0x25fdfdd: movups XMMWORD PTR [rdi+0x18],xmm0
    0x25fdfe1: movups XMMWORD PTR [rdi+0xc],xmm0
    0x25fdfe5: lea    rbx,[rdi+0x10]
    0x25fdfe9: lea    r14,[rip+0x7fed62]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x25fdff0: mov    rdi,r14
    0x25fdff3: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x25fdff8: mov    rdi,rbx
    0x25fdffb: mov    rsi,r14
    0x25fdffe: mov    rdx,rax
    0x25fe001: add    rsp,0x8
    0x25fe005: pop    rbx
    0x25fe006: pop    r14
    0x25fe008: jmp    1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    */
    ::xp2::unimplemented(0x25fdfd0);
}

} // namespace GameEffects::Effects
