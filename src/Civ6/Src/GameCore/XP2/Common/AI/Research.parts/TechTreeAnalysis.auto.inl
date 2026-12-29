#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
inline bool GameCore::AI::TechTreeAnalysis::HasTech() const {
    return m_hasTech;
}
inline bool GameCore::AI::TechTreeAnalysis::IsLeaf() const {
    return m_isLeaf;
}
namespace GameCore::AI {
inline GameCore::FixedPoint TechTreeAnalysis::Value() const {
    return m_fullValue;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint TechTreeAnalysis::SoloValue() const {
    return m_value;
}
}
namespace GameCore::AI {
inline TechTreeAnalysis::TechTreeAnalysis()
    : m_tech(static_cast<decltype(m_tech)>(-1)), m_nextTech(static_cast<decltype(m_nextTech)>(-1)), m_player(nullptr),
      m_value(0), m_fullValue(0), m_hasTech(false), m_hasBoost(false),
      m_turnsToResearch(-1) {}
}
namespace GameCore::AI {
inline GameCore::TechTypes TechTreeAnalysis::NextTech() const { return m_nextTech; }
}
namespace GameCore::AI {
inline int TechTreeAnalysis::GetNumUnits() const { return static_cast<int>(m_units.size()); }
}
namespace GameCore::AI {
inline GameCore::UnitTypes TechTreeAnalysis::GetUnit(int i) const { return m_units[i]; }
}
namespace GameCore::AI {
}
namespace GameCore::AI {
inline AutoVariableString TechTreeAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Goal: %d, Next: %d, Value: %3.1f, Full Value: %3.1f, Turns: %d",
        m_tech, m_nextTech, m_value.AsFloat(), m_fullValue.AsFloat(), m_turnsToResearch);
    return text;
}
}
namespace GameCore::AI {
inline void TechTreeAnalysis::Reset() {
    m_turnsToResearch = -1;
    m_units.clear();
    m_buildings.clear();
}
}
