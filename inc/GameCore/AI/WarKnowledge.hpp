#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { class CityKnowledge; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/WarTypes.hpp"

namespace GameCore::AI { class WarKnowledge; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::WarKnowledge &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::WarKnowledge &);
}

namespace GameCore::AI {

class WarKnowledge {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::WarKnowledge &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::WarKnowledge &);
    GameCore::PlayerTypes m_opponent;
    bool m_isActive;
    GameCore::FixedPoint m_goalScore;
    GameCore::FixedPoint m_currentTally;
public:
    // XP2 declaration 0x1fff550
    WarKnowledge();
    // XP2 declaration 0x1fff580
    void Initialize(GameCore::PlayerTypes opponent, GameCore::WarTypes warType, GameCore::FixedPoint goalScore);
    // XP2 declaration 0x1fff5b0
    void DecayScore();
    // XP2 declaration 0x1fff690
    void CaptureUnit(GameCore::UnitTypes capturedUnit, GameCore::FixedPoint unitValue);
    // XP2 declaration 0x1fff6a0
    void CaptureCity(GameCore::Player::CityID city);
    // XP2 declaration 0x1fff6b0
    void EnemyKilledMyUnit(const GameCore::Unit::Instance * unit);
    // XP2 declaration 0x1fff720
    void KilledEnemyUnit(const GameCore::Unit::Instance * unit);
    // XP2 declaration 0x1fff790
    void ImprovementPillaged(GameCore::ImprovementTypes improvement, bool mine);
    // XP2 declaration 0x1fff7d0
    void BuildingPillaged(GameCore::BuildingTypes building, bool mine);
    // XP2 declaration 0x1fff840
    void DistrictPillaged(GameCore::DistrictTypes district, bool mine);
    // XP2 declaration 0x1fff8b0
    void CityAttacked(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool mine);
    // XP2 declaration 0x1fff950
    void LoseCity(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool isMyCity);
    // XP2 declaration 0x2003ff0
    GameCore::PlayerTypes Opponent() const;
    // XP2 declaration 0x2004700
    GameCore::FixedPoint CurrentWarScore() const;
    // XP2 declaration 0x2004720
    GameCore::FixedPoint Goal() const;
    bool ReachedGoal() const;
    // XP2 declaration 0x1ffde30
    AutoVariableString toString() const;
    // XP2 declaration 0x1fff9f0
    void LogWarKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
};

} // namespace GameCore::AI
