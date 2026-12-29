#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/GrantInfluenceEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "au/GameCore/AI/GrantInfluenceEvaluator.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x208bbc0
GameCore::FixedPoint GrantInfluenceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *) {
    if (!other.IsMinor() || !other.IsAlive()) return 0;

    const GameCore::Player::Influence & ownerInfluence = owner.GetInfluence();
    int numTokens = ownerInfluence.GetTokensToGive();
    numTokens += ownerInfluence.GetTokensPerThreshold();

    GameCore::FixedPoint currentValue = GameCore::AI::ValueManager::InfluenceValue(
        0, owner.GetGrandStrategicAI().GetPlayerDiscount(),
        0, GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(GameCore::AI::ValueHorizon::STANDARD),
        owner, other, &other.GetDiplomaticAI().GetInfluenceModifiers());

    if (!other.GetInfluence().HasSuzerain()) {
        currentValue -= GameCore::FixedPoint{50};
    } else if (other.GetInfluence().GetSuzerain() != owner.GetID() &&
               other.GetInfluence().GetMostTokensReceived() -
                       other.GetInfluence().GetTokensReceived(owner.GetID()) < numTokens) {
        currentValue -= GameCore::FixedPoint{75};
    }

    if (owner.GetInfluence().GetDuplicateTokensWhenSameReligion() > 0 &&
        owner.GetReligion().GetReligionTypeCreated() != GameCore::ReligionTypes(-1)) {
        const GameCore::City::Instance *const minorCivCity = other.GetCities().GetOriginalCapitalCity();
        if (minorCivCity != nullptr &&
            minorCivCity->GetReligion().GetMajorityReligion() == owner.GetReligion().GetReligionTypeCreated()) {
            numTokens *= owner.GetInfluence().GetDuplicateTokensWhenSameReligion() + 1;
        }
    }

    return GameCore::AI::ValueManager::InfluenceValue(
               numTokens, owner.GetGrandStrategicAI().GetPlayerDiscount(),
               0, GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(GameCore::AI::ValueHorizon::STANDARD),
               owner, other, &other.GetDiplomaticAI().GetInfluenceModifiers()) -
           currentValue;
}

// Linux XP2 RVA 0x208be20
bool GrantInfluenceEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    const Player::Influence & influence = owner.GetInfluence();
    return influence.CanGiveInfluence() && influence.GetTokensToGive() > 0 &&
        influence.CanGiveTokensToPlayer(other.GetID());
}

// Linux XP2 RVA 0x208be80
void GrantInfluenceEvaluator::TakeAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Player::Influence & influence = owner.EditInfluence();
    const int tokens = std::min(other.GetInfluence().GetMostTokensReceived() + 1, influence.GetTokensToGive());
    for (int i = 0; i < tokens; ++i) influence.GiveTokenToPlayer(other.GetID());
}

} // namespace GameCore::AI
