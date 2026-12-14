#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class TechTreeAnalysis {
public:
    // XP2 declaration 0x2184070
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2184100
    TechTreeAnalysis();
    // XP2 declaration 0x2184170
    ~TechTreeAnalysis();
    // XP2 declaration 0x2184190
    void Initialize(GameCore::TechTypes tech, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21843a0
    void Reset();
    // XP2 declaration 0x21843d0
    void Evaluate();
    // XP2 declaration 0x2184770
    // DWARF: void CalculateFullValue(const Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> > & techAnalysis, bool isFavored);
    void CalculateFullValue(const xp2::Type<"Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> >"> & techAnalysis, bool isFavored);
    // XP2 declaration 0x2189d00
    GameCore::TechTypes GoalTech() const;
    // XP2 declaration 0x2189d20
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2189d70
    GameCore::TechTypes NextTech() const;
    // XP2 declaration 0x2189db0
    int GetNumTurns() const;
    // XP2 declaration 0x2189dc0
    bool HasBoost() const;
    // XP2 declaration 0x2189f60
    bool HasTech() const;
    // XP2 declaration 0x2189fb0
    int GetNumUnits() const;
    // XP2 declaration 0x2189fc0
    GameCore::UnitTypes GetUnit(int i) const;
    // XP2 declaration 0x218a000
    void Increase(GameCore::FixedPoint amount);
    // XP2 declaration 0x218a5f0
    bool IsLeaf() const;
    // XP2 declaration 0x218d860
    TechTreeAnalysis(const GameCore::AI::TechTreeAnalysis &);
    // XP2 declaration 0x2190b00
    GameCore::FixedPoint SoloValue() const;
    // XP2 declaration 0x2190b20
    GameCore::AI::TechTreeAnalysis & operator=(const GameCore::AI::TechTreeAnalysis &);
private:
    xp2::Type<"const int"> MAX_UNITS_PER_TECH;
    xp2::Type<"const int"> MAX_BUILDINGS_PER_TECH;
    GameCore::TechTypes m_tech;  // 0x0
    GameCore::TechTypes m_nextTech;  // 0x4
    const GameCore::Player::Instance * m_player;  // 0x8
    xp2::Type<"const int"> ALLOWED_DEPTH;
    GameCore::FixedPoint m_value;  // 0x10
    GameCore::FixedPoint m_fullValue;  // 0x14
    bool m_hasTech;  // 0x18
    bool m_hasBoost;  // 0x19
    bool m_isLeaf;  // 0x1a
    bool m_isRepeatable;  // 0x1b
    int m_turnsToResearch;  // 0x1c
    xp2::Type<"Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1, 0> >"> m_units;  // 0x20
    xp2::Type<"Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1, 0> >"> m_buildings;  // 0x38
};

} // namespace GameCore::AI
