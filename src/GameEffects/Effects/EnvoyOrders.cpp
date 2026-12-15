#include "GameEffects/Effects/EnvoyOrders.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include <algorithm>
#include <stdexcept>

namespace Simulation::Influence {
namespace {

Id subtract(Id a, Id b) { return Id(std::uint32_t(a) - std::uint32_t(b)); }
Id product(Id a, Id b) { return Id(std::uint32_t(a) * std::uint32_t(b)); }

} // namespace
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234db20
bool AdjustInfluencePointsPerTurn::Initialize(std::optional<Simulation::Influence::Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x234dba0
bool AdjustInfluencePointsPerTurn::Apply(Simulation::Influence::EnvoyPlayer& p) const {
    p.influence.ChangeBasePointsPerTurn(Simulation::Influence::product(amount, 256), p.observe);
    return true;
}

// Linux XP2 RVA 0x234dbe0
bool AdjustInfluencePointsPerTurn::Remove(Simulation::Influence::EnvoyPlayer& p) const {
    p.influence.ChangeBasePointsPerTurn(Simulation::Influence::product(amount, -256), p.observe);
    return true;
}

// Linux XP2 RVA 0x23a4750
bool AdjustDisableInfluence::Initialize(std::optional<bool> value) {
    disable = value.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a47b0
bool AdjustDisableInfluence::Apply(Simulation::Influence::EnvoyPlayer& p) const {
    p.influence.SetNotEarningPoints(disable);
    return true;
}

// Linux XP2 RVA 0x23a47d0
bool AdjustDisableInfluence::Remove(Simulation::Influence::EnvoyPlayer& p) const {
    p.influence.SetNotEarningPoints(!disable);
    return true;
}

// Linux XP2 RVA 0x23a4800
bool AdjustDisableInfluence::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234f360
bool AdjustPlayerLevyDiscount::Initialize(Simulation::Influence::Id percent_q8) {
    percent = percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234f3e0
bool AdjustPlayerLevyDiscount::Apply(Simulation::Influence::EnvoyPlayer& player) const {
    player.levy.AddLevyDiscountPercent(percent);
    return true;
}

// Linux XP2 RVA 0x234f400
bool AdjustPlayerLevyDiscount::Remove(Simulation::Influence::EnvoyPlayer& player) const {
    player.levy.RemoveLevyDiscountPercent(percent);
    return true;
}

// Linux XP2 RVA 0x23aac10
bool AlliancePlayersShareSuzerain::Initialize(Simulation::Modifiers::Object source) {
    owner = std::move(source);
    return true;
}

// Linux XP2 RVA 0x23aac70
bool AlliancePlayersShareSuzerain::Apply(Simulation::Influence::EnvoyOrders& orders,
        const Simulation::Modifiers::Collections::DiplomaticRoster& groups) const {
    if (const auto pair = groups.AllianceFor(owner))
        orders.relations.SetSharesSuzerain(pair->first, pair->second, true, orders.turn);
    return true;
}

// Linux XP2 RVA 0x23aacc0
bool AlliancePlayersShareSuzerain::Remove(Simulation::Influence::EnvoyOrders& orders,
        const Simulation::Modifiers::Collections::DiplomaticRoster& groups) const {
    if (const auto pair = groups.AllianceFor(owner))
        orders.relations.SetSharesSuzerain(pair->first, pair->second, false, orders.turn);
    return true;
}

// Linux XP2 RVA 0x23d5130
bool AdjustPlayerSuzerainBonusDisabled::Initialize() { return true; }

// Linux XP2 RVA 0x23d5140
bool AdjustPlayerSuzerainBonusDisabled::Apply(Simulation::Influence::EnvoyOrders& orders, Simulation::Influence::Id owner) const {
    orders.ChangeSuzerainUniqueBonusDisabledCount(owner, 1);
    return true;
}

// Linux XP2 RVA 0x23d5160
bool AdjustPlayerSuzerainBonusDisabled::Remove(Simulation::Influence::EnvoyOrders& orders, Simulation::Influence::Id owner) const {
    orders.ChangeSuzerainUniqueBonusDisabledCount(owner, -1);
    return true;
}

// Linux XP2 RVA 0x23d5180
bool AdjustPlayerSuzerainBonusDisabled::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234f600
bool AdjustPlayerOpenBordersFromInfluence::Initialize(std::optional<Simulation::Influence::Id> player) {
    if (!player) return false;
    other = *player;
    return true;
}

// Linux XP2 RVA 0x234f630
bool AdjustPlayerOpenBordersFromInfluence::Apply(Simulation::Influence::EnvoyOrders& orders, Simulation::Influence::Id owner) const {
    orders.IncrementOpenBordersCount(owner, other);
    return true;
}

// Linux XP2 RVA 0x234f650
bool AdjustPlayerOpenBordersFromInfluence::Remove(Simulation::Influence::EnvoyOrders& orders, Simulation::Influence::Id owner) const {
    orders.DecrementOpenBordersCount(owner, other);
    return true;
}

// Linux XP2 RVA 0x234b220
bool AdjustDuplicateFirstInfluenceToken::Initialize(std::optional<Simulation::Influence::Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x234b2a0
bool AdjustDuplicateFirstInfluenceToken::Apply(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    if (!Simulation::Influence::CanGiveInfluence(player)) return false;
    p.ChangeDuplicateFirstTokens(player, amount);
    return true;
}

// Linux XP2 RVA 0x234b2e0
bool AdjustDuplicateFirstInfluenceToken::Remove(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    if (!Simulation::Influence::CanGiveInfluence(player)) return false;
    p.ChangeDuplicateFirstTokens(player, Simulation::Influence::subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2350ad0
bool AdjustPlayerTokenOnFirstMeeting::Initialize(std::optional<Simulation::Influence::Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2350b50
bool AdjustPlayerTokenOnFirstMeeting::Apply(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    if (!Simulation::Influence::CanGiveInfluence(player)) return false;
    p.ChangeTokensOnFirstToMeet(player, amount);
    return true;
}

// Linux XP2 RVA 0x2350b90
bool AdjustPlayerTokenOnFirstMeeting::Remove(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    if (!Simulation::Influence::CanGiveInfluence(player)) return false;
    p.ChangeTokensOnFirstToMeet(player, Simulation::Influence::subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x2350bf0
bool AdjustPlayerTokenOnTradeRouteStarted::Initialize(std::optional<Simulation::Influence::Id> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2350c70
bool AdjustPlayerTokenOnTradeRouteStarted::Apply(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    if (!Simulation::Influence::CanGiveInfluence(player)) return false;
    p.ChangeTokensOnTradeRouteStarted(player, amount);
    return true;
}

// Linux XP2 RVA 0x2350cb0
bool AdjustPlayerTokenOnTradeRouteStarted::Remove(GameCore::Player::Influence& p, const Simulation::Influence::Player& player) const {
    if (!Simulation::Influence::CanGiveInfluence(player)) return false;
    p.ChangeTokensOnTradeRouteStarted(player, Simulation::Influence::subtract(0, amount));
    return true;
}

// Linux XP2 RVA 0x234b340
bool AdjustDuplicateInfluenceTokenWhenRivalGovernment::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234b3c0
bool AdjustDuplicateInfluenceTokenWhenRivalGovernment::Apply(PlayerReference player) {
    player->EditInfluence()->ChangeDuplicateTokensWhenRivalGovernment(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234b3e0
bool AdjustDuplicateInfluenceTokenWhenRivalGovernment::Remove(PlayerReference player) {
    player->EditInfluence()->ChangeDuplicateTokensWhenRivalGovernment(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x234b420
bool AdjustDuplicateInfluenceTokenWhenTradeRouteTo::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234b4a0
bool AdjustDuplicateInfluenceTokenWhenTradeRouteTo::Apply(PlayerReference player) {
    player->EditInfluence()->ChangeDuplicateTokensWhenTradeRouteTo(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234b4c0
bool AdjustDuplicateInfluenceTokenWhenTradeRouteTo::Remove(PlayerReference player) {
    player->EditInfluence()->ChangeDuplicateTokensWhenTradeRouteTo(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a4f80
bool AdjustDuplicateInfluenceTokenWhenSameReligion::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a5000
bool AdjustDuplicateInfluenceTokenWhenSameReligion::Apply(PlayerReference player) {
    player->EditInfluence()->ChangeDuplicateTokensWhenSameReligion(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a5020
bool AdjustDuplicateInfluenceTokenWhenSameReligion::Remove(PlayerReference player) {
    player->EditInfluence()->ChangeDuplicateTokensWhenSameReligion(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x2352810
bool AdjustPlayerYieldChangePerTributary::Initialize(std::optional<Simulation::Influence::Id> definition,
                                                      std::optional<Simulation::Influence::Id> amount_q8) {
    yield = definition.value_or(0);
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23528d0
bool AdjustPlayerYieldChangePerTributary::Apply(Simulation::Influence::EnvoyPlayer& p) const {
    p.ChangeYieldPerTributary(yield, Simulation::Influence::product(amount, 256));
    return true;
}

// Linux XP2 RVA 0x2352920
bool AdjustPlayerYieldChangePerTributary::Remove(Simulation::Influence::EnvoyPlayer& p) const {
    p.ChangeYieldPerTributary(yield, Simulation::Influence::product(amount, -256));
    return true;
}

// Linux XP2 RVA 0x2352990
bool AdjustPlayerYieldChangePerUsedInfluenceToken::Initialize(std::optional<Simulation::Influence::Id> definition,
                                                               std::optional<Simulation::Influence::Id> amount_q8) {
    yield = definition.value_or(0);
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2352a50
bool AdjustPlayerYieldChangePerUsedInfluenceToken::Apply(Simulation::Influence::EnvoyPlayer& p) const {
    p.ChangeYieldPerGivenToken(yield, Simulation::Influence::product(amount, 256));
    return true;
}

// Linux XP2 RVA 0x2352aa0
bool AdjustPlayerYieldChangePerUsedInfluenceToken::Remove(Simulation::Influence::EnvoyPlayer& p) const {
    p.ChangeYieldPerGivenToken(yield, Simulation::Influence::product(amount, -256));
    return true;
}

// Linux XP2 RVA 0x2352c90
bool AdjustPlayerYieldModifierPerTributary::Initialize(std::optional<Simulation::Influence::Id> definition,
                                                        std::optional<Simulation::Influence::Id> amount_q8) {
    yield = definition.value_or(0);
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2352d50
bool AdjustPlayerYieldModifierPerTributary::Apply(Simulation::Influence::EnvoyPlayer& p) const {
    p.ChangeYieldModifierPerTributary(yield, Simulation::Influence::product(amount, 256));
    return true;
}

// Linux XP2 RVA 0x2352da0
bool AdjustPlayerYieldModifierPerTributary::Remove(Simulation::Influence::EnvoyPlayer& p) const {
    p.ChangeYieldModifierPerTributary(yield, Simulation::Influence::product(amount, -256));
    return true;
}

// Linux XP2 RVA 0x23a4730
const char* AdjustDisableInfluence::GetTypeName() { return "EFFECT_ADJUST_DISABLE_INFLUENCE"; }

// Linux XP2 RVA 0x23a4740
void AdjustDisableInfluence::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2580e70
void AdjustDisableInfluence::Construct() {
    /* XP2 assembly
    0x2580e70: push   rbx
    0x2580e71: mov    rbx,rdi
    0x2580e74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2580e79: mov    rax,QWORD PTR [rip+0x1586210]        # 3b07090 <vtable for GameEffects::Effects::AdjustDisableInfluence+0xb59f8>
    0x2580e80: add    rax,0x10
    0x2580e84: mov    QWORD PTR [rbx],rax
    0x2580e87: pop    rbx
    0x2580e88: ret
    */
    ::xp2::unimplemented(0x2580e70);
}

// Linux XP2 RVA 0x234b200
const char* AdjustDuplicateFirstInfluenceToken::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_FIRST_INFLUENCE_TOKEN"; }

// Linux XP2 RVA 0x234b210
void AdjustDuplicateFirstInfluenceToken::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2486450
void AdjustDuplicateFirstInfluenceToken::Construct() {
    /* XP2 assembly
    0x2486450: push   rbx
    0x2486451: mov    rbx,rdi
    0x2486454: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2486459: mov    rax,QWORD PTR [rip+0x1685cc8]        # 3b0c128 <vtable for GameEffects::Effects::AdjustDuplicateFirstInfluenceToken+0xcf180>
    0x2486460: add    rax,0x10
    0x2486464: mov    QWORD PTR [rbx],rax
    0x2486467: pop    rbx
    0x2486468: ret
    */
    ::xp2::unimplemented(0x2486450);
}

// Linux XP2 RVA 0x234b320
const char* AdjustDuplicateInfluenceTokenWhenRivalGovernment::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_RIVAL_GOVERNMENT"; }

// Linux XP2 RVA 0x234b330
void AdjustDuplicateInfluenceTokenWhenRivalGovernment::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a4f60
const char* AdjustDuplicateInfluenceTokenWhenSameReligion::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_SAME_RELIGION"; }

// Linux XP2 RVA 0x23a4f70
void AdjustDuplicateInfluenceTokenWhenSameReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234b400
const char* AdjustDuplicateInfluenceTokenWhenTradeRouteTo::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_TRADE_ROUTE_TO"; }

// Linux XP2 RVA 0x234b410
void AdjustDuplicateInfluenceTokenWhenTradeRouteTo::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234db00
const char* AdjustInfluencePointsPerTurn::GetTypeName() { return "EFFECT_ADJUST_INFLUENCE_POINTS_PER_TURN"; }

// Linux XP2 RVA 0x234db10
void AdjustInfluencePointsPerTurn::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24910e0
void AdjustInfluencePointsPerTurn::Construct() {
    /* XP2 assembly
    0x24910e0: push   rbx
    0x24910e1: mov    rbx,rdi
    0x24910e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24910e9: mov    rax,QWORD PTR [rip+0x168d258]        # 3b1e348 <vtable for GameEffects::Effects::AdjustInfluencePointsPerTurn+0xdffb0>
    0x24910f0: add    rax,0x10
    0x24910f4: mov    QWORD PTR [rbx],rax
    0x24910f7: pop    rbx
    0x24910f8: ret
    */
    ::xp2::unimplemented(0x24910e0);
}

// Linux XP2 RVA 0x234f340
const char* AdjustPlayerLevyDiscount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_LEVY_DISCOUNT_PERCENT"; }

// Linux XP2 RVA 0x234f350
void AdjustPlayerLevyDiscount::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24982e0
void AdjustPlayerLevyDiscount::Construct() {
    /* XP2 assembly
    0x24982e0: push   rbx
    0x24982e1: mov    rbx,rdi
    0x24982e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24982e9: mov    rax,QWORD PTR [rip+0x1686360]        # 3b1e650 <vtable for GameEffects::Effects::AdjustPlayerLevyDiscount+0xdf598>
    0x24982f0: add    rax,0x10
    0x24982f4: mov    QWORD PTR [rbx],rax
    0x24982f7: pop    rbx
    0x24982f8: ret
    */
    ::xp2::unimplemented(0x24982e0);
}

// Linux XP2 RVA 0x234f5e0
const char* AdjustPlayerOpenBordersFromInfluence::GetTypeName() { return "EFFECT_ADJUST_PLAYER_OPEN_BORDERS_FROM_INFLUENCE"; }

// Linux XP2 RVA 0x234f5f0
void AdjustPlayerOpenBordersFromInfluence::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2499300
void AdjustPlayerOpenBordersFromInfluence::Construct() {
    /* XP2 assembly
    0x2499300: push   rbx
    0x2499301: mov    rbx,rdi
    0x2499304: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2499309: mov    rax,QWORD PTR [rip+0x167ffc0]        # 3b192d0 <vtable for GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence+0xda038>
    0x2499310: add    rax,0x10
    0x2499314: mov    QWORD PTR [rbx],rax
    0x2499317: pop    rbx
    0x2499318: ret
    */
    ::xp2::unimplemented(0x2499300);
}

// Linux XP2 RVA 0x23d5110
const char* AdjustPlayerSuzerainBonusDisabled::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SUZERAIN_BONUS_DISABLED"; }

// Linux XP2 RVA 0x23d5120
void AdjustPlayerSuzerainBonusDisabled::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26056e0
void AdjustPlayerSuzerainBonusDisabled::Construct() {
    /* XP2 assembly
    0x26056e0: push   rbx
    0x26056e1: mov    rbx,rdi
    0x26056e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26056e9: mov    rax,QWORD PTR [rip+0x1517b10]        # 3b1d200 <vtable for GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled+0xc1578>
    0x26056f0: add    rax,0x10
    0x26056f4: mov    QWORD PTR [rbx],rax
    0x26056f7: pop    rbx
    0x26056f8: ret
    */
    ::xp2::unimplemented(0x26056e0);
}

// Linux XP2 RVA 0x2350ab0
const char* AdjustPlayerTokenOnFirstMeeting::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOKEN_ON_FIRST_MEETING"; }

// Linux XP2 RVA 0x2350ac0
void AdjustPlayerTokenOnFirstMeeting::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x249dac0
void AdjustPlayerTokenOnFirstMeeting::Construct() {
    /* XP2 assembly
    0x249dac0: push   rbx
    0x249dac1: mov    rbx,rdi
    0x249dac4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249dac9: mov    rax,QWORD PTR [rip+0x1681be8]        # 3b1f6b8 <vtable for GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting+0xdfc10>
    0x249dad0: add    rax,0x10
    0x249dad4: mov    QWORD PTR [rbx],rax
    0x249dad7: pop    rbx
    0x249dad8: ret
    */
    ::xp2::unimplemented(0x249dac0);
}

// Linux XP2 RVA 0x2350bd0
const char* AdjustPlayerTokenOnTradeRouteStarted::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOKEN_ON_TRADE_ROUTE_STARTED"; }

// Linux XP2 RVA 0x2350be0
void AdjustPlayerTokenOnTradeRouteStarted::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x249e020
void AdjustPlayerTokenOnTradeRouteStarted::Construct() {
    /* XP2 assembly
    0x249e020: push   rbx
    0x249e021: mov    rbx,rdi
    0x249e024: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249e029: mov    rax,QWORD PTR [rip+0x167b708]        # 3b19738 <vtable for GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted+0xd9bf0>
    0x249e030: add    rax,0x10
    0x249e034: mov    QWORD PTR [rbx],rax
    0x249e037: pop    rbx
    0x249e038: ret
    */
    ::xp2::unimplemented(0x249e020);
}

// Linux XP2 RVA 0x23527f0
const char* AdjustPlayerYieldChangePerTributary::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_TRIBUTARY"; }

// Linux XP2 RVA 0x2352800
void AdjustPlayerYieldChangePerTributary::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a5610
void AdjustPlayerYieldChangePerTributary::Construct() {
    /* XP2 assembly
    0x24a5610: push   rbx
    0x24a5611: mov    rbx,rdi
    0x24a5614: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a5619: mov    rax,QWORD PTR [rip+0x16746e8]        # 3b19d08 <vtable for GameEffects::Effects::AdjustPlayerYieldChangePerTributary+0xd94a0>
    0x24a5620: add    rax,0x10
    0x24a5624: mov    QWORD PTR [rbx],rax
    0x24a5627: pop    rbx
    0x24a5628: ret
    */
    ::xp2::unimplemented(0x24a5610);
}

// Linux XP2 RVA 0x2352970
const char* AdjustPlayerYieldChangePerUsedInfluenceToken::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_USED_INFLUENCE_TOKEN"; }

// Linux XP2 RVA 0x2352980
void AdjustPlayerYieldChangePerUsedInfluenceToken::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a5b70
void AdjustPlayerYieldChangePerUsedInfluenceToken::Construct() {
    /* XP2 assembly
    0x24a5b70: push   rbx
    0x24a5b71: mov    rbx,rdi
    0x24a5b74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a5b79: mov    rax,QWORD PTR [rip+0x167a0b0]        # 3b1fc30 <vtable for GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken+0xdf328>
    0x24a5b80: add    rax,0x10
    0x24a5b84: mov    QWORD PTR [rbx],rax
    0x24a5b87: pop    rbx
    0x24a5b88: ret
    */
    ::xp2::unimplemented(0x24a5b70);
}

// Linux XP2 RVA 0x2352c70
const char* AdjustPlayerYieldModifierPerTributary::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_MODIFIER_PER_TRIBUTARY"; }

// Linux XP2 RVA 0x2352c80
void AdjustPlayerYieldModifierPerTributary::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a6630
void AdjustPlayerYieldModifierPerTributary::Construct() {
    /* XP2 assembly
    0x24a6630: push   rbx
    0x24a6631: mov    rbx,rdi
    0x24a6634: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a6639: mov    rax,QWORD PTR [rip+0x1671108]        # 3b17748 <vtable for GameEffects::Effects::AdjustPlayerYieldModifierPerTributary+0xd6d00>
    0x24a6640: add    rax,0x10
    0x24a6644: mov    QWORD PTR [rbx],rax
    0x24a6647: pop    rbx
    0x24a6648: ret
    */
    ::xp2::unimplemented(0x24a6630);
}

// Linux XP2 RVA 0x23aabf0
const char* AlliancePlayersShareSuzerain::GetTypeName() { return "EFFECT_ALLIANCE_SHARE_SUZERAIN"; }

// Linux XP2 RVA 0x23aac00
void AlliancePlayersShareSuzerain::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x259a430
void AlliancePlayersShareSuzerain::Construct() {
    /* XP2 assembly
    0x259a430: push   rbx
    0x259a431: mov    rbx,rdi
    0x259a434: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x259a439: mov    rax,QWORD PTR [rip+0x157c168]        # 3b165a8 <vtable for GameEffects::Effects::AlliancePlayersShareSuzerain+0xc1f70>
    0x259a440: add    rax,0x10
    0x259a444: mov    QWORD PTR [rbx],rax
    0x259a447: xorps  xmm0,xmm0
    0x259a44a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259a44e: pop    rbx
    0x259a44f: ret
    */
    ::xp2::unimplemented(0x259a430);
}

} // namespace GameEffects::Effects
