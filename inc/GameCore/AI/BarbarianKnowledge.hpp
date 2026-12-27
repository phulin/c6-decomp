#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { class CivKnowledge; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore::Map::Plot { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/UnitTypes.hpp"

namespace GameCore::AI { class BarbarianKnowledge; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::BarbarianKnowledge &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::BarbarianKnowledge &);
}

namespace GameCore::AI {

class BarbarianKnowledge {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::BarbarianKnowledge &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::BarbarianKnowledge &);
    friend class CivKnowledge;
    GameCore::PlotCoord m_campLocation;
    int m_turnsSinceObservation;
    GameCore::UnitTypes m_guard;
public:
    // XP2 declaration 0x1fff470
    BarbarianKnowledge();
    // XP2 declaration 0x1fff490
    BarbarianKnowledge(const GameCore::Map::Plot::Instance & plot);
    // XP2 declaration 0x20043a0
    ~BarbarianKnowledge() = default;
    // XP2 declaration 0x1fff4b0
    void IncrementTurn();
    // XP2 declaration 0x1fff4c0
    void UpdateCamp(const GameCore::Map::Plot::Instance & plot);
    // XP2 declaration 0x2167540
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x1ffd930
    AutoVariableString toString() const;
    // XP2 declaration 0x1fff520
    void LogBarbarianKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
};

} // namespace GameCore::AI
