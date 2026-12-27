#include "FixedPointT.inl"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/AI/RockBandAnalysis.cpp.h"



namespace GameCore::AI {



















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
