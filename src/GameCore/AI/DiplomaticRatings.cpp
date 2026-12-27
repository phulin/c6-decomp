#include <algorithm>
#include <cmath>

#include "FixedPointT.inl"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/AI/DiplomaticRatings.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20635a0
DiplomaticThreat Diplomatic::GetOpponentThreatRatingOfMe(PlayerTypes eOpponent) const {
    const int iNeeded = Context::Globals::GetParameters()->DIPLOMACY_VISIBILITY_TO_SEE_THREAT();
    if (static_cast<int>(m_pPlayer->GetDiplomacy().GetVisibilityOn(eOpponent)) < iNeeded) return static_cast<DiplomaticThreat>(-1);
    auto& kOpponentAI = Player::Manager::GetInstance().GetPlayer(eOpponent).GetDiplomaticAI();
    const float fRank = static_cast<float>(kOpponentAI.GetThreatRanking(m_pPlayer->GetID()));
    const int iRating = static_cast<int>(
        std::ceil(fRank / static_cast<float>(Player::Manager::GetInstance().GetAliveMajorsCount()) * 4.0f));
    return static_cast<DiplomaticThreat>(iRating < 5 ? iRating : 4);
}

// Linux XP2 RVA 0x2063660
DiplomaticTrust Diplomatic::GetOpponentTrustRatingOfMe(PlayerTypes eOpponent) const {
    const int iNeeded = Context::Globals::GetParameters()->DIPLOMACY_VISIBILITY_TO_SEE_TRUST();
    if (static_cast<int>(m_pPlayer->GetDiplomacy().GetVisibilityOn(eOpponent)) < iNeeded) return static_cast<DiplomaticTrust>(-1);
    auto& kOpponentAI = Player::Manager::GetInstance().GetPlayer(eOpponent).GetDiplomaticAI();
    const auto xDiscount = kOpponentAI.GetTradeDiscountValue(m_pPlayer->GetID());
    const auto xPlayerDiscount = m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount();
    const int iRating = (xDiscount / xPlayerDiscount).AsInt();
    return static_cast<DiplomaticTrust>(iRating < 7 ? iRating : 6);
}

} // namespace GameCore::AI
