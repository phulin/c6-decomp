#pragma once
#include "Serialization/EconomicAIStream.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Player/CityID.hpp"
#include "FixedPointT.hpp"
#include <vector>

namespace GameCore::AI {

class GovernorAnalysis {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const GovernorAnalysis&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, GovernorAnalysis&);
    friend class Governors;
public:
    // XP2 declaration 0x2116130
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    GovernorAnalysis();
    void Initialize(GameCore::GovernorTypes governor, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21162e0
    void Evaluate();
    // XP2 declaration 0x21167b0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2116850
    GameCore::FixedPoint Value(GameCore::Player::CityID cityId) const;
    ~GovernorAnalysis();
    GameCore::AI::GovernorAnalysis & operator=(GameCore::AI::GovernorAnalysis &&);
    GovernorAnalysis(GameCore::AI::GovernorAnalysis &&);
    GameCore::AI::GovernorAnalysis & operator=(const GameCore::AI::GovernorAnalysis &);
    GovernorAnalysis(const GameCore::AI::GovernorAnalysis &);
private:
    friend struct GovernorsTest;
    const GameCore::Player::Instance * m_player = nullptr;  // 0x0
    GameCore::GovernorTypes m_governor{-1};  // 0x8
    std::vector<GameCore::Player::CityID> m_cityIds;  // 0x10
    std::vector<FixedPointT<8>> m_values;  // 0x28
};

} // namespace GameCore::AI
