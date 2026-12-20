#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Influence.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x208ec40
int Influence::GetTokensToGive() const {
    return m_iTokensToGive.get();
}

// Linux XP2 RVA 0x208ec50
int Influence::GetTokensPerThreshold() const {
    return m_iTokensPerThreshold.get();
}

// Linux XP2 RVA 0x208ec70
int Influence::GetDuplicateTokensWhenSameReligion() const {
    return m_iDuplicateTokensWhenSameReligion.get();
}

// Linux XP2 RVA 0x20dec50
int Influence::GetPointsThreshold() const {
    return m_iPointsThreshold.get();
}

// Linux XP2 RVA 0x2420f40
void Influence::ChangeDuplicateFirstTokens(int change) {
    SetDuplicateFirstTokens(GetDuplicateFirstTokens() + change);
}

// Linux XP2 RVA 0x2420f80
void Influence::ChangeDuplicateTokensWhenRivalGovernment(int change) {
    SetDuplicateTokensWhenRivalGovernment(GetDuplicateTokensWhenRivalGovernment() + change);
}

// Linux XP2 RVA 0x2420fc0
void Influence::ChangeDuplicateTokensWhenTradeRouteTo(int change) {
    SetDuplicateTokensWhenTradeRouteTo(GetDuplicateTokensWhenTradeRouteTo() + change);
}

// Linux XP2 RVA 0x2421aa0
void Influence::ChangeTokensOnFirstToMeet(int change) {
    SetTokensOnFirstToMeet(GetTokensOnFirstToMeet() + change);
}

// Linux XP2 RVA 0x2421ae0
void Influence::ChangeTokensOnTradeRouteStarted(int change) {
    SetTokensOnTradeRouteStarted(GetTokensOnTradeRouteStarted() + change);
}

// Linux XP2 RVA 0x2423e90
void Influence::ChangeTokensToGive(int change) {
    SetTokensToGive(GetTokensToGive() + change);
}

// Linux XP2 RVA 0x24287f0
void Influence::SetNotEarningPoints(bool bNewValue) {
    m_bNotEarningPoints = bNewValue;
}

// Linux XP2 RVA 0x2428900
void Influence::ChangeDuplicateTokensWhenSameReligion(int change) {
    SetDuplicateTokensWhenSameReligion(GetDuplicateTokensWhenSameReligion() + change);
}

// Linux XP2 RVA 0x243ada0
int Influence::GetDuplicateFirstTokens() const {
    return m_iDuplicateFirstTokens.get();
}

// Linux XP2 RVA 0x243adb0
int Influence::GetDuplicateTokensWhenRivalGovernment() const {
    return m_iDuplicateTokensWhenRivalGovernment.get();
}

// Linux XP2 RVA 0x243adc0
int Influence::GetDuplicateTokensWhenTradeRouteTo() const {
    return m_iDuplicateTokensWhenTradeRouteTo.get();
}

// Linux XP2 RVA 0x243b470
int Influence::GetTokensOnFirstToMeet() const {
    return m_iTokensOnFirstToMeet.get();
}

// Linux XP2 RVA 0x243b480
int Influence::GetTokensOnTradeRouteStarted() const {
    return m_iTokensOnTradeRouteStarted.get();
}

// Linux XP2 RVA 0x27de9c0
GameCore::FixedPoint Influence::GetPointsEarned() const {
    return m_xPointsEarned.get();
}

// Linux XP2 RVA 0x2b21830
void Influence::SetDuplicateFirstTokens(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iDuplicateFirstTokens = value;
    }
}

// Linux XP2 RVA 0x2b21870
void Influence::SetTokensOnFirstToMeet(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iTokensOnFirstToMeet = value;
    }
}

// Linux XP2 RVA 0x2b218b0
void Influence::SetTokensOnTradeRouteStarted(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iTokensOnTradeRouteStarted = value;
    }
}

// Linux XP2 RVA 0x2b218f0
void Influence::SetDuplicateTokensWhenRivalGovernment(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iDuplicateTokensWhenRivalGovernment = value;
    }
}

// Linux XP2 RVA 0x2b21930
void Influence::SetDuplicateTokensWhenTradeRouteTo(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iDuplicateTokensWhenTradeRouteTo = value;
    }
}

// Linux XP2 RVA 0x2b21970
void Influence::SetDuplicateTokensWhenSameReligion(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iDuplicateTokensWhenSameReligion = value;
    }
}

// Linux XP2 RVA 0x2b22680
bool Influence::IsGivingTokensConsidered() const {
    return m_bGivingTokensConsidered;
}

// Linux XP2 RVA 0x2b24290
void Influence::AddLevyDiscountPercent(int iNewValue) {
    m_aiLevyDiscountPercent.edit().push_back(iNewValue);
}

// Linux XP2 RVA 0x2b25010
const GameCore::Player::Instance & Influence::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b25870
GameCore::Player::Instance & Influence::EditPlayer() {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b25a60
void Influence::ChangePointsThreshold(int change) {
    SetPointsThreshold(GetPointsThreshold() + change);
}

// Linux XP2 RVA 0x2b25a90
void Influence::ChangeTokensPerThreshold(int change) {
    SetTokensPerThreshold(GetTokensPerThreshold() + change);
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b20950
GameCore::PlayerTypes GameCore::Player::Influence::GetSuzerain() const { return m_eSuzerain.get(); }

// Linux XP2 RVA 0x29eb580
int GameCore::Player::Influence::GetSuzerainChangedCount() const { return m_iSuzerainChangedCount.get(); }

// Linux XP2 RVA 0x2b22e70
int GameCore::Player::Influence::GetLevyTurnCounter() const { return m_iLevyTurnCounter.get(); }
