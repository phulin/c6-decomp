#pragma once

#include "Serialization/KnowledgeStream.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "FixedPointT.hpp"

namespace GameCore::AI {

class WarKnowledge {
public:
    // XP2 declaration 0x1ffde30
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    WarKnowledge() noexcept;
    void Initialize(GameCore::PlayerTypes opponent, GameCore::WarTypes warType, FixedPointT<8> goalScore);
    void DecayScore();
    void CaptureUnit(GameCore::UnitTypes capturedUnit, FixedPointT<8> unitValue);
    void CaptureCity(GameCore::Player::CityID city);
    void EnemyKilledMyUnit(const GameCore::Unit::Instance * unit);
    void KilledEnemyUnit(const GameCore::Unit::Instance * unit);
    void ImprovementPillaged(GameCore::ImprovementTypes improvement, bool mine);
    void BuildingPillaged(GameCore::BuildingTypes building, bool mine);
    void DistrictPillaged(GameCore::DistrictTypes district, bool mine);
    void CityAttacked(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool mine);
    void LoseCity(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool isMyCity);
    // XP2 declaration 0x1fff9f0
    void LogWarKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
    GameCore::PlayerTypes Opponent() const;
    FixedPointT<8> CurrentWarScore() const;
    FixedPointT<8> Goal() const;
    WarKnowledge(GameCore::AI::WarKnowledge &&) noexcept;
    WarKnowledge(const GameCore::AI::WarKnowledge &);
private:
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const WarKnowledge&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, WarKnowledge&);
    GameCore::PlayerTypes m_opponent;  // 0x0
    bool m_isActive;  // 0x4
    FixedPointT<8> m_goalScore;  // 0x8
    FixedPointT<8> m_currentTally;  // 0xc
};

} // namespace GameCore::AI
