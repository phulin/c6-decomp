#include "GameEffects/Effects/DiplomacyAgendaWithShieldOrOnIt.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>
#include <limits>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2365140
const char* DiplomacyAgendaWithShieldOrOnIt::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_WITH_SHIELD_OR_ON_IT"; }

// Linux XP2 RVA 0x2365150
void DiplomacyAgendaWithShieldOrOnIt::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2365160
bool DiplomacyAgendaWithShieldOrOnIt::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_iWentToWarBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("WentToWarBonus", 6 * 256));
    m_iMinWarLengthTurns = GameCore::FixedPoint::AsInt(args.GetNumericValue("MinWarLengthTuns", 11 * 256));
    m_iAvoidedWarPenalty = GameCore::FixedPoint::AsInt(args.GetNumericValue("AvoidedWarPenalty", -4 * 256));
    m_iturnsToRampAWP = GameCore::FixedPoint::AsInt(args.GetNumericValue("AvoidedWarPenaltyTurnsToRampUp", 15 * 256));
    m_iPaidForPeacePenalty = GameCore::FixedPoint::AsInt(args.GetNumericValue("PaidForPeacePenalty", -8 * 256));
    m_iturnsToFadeP4P = GameCore::FixedPoint::AsInt(args.GetNumericValue("PaidForPeacePenaltyTurnsToFadeOut", 30 * 256));
    m_iMaxDiploMagnitude = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxDiploModifierMagnitude", 10 * 256));
    m_iHighScoreThreshold = GameCore::FixedPoint::AsInt(args.GetNumericValue("HighThreshold", 5 * 256));
    m_iLowScoreThreshold = GameCore::FixedPoint::AsInt(args.GetNumericValue("LowThreshold", -5 * 256));
    return true;
}

// Linux XP2 RVA 0x2365480
const char * DiplomacyAgendaWithShieldOrOnIt::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int score = int(other) == -1 ? 0 : GetCurrentValue(other);
    if (score > m_iHighScoreThreshold) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_WITH_SHIELD_OR_ON_IT_POSITIVE";
    if (score < m_iLowScoreThreshold) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_WITH_SHIELD_OR_ON_IT_NEGATIVE";
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_WITH_SHIELD_OR_ON_IT";
}

// Linux XP2 RVA 0x23654d0
int DiplomacyAgendaWithShieldOrOnIt::CalculateScore(GameCore::PlayerTypes otherPlayer) const {
    using GameCore::FixedPoint;
    constexpr unsigned wentToWar = 0x84c5abf2;
    constexpr unsigned paidForPeace = 0xc704ab6b;
    const auto roundOut = [](FixedPoint amount) {
        return amount >= FixedPoint(0) ? amount.Ceil() : amount.Floor();
    };
    const int turn = Context().turn;
    auto* owner = GetOwner();
    const int other = int(otherPlayer);
    const auto& relations = Context().relations;
    if (!owner->GetDiplomacy()->HasMet(other, relations)) return 0;
    (void)owner->GetDiplomacy()->GetBlackboard();
    auto* subject = owner->game->EditPlayer(other);
    int peaceTurns = std::numeric_limits<int>::max();
    int warTurns = 0;
    for (const int id : owner->game->GetPlayerManager().GetWasEverAliveMajorIDs()) {
        if (id == other) continue;
        const bool atWar = relations.IsAtWar(other, id);
        const int changed = subject->GetDiplomacy()->GetAtWarChangeTurn(id, relations);
        const int elapsed = static_cast<int>(unsigned(turn) - changed);
        if (atWar) {
            // XP2 stops at the first current war, irrespective of later durations.
            warTurns = elapsed;
            peaceTurns = 0;
            break;
        }
        peaceTurns = std::min(peaceTurns, std::min(std::max(1, elapsed), m_iturnsToRampAWP));
    }

    unsigned total = 0;
    if (peaceTurns > 0) {
        const auto ramp = FixedPoint(std::min(peaceTurns, m_iturnsToRampAWP)) / FixedPoint(m_iturnsToRampAWP);
        total = roundOut(ramp * FixedPoint(m_iAvoidedWarPenalty));
        if (owner->GetDiplomacy()->GetIncursionsSince(other, wentToWar, -1) > 0) {
            const int bonus = roundOut(FixedPoint(m_iWentToWarBonus) * (FixedPoint(1) - ramp));
            if (bonus <= 0) owner->EditDiplomacy()->ClearIncursionData(other, wentToWar);
            total += bonus;
        }
    } else if (warTurns >= m_iMinWarLengthTurns) {
        total = m_iWentToWarBonus;
        if (owner->GetDiplomacy()->GetIncursionsSince(other, wentToWar, -1) <= 0)
            owner->EditDiplomacy()->AddIncursionData(other, wentToWar, turn);
    }

    std::vector<GameCore::Player::IncursionData> payments;
    if (owner->GetDiplomacy()->GetIncursionsSince(other, paidForPeace, -1, &payments) > 0) {
        for (const auto& payment : payments) {
            const int age = std::max(0, static_cast<int>(unsigned(turn) - payment.turn));
            const int remaining = m_iturnsToFadeP4P - std::min(age, m_iturnsToFadeP4P);
            const auto weight = FixedPoint(remaining) / FixedPoint(m_iturnsToFadeP4P);
            total += roundOut(FixedPoint(m_iPaidForPeacePenalty) * weight);
        }
    }
    const int minimum = static_cast<int>(0u - m_iMaxDiploMagnitude);
    const int score = std::min(m_iMaxDiploMagnitude, std::max(minimum, static_cast<int>(total)));
    return score > m_iHighScoreThreshold || score < m_iLowScoreThreshold ? score : 0;
}

// Linux XP2 RVA 0x2365970
bool DiplomacyAgendaWithShieldOrOnIt::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    SetModifierValue(CalculateScore(GameCore::PlayerTypes(object->GetID())));
    DiplomacySimpleEffect::Apply(object, modifierId);
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23659c0
bool DiplomacyAgendaWithShieldOrOnIt::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23659d0
bool DiplomacyAgendaWithShieldOrOnIt::SupportsRemove() const { return false; }

// XP2 pending 0x23659e0
void DiplomacyAgendaWithShieldOrOnIt::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23659e0: push   rbx
    0x23659e1: sub    rsp,0x10
    0x23659e5: mov    rax,QWORD PTR [rcx]
    0x23659e8: mov    QWORD PTR [rsp],rax
    0x23659ec: mov    rax,QWORD PTR [rcx+0x8]
    0x23659f0: mov    QWORD PTR [rsp+0x8],rax
    0x23659f5: test   rax,rax
    0x23659f8: je     2365a03
    0x23659fa: lock add QWORD PTR [rax+0x8],0x1
    0x2365a03: mov    rcx,rsp
    0x2365a06: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2365a0b: mov    rdi,rsp
    0x2365a0e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2365a13: add    rsp,0x10
    0x2365a17: pop    rbx
    0x2365a18: ret
    0x2365a19: mov    rbx,rax
    0x2365a1c: mov    rdi,rsp
    0x2365a1f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2365a24: mov    rdi,rbx
    0x2365a27: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23659e0);
}

} // namespace GameEffects::Effects
