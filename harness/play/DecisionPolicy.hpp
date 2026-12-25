#pragma once

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "HeuristicView.hpp"
#include "Play.hpp"
#include "policies/Decision.hpp"
#include "policies/heuristic/Heuristic.hpp"

namespace Play {

// Plays each civilization with one of the policies in harness/policies. It lists
// the legal answers to each decision, asks, and gives the order. "heuristic"
// looks at the game itself, and leaves to "science" what it does not cover.
class DecisionPolicy final : public Policy {
public:
    // Policy names split by commas, one for each civilization in turn. The last
    // one plays the rest. Throws std::invalid_argument for an unknown name.
    DecisionPolicy(const std::string& names, unsigned long long seed, WriteLine write);
    void TakeTurn(GameCore::Player::Instance& player) override;

private:
    // One decision, and what to do for each answer.
    struct Question;

    // The heuristic strategy, and what one player has seen with it.
    struct Strategist {
        Policies::Heuristic::Player strategy;
        Memory memory;
    };

    const std::string& NameFor(const GameCore::Player::Instance& player) const;
    void TakeHeuristicTurn(GameCore::Player::Instance& player);
    std::size_t Ask(GameCore::Player::Instance& player, Question& question);
    void ChooseResearch(GameCore::Player::Instance& player);
    void ChooseGovernment(GameCore::Player::Instance& player);
    void ChooseBeliefs(GameCore::Player::Instance& player);
    void ChooseGovernors(GameCore::Player::Instance& player);
    void ChooseCommemorations(GameCore::Player::Instance& player);
    void ChooseActions(GameCore::Player::Instance& player);
    void OrderCities(GameCore::Player::Instance& player);
    void Purchase(GameCore::Player::Instance& player, unsigned city);
    void ChooseProduction(GameCore::Player::Instance& player);
    void OrderUnits(GameCore::Player::Instance& player);
    void OrderUnit(GameCore::Player::Instance& player, unsigned unit);

    std::vector<std::string> m_names;
    std::map<int, std::unique_ptr<Policies::Policy>> m_policies;
    std::map<int, Strategist> m_strategists;
    PeaceOffers m_offers;
    unsigned long long m_state;
    WriteLine m_write;
};

// Makes a RandomPolicy for "random", and otherwise a DecisionPolicy.
std::unique_ptr<Policy> CreatePolicy(const std::string& names, unsigned long long seed, WriteLine write);

} // namespace Play
