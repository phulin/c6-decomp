#include "FixedPointT.inl"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "AutoVariableString.hpp"

// Linux XP2 RVA 0x203f020
bool GameCore::AI::RockBandAnalysis::IsNationalPark() const {
    return m_nationalPark;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x202b410
RockBandAnalysis::RockBandAnalysis()
    : m_player(static_cast<decltype(m_player)>(-1)), m_baseValue(static_cast<decltype(m_baseValue)>(0)), m_district(static_cast<decltype(m_district)>(-1)), m_improvement(static_cast<decltype(m_improvement)>(-1)), m_nationalPark(false) {}

// Linux XP2 RVA 0x202b440
void RockBandAnalysis::Initialize(GameCore::PlayerTypes player, const GameCore::PlotCoord & plot, GameCore::FixedPoint baseValue, GameCore::DistrictTypes district, GameCore::ImprovementTypes improvement, bool isPark) {
    m_player = player;
    m_location = plot;
    m_baseValue = baseValue;
    m_district = district;
    m_improvement = improvement;
    m_nationalPark = isPark;
    m_bestUnit = UINT32_MAX;
}

// Linux XP2 RVA 0x203ef70
GameCore::PlotCoord RockBandAnalysis::Location() const { return m_location; }

// Linux XP2 RVA 0x203ef90
GameCore::FixedPoint RockBandAnalysis::BaseValue() const {
    return m_baseValue;
}

// Linux XP2 RVA 0x203efb0
GameCore::DistrictTypes RockBandAnalysis::District() const {
    return m_district;
}

// Linux XP2 RVA 0x203eff0
GameCore::ImprovementTypes RockBandAnalysis::Improvement() const {
    return m_improvement;
}

// Linux XP2 RVA 0x203f050
GameCore::PlayerTypes RockBandAnalysis::Opponent() const {
    return m_player;
}

// Linux XP2 RVA 0x203f0a0
GameCore::IDType & RockBandAnalysis::BestUnit() {
    return m_bestUnit;
}

// Linux XP2 RVA 0x213d040
const GameCore::IDType & RockBandAnalysis::BestUnit() const {
    return m_bestUnit;
}

// Linux XP2 RVA 0x202a750
AutoVariableString RockBandAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Rockband %d, %d:%d, %3.1f value, district %d, improve %d",
        m_player, m_location.x, m_location.y, m_baseValue.AsFloat(), m_district, m_improvement);
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x202a700
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::RockBandAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
