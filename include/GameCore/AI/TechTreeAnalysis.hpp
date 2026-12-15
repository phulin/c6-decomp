#pragma once
#include "Serialization/EconomicAIStream.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

class TechTreeAnalysis {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const TechTreeAnalysis&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, TechTreeAnalysis&);
    friend class Research;
    friend struct ImprovementTimingTest;
public:
    using Rows = ::Types::Vector<TechTreeAnalysis, ::Types::LinearAlloc::Default<1, 0>>;

    // XP2 declaration 0x2184070
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    TechTreeAnalysis();
    ~TechTreeAnalysis();
    void Initialize(GameCore::TechTypes tech, const GameCore::Player::Instance & player);
    void Reset();
    void Evaluate();
    void CalculateFullValue(const Rows& techAnalysis, bool isFavored);
    GameCore::TechTypes GoalTech() const;
    GameCore::FixedPoint Value() const;
    GameCore::TechTypes NextTech() const;
    int GetNumTurns() const;
    bool HasBoost() const;
    bool HasTech() const;
    int GetNumUnits() const;
    GameCore::UnitTypes GetUnit(int i) const;
    void Increase(GameCore::FixedPoint amount);
    bool IsLeaf() const;
    TechTreeAnalysis(const GameCore::AI::TechTreeAnalysis &);
    GameCore::FixedPoint SoloValue() const;
    GameCore::AI::TechTreeAnalysis & operator=(const GameCore::AI::TechTreeAnalysis &);
private:
    static const int MAX_UNITS_PER_TECH = 3;
    static const int MAX_BUILDINGS_PER_TECH = 5;
    GameCore::TechTypes m_tech;  // 0x0
    GameCore::TechTypes m_nextTech;  // 0x4
    const GameCore::Player::Instance * m_player;  // 0x8
    static const int ALLOWED_DEPTH = 3;
    GameCore::FixedPoint m_value;  // 0x10
    GameCore::FixedPoint m_fullValue;  // 0x14
    bool m_hasTech;  // 0x18
    bool m_hasBoost;  // 0x19
    bool m_isLeaf;  // 0x1a
    bool m_isRepeatable;  // 0x1b
    int m_turnsToResearch;  // 0x1c
    ::Types::Vector<UnitTypes, ::Types::LinearAlloc::Default<1, 0>> m_units;  // 0x20
    ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>> m_buildings;  // 0x38
};

} // namespace GameCore::AI
