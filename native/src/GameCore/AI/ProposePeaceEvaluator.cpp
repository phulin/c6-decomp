#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/ProposePeaceEvaluator.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ProposeDealEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2092ed0
void ProposePeaceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20877b0
GameCore::FixedPoint ProposePeaceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    auto value = PeaceDealValue(owner, other, diplo);
    value *= FixedPoint(-1);
    return value;
}

// Linux XP2 RVA 0x2087800
GameCore::FixedPoint ProposePeaceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    return PeaceDealValue(owner, other, diplo);
}

} // namespace GameCore::AI
