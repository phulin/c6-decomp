#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class WarKnowledge {
public:
    // XP2 declaration 0x1ffde30
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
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
    // XP2 declaration 0x1fff9f0
    void LogWarKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
    // XP2 declaration 0x2003ff0
    GameCore::PlayerTypes Opponent() const;
    // XP2 declaration 0x2004700
    GameCore::FixedPoint CurrentWarScore() const;
    // XP2 declaration 0x2004720
    GameCore::FixedPoint Goal() const;
    // XP2 declaration 0x2008350
    WarKnowledge(GameCore::AI::WarKnowledge &&);
    // XP2 declaration 0x2008fc0
    WarKnowledge(const GameCore::AI::WarKnowledge &);
private:
    GameCore::PlayerTypes m_opponent;  // 0x0
    bool m_isActive;  // 0x4
    GameCore::FixedPoint m_goalScore;  // 0x8
    GameCore::FixedPoint m_currentTally;  // 0xc
};

} // namespace GameCore::AI
