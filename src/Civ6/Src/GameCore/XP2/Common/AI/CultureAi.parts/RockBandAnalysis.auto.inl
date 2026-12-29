#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
inline bool GameCore::AI::RockBandAnalysis::IsNationalPark() const {
    return m_nationalPark;
}
namespace GameCore::AI {
inline RockBandAnalysis::RockBandAnalysis()
    : m_player(static_cast<decltype(m_player)>(-1)), m_baseValue(static_cast<decltype(m_baseValue)>(0)), m_district(static_cast<decltype(m_district)>(-1)), m_improvement(static_cast<decltype(m_improvement)>(-1)), m_nationalPark(false) {}
}
namespace GameCore::AI {
inline void RockBandAnalysis::Initialize(GameCore::PlayerTypes player, const GameCore::PlotCoord & plot, GameCore::FixedPoint baseValue, GameCore::DistrictTypes district, GameCore::ImprovementTypes improvement, bool isPark) {
    m_player = player;
    m_location = plot;
    m_baseValue = baseValue;
    m_district = district;
    m_improvement = improvement;
    m_nationalPark = isPark;
    m_bestUnit = UINT32_MAX;
}
}
namespace GameCore::AI {
inline GameCore::PlotCoord RockBandAnalysis::Location() const { return m_location; }
}
namespace GameCore::AI {
inline GameCore::FixedPoint RockBandAnalysis::BaseValue() const {
    return m_baseValue;
}
}
namespace GameCore::AI {
inline GameCore::DistrictTypes RockBandAnalysis::District() const {
    return m_district;
}
}
namespace GameCore::AI {
inline GameCore::ImprovementTypes RockBandAnalysis::Improvement() const {
    return m_improvement;
}
}
namespace GameCore::AI {
inline GameCore::PlayerTypes RockBandAnalysis::Opponent() const {
    return m_player;
}
}
namespace GameCore::AI {
inline GameCore::IDType & RockBandAnalysis::BestUnit() {
    return m_bestUnit;
}
}
namespace GameCore::AI {
inline const GameCore::IDType & RockBandAnalysis::BestUnit() const {
    return m_bestUnit;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::AI {
inline AutoVariableString RockBandAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Rockband %d, %d:%d, %3.1f value, district %d, improve %d",
        m_player, m_location.x, m_location.y, m_baseValue.AsFloat(), m_district, m_improvement);
    return text;
}
}
