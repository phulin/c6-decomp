#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/ResolutionTypes.hpp"

namespace GameCore::AI { class ResolutionAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::ResolutionAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::ResolutionAnalysis &);
}

namespace GameCore::AI {

class ResolutionAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::ResolutionAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::ResolutionAnalysis &);
    GameCore::ResolutionTypes m_resolution;
    const GameCore::Player::Instance * m_player;
    GameCore::FixedPoint m_value;
    int m_bestOption;
    GameCore::FixedPoint m_optionOneValue;
    GameCore::FixedPoint m_optionTwoValue;
public:
    // XP2 declaration 0x202b270
    ResolutionAnalysis();
    // XP2 declaration 0x2037ab0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2037ad0
    int BestOption() const;
    // XP2 declaration 0x2028af0
    void Initialize(GameCore::ResolutionTypes resolution, const GameCore::Player::Instance * player);
    // XP2 declaration 0x202b2c0
    void Execute();
    GameCore::ResolutionTypes Resolution() const;
    // XP2 declaration 0x202a6a0
    AutoVariableString toString() const;
};

} // namespace GameCore::AI
