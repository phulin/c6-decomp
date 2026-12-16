#pragma once

#include "AutoVariableString.hpp"
#include "Serialization/CultureAIStream.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

namespace GameCore::AI {

class ResolutionAnalysis {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const ResolutionAnalysis&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, ResolutionAnalysis&);
public:
    using Rows = ::Types::Vector<ResolutionAnalysis, ::Types::LinearAlloc::Default<1, 0>>;
    void Initialize(GameCore::ResolutionTypes resolution, const GameCore::Player::Instance * player);
    // XP2 declaration 0x202a6a0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    ResolutionAnalysis();
    // XP2 declaration 0x202b2c0
    void Execute();
    // XP2 declaration 0x2037ab0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2037ad0
    int BestOption() const;
    // XP2 declaration 0x203d650
    GameCore::AI::ResolutionAnalysis & operator=(const GameCore::AI::ResolutionAnalysis &);
    ResolutionAnalysis(GameCore::AI::ResolutionAnalysis &&);
    ResolutionAnalysis(const GameCore::AI::ResolutionAnalysis &);
private:
    GameCore::ResolutionTypes m_resolution;  // 0x0
    const GameCore::Player::Instance * m_player;  // 0x8
    GameCore::FixedPoint m_value;  // 0x10
    int m_bestOption;  // 0x14
    GameCore::FixedPoint m_optionOneValue;  // 0x18
    GameCore::FixedPoint m_optionTwoValue;  // 0x1c
};

} // namespace GameCore::AI
