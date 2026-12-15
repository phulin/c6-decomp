#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/EventInterfaces.hpp"
#include "GameEffects/Effects/EnvoyOrders.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

namespace GameEffects::Effects {
namespace {

const Simulation::Influence::Observer& Observer(PlayerReference player) {
    if (const auto* upkeep = player->active_upkeep()) return upkeep->observe_influence;
    return player->game->GetSignals().envoys->players.at(player->GetID()).observe;
}

} // namespace

// Linux XP2 RVA 0x234db20
bool AdjustInfluencePointsPerTurn::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234dba0
bool AdjustInfluencePointsPerTurn::Apply(PlayerReference player) {
    player->EditInfluence()->ChangeBasePointsPerTurn(GameCore::FixedPoint(m_Amount), Observer(player));
    return true;
}

// Linux XP2 RVA 0x234dbe0
bool AdjustInfluencePointsPerTurn::Remove(PlayerReference player) {
    player->EditInfluence()->ChangeBasePointsPerTurn(
        GameCore::FixedPoint(static_cast<int>(0u - m_Amount)), Observer(player));
    return true;
}

// Linux XP2 RVA 0x23a4750
bool AdjustDisableInfluence::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bDisable = args.GetBooleanValue("Disable", false);
    return true;
}

// Linux XP2 RVA 0x23a47b0
bool AdjustDisableInfluence::Apply(PlayerReference player) {
    player->EditInfluence()->SetNotEarningPoints(m_bDisable);
    return true;
}

// Linux XP2 RVA 0x23a47d0
bool AdjustDisableInfluence::Remove(PlayerReference player) {
    player->EditInfluence()->SetNotEarningPoints(!m_bDisable);
    return true;
}

// Linux XP2 RVA 0x23a4800
bool AdjustDisableInfluence::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234f360
bool AdjustPlayerLevyDiscount::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iPercent = GameCore::FixedPoint::AsInt(args.GetNumericValue("Percent", 0));
    return true;
}

// Linux XP2 RVA 0x234f3e0
bool AdjustPlayerLevyDiscount::Apply(PlayerReference player) {
    player->EditInfluence()->AddLevyDiscountPercent(m_iPercent);
    return true;
}

// Linux XP2 RVA 0x234f400
bool AdjustPlayerLevyDiscount::Remove(PlayerReference player) {
    player->EditInfluence()->RemoveLevyDiscountPercent(m_iPercent);
    return true;
}

// Linux XP2 RVA 0x23aac10
bool AlliancePlayersShareSuzerain::Initialize(const EffectParameters& parameters) {
    m_Owner = parameters.Owner;
    return true;
}

// Linux XP2 RVA 0x23aac70
bool AlliancePlayersShareSuzerain::Apply(const ModifierObjectReference&, int) {
    auto* alliance = m_Owner ? m_Owner->QueryInterface<IAllianceInterface>() : nullptr;
    if (alliance) {
        const int first = int(std::get<0>(alliance->GetAlliance()));
        const int second = int(std::get<1>(alliance->GetAlliance()));
        auto* game = Simulation::Diplomacy::ActiveGame();
        auto* relations = game ? Simulation::Diplomacy::Relations(*game) : nullptr;
        if (!relations) return false;
        relations->SetSharesSuzerain(first, second, true, game->GetCurrentGameTurn());
    }
    return true;
}

// Linux XP2 RVA 0x23aacc0
bool AlliancePlayersShareSuzerain::Remove(const ModifierObjectReference&, int) {
    auto* alliance = m_Owner ? m_Owner->QueryInterface<IAllianceInterface>() : nullptr;
    if (alliance) {
        const int first = int(std::get<0>(alliance->GetAlliance()));
        const int second = int(std::get<1>(alliance->GetAlliance()));
        auto* game = Simulation::Diplomacy::ActiveGame();
        auto* relations = game ? Simulation::Diplomacy::Relations(*game) : nullptr;
        if (!relations) return false;
        relations->SetSharesSuzerain(first, second, false, game->GetCurrentGameTurn());
    }
    return true;
}

// Linux XP2 RVA 0x23d5130
bool AdjustPlayerSuzerainBonusDisabled::Initialize(const EffectParameters&) { return true; }

// Linux XP2 RVA 0x23d5140
bool AdjustPlayerSuzerainBonusDisabled::Apply(PlayerReference player) {
    player->EditInfluence()->ChangeSuzerainUniqueBonusDisabledCount(1);
    return true;
}

// Linux XP2 RVA 0x23d5160
bool AdjustPlayerSuzerainBonusDisabled::Remove(PlayerReference player) {
    player->EditInfluence()->ChangeSuzerainUniqueBonusDisabledCount(-1);
    return true;
}

// Linux XP2 RVA 0x23d5180
bool AdjustPlayerSuzerainBonusDisabled::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234f600
bool AdjustPlayerOpenBordersFromInfluence::Initialize(const EffectParameters& parameters) {
    const auto* owner = parameters.Owner ? parameters.Owner->TryQueryInterface<IPlayerInterface>() : nullptr;
    if (!owner) return false;
    m_OwnerID = owner->GetPlayerId();
    return true;
}

// Linux XP2 RVA 0x234f630
bool AdjustPlayerOpenBordersFromInfluence::Apply(PlayerReference player) {
    player->EditInfluence()->IncrementOpenBordersCount(m_OwnerID);
    return true;
}

// Linux XP2 RVA 0x234f650
bool AdjustPlayerOpenBordersFromInfluence::Remove(PlayerReference player) {
    player->EditInfluence()->DecrementOpenBordersCount(m_OwnerID);
    return true;
}

// Linux XP2 RVA 0x234b220
bool AdjustDuplicateFirstInfluenceToken::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234b2a0
bool AdjustDuplicateFirstInfluenceToken::Apply(PlayerReference player) {
    if (!Simulation::Influence::CanGiveInfluence(Simulation::Influence::Giver(*player))) return false;
    player->EditInfluence()->ChangeDuplicateFirstTokens(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234b2e0
bool AdjustDuplicateFirstInfluenceToken::Remove(PlayerReference player) {
    if (!Simulation::Influence::CanGiveInfluence(Simulation::Influence::Giver(*player))) return false;
    player->EditInfluence()->ChangeDuplicateFirstTokens(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x2350ad0
bool AdjustPlayerTokenOnFirstMeeting::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2350b50
bool AdjustPlayerTokenOnFirstMeeting::Apply(PlayerReference player) {
    if (!Simulation::Influence::CanGiveInfluence(Simulation::Influence::Giver(*player))) return false;
    player->EditInfluence()->ChangeTokensOnFirstToMeet(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2350b90
bool AdjustPlayerTokenOnFirstMeeting::Remove(PlayerReference player) {
    if (!Simulation::Influence::CanGiveInfluence(Simulation::Influence::Giver(*player))) return false;
    player->EditInfluence()->ChangeTokensOnFirstToMeet(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x2350bf0
bool AdjustPlayerTokenOnTradeRouteStarted::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2350c70
bool AdjustPlayerTokenOnTradeRouteStarted::Apply(PlayerReference player) {
    if (!Simulation::Influence::CanGiveInfluence(Simulation::Influence::Giver(*player))) return false;
    player->EditInfluence()->ChangeTokensOnTradeRouteStarted(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2350cb0
bool AdjustPlayerTokenOnTradeRouteStarted::Remove(PlayerReference player) {
    if (!Simulation::Influence::CanGiveInfluence(Simulation::Influence::Giver(*player))) return false;
    player->EditInfluence()->ChangeTokensOnTradeRouteStarted(static_cast<int>(0u - m_Amount));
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
bool AdjustPlayerYieldChangePerTributary::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23528d0
bool AdjustPlayerYieldChangePerTributary::Apply(PlayerReference player) {
    player->EditInfluence()->ChangeYieldPerTributary(m_Yield, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2352920
bool AdjustPlayerYieldChangePerTributary::Remove(PlayerReference player) {
    player->EditInfluence()->ChangeYieldPerTributary(m_Yield, GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

// Linux XP2 RVA 0x2352990
bool AdjustPlayerYieldChangePerUsedInfluenceToken::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2352a50
bool AdjustPlayerYieldChangePerUsedInfluenceToken::Apply(PlayerReference player) {
    player->EditInfluence()->ChangeYieldPerGivenToken(m_Yield, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2352aa0
bool AdjustPlayerYieldChangePerUsedInfluenceToken::Remove(PlayerReference player) {
    player->EditInfluence()->ChangeYieldPerGivenToken(m_Yield, GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

// Linux XP2 RVA 0x2352c90
bool AdjustPlayerYieldModifierPerTributary::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2352d50
bool AdjustPlayerYieldModifierPerTributary::Apply(PlayerReference player) {
    player->EditInfluence()->ChangeYieldModifierPerTributary(m_Yield, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2352da0
bool AdjustPlayerYieldModifierPerTributary::Remove(PlayerReference player) {
    player->EditInfluence()->ChangeYieldModifierPerTributary(m_Yield, GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

// Linux XP2 RVA 0x23a4730
const char* AdjustDisableInfluence::GetTypeName() { return "EFFECT_ADJUST_DISABLE_INFLUENCE"; }

// Linux XP2 RVA 0x23a4740
void AdjustDisableInfluence::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234b200
const char* AdjustDuplicateFirstInfluenceToken::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_FIRST_INFLUENCE_TOKEN"; }

// Linux XP2 RVA 0x234b210
void AdjustDuplicateFirstInfluenceToken::GetTypeInfo(GameEffects::TypeInfo&) {}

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

// Linux XP2 RVA 0x234f340
const char* AdjustPlayerLevyDiscount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_LEVY_DISCOUNT_PERCENT"; }

// Linux XP2 RVA 0x234f350
void AdjustPlayerLevyDiscount::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234f5e0
const char* AdjustPlayerOpenBordersFromInfluence::GetTypeName() { return "EFFECT_ADJUST_PLAYER_OPEN_BORDERS_FROM_INFLUENCE"; }

// Linux XP2 RVA 0x234f5f0
void AdjustPlayerOpenBordersFromInfluence::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d5110
const char* AdjustPlayerSuzerainBonusDisabled::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SUZERAIN_BONUS_DISABLED"; }

// Linux XP2 RVA 0x23d5120
void AdjustPlayerSuzerainBonusDisabled::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2350ab0
const char* AdjustPlayerTokenOnFirstMeeting::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOKEN_ON_FIRST_MEETING"; }

// Linux XP2 RVA 0x2350ac0
void AdjustPlayerTokenOnFirstMeeting::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2350bd0
const char* AdjustPlayerTokenOnTradeRouteStarted::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOKEN_ON_TRADE_ROUTE_STARTED"; }

// Linux XP2 RVA 0x2350be0
void AdjustPlayerTokenOnTradeRouteStarted::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23527f0
const char* AdjustPlayerYieldChangePerTributary::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_TRIBUTARY"; }

// Linux XP2 RVA 0x2352800
void AdjustPlayerYieldChangePerTributary::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2352970
const char* AdjustPlayerYieldChangePerUsedInfluenceToken::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_USED_INFLUENCE_TOKEN"; }

// Linux XP2 RVA 0x2352980
void AdjustPlayerYieldChangePerUsedInfluenceToken::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2352c70
const char* AdjustPlayerYieldModifierPerTributary::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_MODIFIER_PER_TRIBUTARY"; }

// Linux XP2 RVA 0x2352c80
void AdjustPlayerYieldModifierPerTributary::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23aabf0
const char* AlliancePlayersShareSuzerain::GetTypeName() { return "EFFECT_ALLIANCE_SHARE_SUZERAIN"; }

// Linux XP2 RVA 0x23aac00
void AlliancePlayersShareSuzerain::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
