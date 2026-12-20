#include "FAutoVariableAccess.inl"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/GreatPersonEarnedBoost.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x29d3be0
int GreatPeoplePoints::GetFreeGreatPersonPoints() const {
    return m_iFreeGreatPersonPoints.get();
}

// Linux XP2 RVA 0x2b12830
int GreatPeoplePoints::GetPointsRefundPercent() const {
    return m_iPointsRefundPercent.get();
}

// Linux XP2 RVA 0x2b13940
const GameCore::Player::Instance & GreatPeoplePoints::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b145d0
GameCore::Player::Instance & GreatPeoplePoints::EditPlayer() {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x20a10a0
GameCore::FixedPoint GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes eClass) const {
    return m_axPointsEarnedThisTurn.get().at(static_cast<size_t>(eClass));
}

// Linux XP2 RVA 0x2b13690
void GreatPeoplePoints::AddGreatPersonEarnedBoost(GameCore::GreatPersonClassTypes eGPClass, bool bTechBoost, bool bOtherPlayers) {
    const GreatPersonEarnedBoost entry{eGPClass, bTechBoost, bOtherPlayers};
    m_aGreatPersonBoostList.edit().push_back(entry);
}

} // namespace GameCore::Player
