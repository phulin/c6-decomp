#include "FixedPointT.inl"
#include "GameCore/AI/ProposeDealEvaluator.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2092f50
GameCore::FixedPoint ProposeDealEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2092f60
void ProposeDealEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

} // namespace GameCore::AI
