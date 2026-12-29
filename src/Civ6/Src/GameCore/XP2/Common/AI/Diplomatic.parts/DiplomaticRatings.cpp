#include <algorithm>
#include <cmath>

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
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
    if (static_cast<int>(m_pPlayer->GetDiplomacy().GetVisibilityOn(eOpponent)) >= iNeeded) {
        const auto xDiscount = Player::Manager::GetInstance().GetPlayer(eOpponent).GetDiplomaticAI().GetTradeDiscountValue(m_pPlayer->GetID());
        const auto xPlayerDiscount = m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount();
        const int iRating = (xDiscount / xPlayerDiscount).AsInt();
        return static_cast<DiplomaticTrust>(iRating < 7 ? iRating : 6);
    }
    return static_cast<DiplomaticTrust>(-1);
}

} // namespace GameCore::AI
