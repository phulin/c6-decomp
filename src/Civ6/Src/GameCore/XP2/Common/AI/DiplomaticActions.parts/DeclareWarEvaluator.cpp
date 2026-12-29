#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DeclareWarEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/DeclareWarEvaluator.cpp.h"

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;

bool ms_bForceDeclarWarWithHuman = false;

// Linux XP2 RVA 0x2086900
GameCore::FixedPoint DeclareWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo,
    GameCore::WarTypes warType) {
    if (ms_bForceDeclarWarWithHuman && !owner.IsHuman() && other.IsHuman())
        return GameCore::FixedPoint{20};

    GameCore::AI::DiplomaticActions warAction =
        GameCore::AI::DiplomaticActions::NO_DIPLOMATIC_ACTION;
    switch (warType) {
    case GameCore::WarTypes::FORMAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
        break;
    case GameCore::WarTypes::HOLY_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
        break;
    case GameCore::WarTypes::RECONQUEST_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
        break;
    case GameCore::WarTypes::LIBERATION_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
        break;
    case GameCore::WarTypes::PROTECTORATE_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
        break;
    case GameCore::WarTypes::COLONIAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
        break;
    case GameCore::WarTypes::TERRITORIAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
        break;
    case GameCore::WarTypes::GOLDEN_AGE_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
        break;
    case GameCore::WarTypes::WAR_OF_RETRIBUTION:
        warAction = INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
        break;
    case GameCore::WarTypes::IDEOLOGICAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
        break;
    default:
        break;
    }

    auto actionFavorability = diplo->GetActionDesirability(warAction);
    if (actionFavorability == GameCore::AI::DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(other.GetID(), warAction);
    if (actionFavorability == GameCore::AI::DiplomaticPreference::DISFAVORED)
        return GameCore::AI::ValueManager::INVALID_PV;

    GameCore::FixedPoint warValue =
        diplo->GetDiploActionEvaluators()[static_cast<int>(other.GetID())].GetWarValue();
    GameCore::FixedPoint warCost =
        diplo->GetDiploActionEvaluators()[static_cast<int>(other.GetID())].GetWarCost();
    if (actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED) {
        const GameCore::FixedPoint zero{0};
        warCost = warCost < zero ? zero : warCost;
        warValue += warCost;
    } else {
        warValue += warCost;
        if (!diplo->IsMajorThreat(other.GetID()))
            warValue += GameCore::AI::ValueManager::WarmongerCost(
                warType, owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, owner,
                other.GetID());
    }

    return warValue;
}

// Linux XP2 RVA 0x2086ba0
bool DeclareWarEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    bool isPrepped,
    GameCore::WarTypes warType) {
    if (owner.GetDiplomacy().CanDeclareWarOn(
            other.GetID(), warType, false, false, -1, nullptr)) {
        if (isPrepped)
            return owner.GetMilitaryAI().HasOperationAgainst(
                other.GetID(), true, 0, GameCore::AI::Operation::OP_NO_POSITION);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2086c40
void DeclareWarEvaluator::PrepareAction(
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
