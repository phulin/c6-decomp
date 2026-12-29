#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/SurpriseWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/SurpriseWarEvaluator.cpp.h"
#include <algorithm>

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;

// Linux XP2 RVA 0x208b840
GameCore::FixedPoint SurpriseWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo,
    GameCore::WarTypes warType) {
    if (other.IsMajor()) {
        const int numCurrentWars = owner.GetDiplomacy().NumMajorCivWars();
        if (numCurrentWars > 1) return GameCore::FixedPoint(-1);
    }

    GameCore::AI::DiplomaticPreference actionFavorability =
        diplo->GetActionDesirability(INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR);
    if (actionFavorability == GameCore::AI::DiplomaticPreference::NEUTRAL) {
        actionFavorability = diplo->GetPartnerActionPreference(
            other.GetID(), INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR);
    }
    if (actionFavorability == GameCore::AI::DiplomaticPreference::DISFAVORED) {
        return GameCore::AI::ValueManager::INVALID_PV;
    }

    GameCore::FixedPoint warValue = GameCore::AI::ValueManager::Value(
        GameCore::WarTypes::SURPRISE_WAR,
        owner.GetGrandStrategicAI().GetPlayerDiscount(), 5, owner, other.GetID(),
        actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED);
    const int opponentThreat = diplo->GetThreatRanking(other.GetID());
    if (opponentThreat == 1 || opponentThreat <= diplo->GetNumMajorsMet() * 0.25f) {
        warValue = std::max(warValue, GameCore::FixedPoint{5});
    }
    return warValue;
}

// Linux XP2 RVA 0x208b9c0
bool SurpriseWarEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    bool isPrepped,
    GameCore::WarTypes) {
    if (owner.GetDiplomacy().CanDeclareWarOn(
            other.GetID(), GameCore::WarTypes::SURPRISE_WAR,
            false, false, -1, nullptr)) {
        if (!isPrepped || owner.GetMilitaryAI().HasOperationAgainst(
                other.GetID(), true, 2,
                GameCore::AI::Operation::OP_NONWAR_TARGET_POSITION))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x208ba50
void SurpriseWarEvaluator::PrepareAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    const int majorCount = Player::Manager::GetInstance().GetAliveMajorsCount();
    int warCount = 0;
    for (const PlayerTypes majorId : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (majorId != owner.GetID() &&
            (owner.GetDiplomacy().IsAtWarWith(majorId) || owner.GetMilitaryAI().IsPreparingForWarWith(majorId)))
            ++warCount;
    }
    if (warCount > majorCount >> 1) return;
    if (owner.GetDiplomacy().HasDeclaredFriendship(other.GetID())) return;
    if (owner.GetDiplomacy().HasAllied(other.GetID())) return;
    owner.GetMilitaryAI().PrepareForWarWith(other.GetID(), true);
}

} // namespace GameCore::AI
