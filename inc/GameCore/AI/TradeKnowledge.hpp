#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/CityTradeInfo.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::AI { class TradeKnowledge; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::TradeKnowledge &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::TradeKnowledge &);
}

namespace GameCore::AI {

class TradeKnowledge {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::TradeKnowledge &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::TradeKnowledge &);
    GameCore::AI::CityTradeInfo m_bestTradeCity;
    GameCore::PlayerTypes m_owner;
public:
    // XP2 declaration 0x1fffc90
    TradeKnowledge();
    // XP2 declaration 0x1fffcb0
    ~TradeKnowledge() = default;
    // XP2 declaration 0x1fffcc0
    void Initialize(GameCore::PlayerTypes player);
    // XP2 declaration 0x1fffcd0
    void Uninitialize();
    // XP2 declaration 0x1fffce0
    void IncrementTurn();
    // XP2 declaration 0x2000340
    void DoTurnActivate();
    // XP2 declaration 0x2000350
    void Reset();
    // XP2 declaration 0x2004750
    const GameCore::AI::CityTradeInfo & GetBestTradeCity() const;
    // XP2 declaration 0x2000360
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x1fffcf0
    void CalculateBestTradeRouteValue();
};

} // namespace GameCore::AI
