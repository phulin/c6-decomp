#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

class ProposeDealEvaluator {
public:
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace Simulation::DealMessages { enum class Action : int; }
namespace Simulation::Deals {
GameCore::Diplomacy::Deal::Manager& ProposalManager(const GameCore::Player::Instance&);
void OfferDeal(GameCore::Player::Instance&, const GameCore::Player::Instance&,
               GameCore::Diplomacy::Deal::Manager&, GameCore::Diplomacy::Deal::Instance&, DealMessages::Action);
}
