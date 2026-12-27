#pragma once
#include "GameCore/Player/Influence.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Influence.inl"
namespace GameCore::Player {
inline int Influence::GetTokensToGive() const {
    return m_iTokensToGive.get();
}
}
namespace GameCore::Player {
inline int Influence::GetTokensPerThreshold() const {
    return m_iTokensPerThreshold.get();
}
}
namespace GameCore::Player {
inline int Influence::GetDuplicateTokensWhenSameReligion() const {
    return m_iDuplicateTokensWhenSameReligion.get();
}
}
namespace GameCore::Player {
inline int Influence::GetPointsThreshold() const {
    return m_iPointsThreshold.get();
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateFirstTokens(int change) {
    SetDuplicateFirstTokens(GetDuplicateFirstTokens() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateTokensWhenRivalGovernment(int change) {
    SetDuplicateTokensWhenRivalGovernment(GetDuplicateTokensWhenRivalGovernment() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateTokensWhenTradeRouteTo(int change) {
    SetDuplicateTokensWhenTradeRouteTo(GetDuplicateTokensWhenTradeRouteTo() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensOnFirstToMeet(int change) {
    SetTokensOnFirstToMeet(GetTokensOnFirstToMeet() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensOnTradeRouteStarted(int change) {
    SetTokensOnTradeRouteStarted(GetTokensOnTradeRouteStarted() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensToGive(int change) {
    SetTokensToGive(GetTokensToGive() + change);
}
}
namespace GameCore::Player {
inline void Influence::SetNotEarningPoints(bool bNewValue) {
    m_bNotEarningPoints = bNewValue;
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateTokensWhenSameReligion(int change) {
    SetDuplicateTokensWhenSameReligion(GetDuplicateTokensWhenSameReligion() + change);
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Influence::GetPointsEarned() const {
    return m_xPointsEarned.get();
}
}
namespace GameCore::Player {
inline void Influence::SetTokensOnTradeRouteStarted(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iTokensOnTradeRouteStarted = value;
    }
}
}
inline int GameCore::Player::Influence::GetSuzerainChangedCount() const { return m_iSuzerainChangedCount.get(); }
namespace GameCore::Player {
inline bool Influence::HasSuzerain() const {
    return GetSuzerain() != PlayerTypes::NO_PLAYER;
}
}
namespace GameCore::Player {
inline bool Influence::HasLevyActive() const {
    return GetLevyTurnCounter() >= 0;
}
}
namespace GameCore::Player {
inline void Influence::ChangeYieldPerGivenToken(YieldTypes yield, FixedPoint change) {
    SetYieldPerGivenToken(yield, GetYieldPerGivenToken(yield) + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeYieldPerTributary(YieldTypes yield, FixedPoint change) {
    SetYieldPerTributary(yield, GetYieldPerTributary(yield) + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeYieldModifierPerTributary(YieldTypes yield, FixedPoint change) {
    SetYieldModifierPerTributary(yield, GetYieldModifierPerTributary(yield) + change);
}
}
