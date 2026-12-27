#include "FixedPointT.inl"
#include "GameCore/AI/GrantInfluenceEvaluator.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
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

// Linux XP2 RVA 0x20935c0
GameCore::FixedPoint GrantInfluenceEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}

// Linux XP2 RVA 0x208be20
bool GrantInfluenceEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    const Player::Influence & influence = owner.GetInfluence();
    return influence.CanGiveInfluence() && influence.GetTokensToGive() > 0 &&
        influence.CanGiveTokensToPlayer(other.GetID());
}

// Linux XP2 RVA 0x208be70
void GrantInfluenceEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x208be80
void GrantInfluenceEvaluator::TakeAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Player::Influence & influence = owner.EditInfluence();
    const int tokens = std::min(influence.GetTokensToGive(), other.GetInfluence().GetMostTokensReceived() + 1);
    for (int i = 0; i < tokens; ++i) influence.GiveTokenToPlayer(other.GetID());
}

// Linux XP2 RVA 0x20935d0
GameCore::FixedPoint GrantInfluenceEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}

} // namespace GameCore::AI
