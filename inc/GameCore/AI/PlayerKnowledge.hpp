#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::AI { class PlayerKnowledge; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::PlayerKnowledge &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::PlayerKnowledge &);
}

namespace GameCore::AI {

class PlayerKnowledge {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::PlayerKnowledge &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::PlayerKnowledge &);
    GameCore::PlayerTypes m_playerId;
    GameCore::FixedPoint m_victoryProgress;
public:
    // XP2 declaration 0x1fffab0
    PlayerKnowledge();
    // XP2 declaration 0x2003e10
    void Initialize(GameCore::PlayerTypes player);
    // XP2 declaration 0x1fffad0
    void Update();
    // XP2 declaration 0x20046c0
    GameCore::FixedPoint VictoryProgress() const;
};

} // namespace GameCore::AI
