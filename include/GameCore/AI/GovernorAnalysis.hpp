#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class GovernorAnalysis {
public:
    // XP2 declaration 0x2116130
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2116270
    GovernorAnalysis();
    // XP2 declaration 0x21162c0
    void Initialize(GameCore::GovernorTypes governor, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21162e0
    void Evaluate();
    // XP2 declaration 0x21167b0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2116850
    GameCore::FixedPoint Value(GameCore::Player::CityID cityId) const;
    // XP2 declaration 0x211c280
    ~GovernorAnalysis();
    // XP2 declaration 0x211c6f0
    GameCore::AI::GovernorAnalysis & operator=(GameCore::AI::GovernorAnalysis &&);
    // XP2 declaration 0x211c8e0
    GovernorAnalysis(GameCore::AI::GovernorAnalysis &&);
    // XP2 declaration 0x211def0
    GameCore::AI::GovernorAnalysis & operator=(const GameCore::AI::GovernorAnalysis &);
    // XP2 declaration 0x211df30
    GovernorAnalysis(const GameCore::AI::GovernorAnalysis &);
private:
    const GameCore::Player::Instance * m_player;  // 0x0
    GameCore::GovernorTypes m_governor;  // 0x8
    xp2::Type<"Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1, 0> >"> m_cityIds;  // 0x10
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_values;  // 0x28
};

} // namespace GameCore::AI
