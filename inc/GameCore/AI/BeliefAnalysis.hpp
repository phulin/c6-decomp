#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { struct ModifierAnalyzer; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/BeliefClassTypes.hpp"
#include "GameCore/BeliefTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI { class BeliefAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::BeliefAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::BeliefAnalysis &);
}

namespace GameCore::AI {

class BeliefAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::BeliefAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::BeliefAnalysis &);
    const GameCore::Player::Instance * m_player;
    GameCore::BeliefTypes m_belief;
    GameCore::BeliefClassTypes m_beliefClass;
    bool m_isTaken;
    GameCore::FixedPoint m_expectedBonusValue;
    ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> > m_modAnalyzers;
public:
    // XP2 declaration 0x2172130
    BeliefAnalysis();
    BeliefAnalysis(const GameCore::AI::BeliefAnalysis &);
    // XP2 declaration 0x2172170
    BeliefAnalysis(GameCore::AI::BeliefAnalysis && rhs);
    // XP2 declaration 0x217a9e0
    GameCore::AI::BeliefAnalysis & operator=(const GameCore::AI::BeliefAnalysis & rhs);
    GameCore::AI::BeliefAnalysis & operator=(GameCore::AI::BeliefAnalysis &&);
    // XP2 declaration 0x2171790
    void Initialize(GameCore::BeliefTypes belief, const GameCore::Player::Instance * player);
    // XP2 declaration 0x2172270
    void Execute(const uint32 threadId);
    // XP2 declaration 0x2179f00
    GameCore::BeliefTypes GetBelief() const;
    // XP2 declaration 0x217a5b0
    GameCore::BeliefClassTypes GetBeliefClass() const;
    // XP2 declaration 0x2179f20
    GameCore::FixedPoint GetBonus() const;
    // XP2 declaration 0x2179f10
    bool IsTaken() const;
    // XP2 declaration 0x2171f70
    AutoVariableString toString() const;
};

} // namespace GameCore::AI
