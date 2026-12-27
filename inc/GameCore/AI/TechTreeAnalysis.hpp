#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI { class TechTreeAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::TechTreeAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::TechTreeAnalysis &);
}

namespace GameCore::AI {

class TechTreeAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::TechTreeAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::TechTreeAnalysis &);
    static const int MAX_UNITS_PER_TECH = 3;
    static const int MAX_BUILDINGS_PER_TECH = 5;
    GameCore::TechTypes m_tech;
    GameCore::TechTypes m_nextTech;
    const GameCore::Player::Instance * m_player;
    static const int ALLOWED_DEPTH = 3;
    GameCore::FixedPoint m_value;
    GameCore::FixedPoint m_fullValue;
    bool m_hasTech;
    bool m_hasBoost;
    bool m_isLeaf;
    bool m_isRepeatable;
    int m_turnsToResearch;
    ::Types::Vector<GameCore::UnitTypes, ::Types::LinearAlloc::Default<1, 0> > m_units;
    ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> > m_buildings;
public:
    // XP2 declaration 0x2184100
    TechTreeAnalysis();
    // XP2 declaration 0x2184170
    ~TechTreeAnalysis() = default;
    // XP2 declaration 0x2184190
    void Initialize(GameCore::TechTypes tech, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21843a0
    void Reset();
    // XP2 declaration 0x21843d0
    void Evaluate();
    // XP2 declaration 0x218a000
    void Increase(GameCore::FixedPoint amount);
    // XP2 declaration 0x2184770
    void CalculateFullValue(const ::Types::Vector<GameCore::AI::TechTreeAnalysis, ::Types::LinearAlloc::Default<1, 0> > & techAnalysis, bool isFavored);
    // XP2 declaration 0x2189f60
    bool HasTech() const;
    // XP2 declaration 0x2189dc0
    bool HasBoost() const;
    // XP2 declaration 0x218a5f0
    bool IsLeaf() const;
    // XP2 declaration 0x2189d00
    GameCore::TechTypes GoalTech() const;
    // XP2 declaration 0x2189d70
    GameCore::TechTypes NextTech() const;
    // XP2 declaration 0x2189db0
    int GetNumTurns() const;
    // XP2 declaration 0x2189fb0
    int GetNumUnits() const;
    // XP2 declaration 0x2189fc0
    GameCore::UnitTypes GetUnit(int i) const;
    // XP2 declaration 0x2190b00
    GameCore::FixedPoint SoloValue() const;
    // XP2 declaration 0x2189d20
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2184070
    AutoVariableString toString() const;
};

} // namespace GameCore::AI
