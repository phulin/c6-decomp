#pragma once
#include "GameCore/AI/ResolutionAnalysis.hpp"
namespace GameCore::AI {
inline ResolutionAnalysis::ResolutionAnalysis()
    : m_resolution(static_cast<decltype(m_resolution)>(-1)), m_player(nullptr), m_value(-1), m_bestOption(-1),
      m_optionOneValue(0), m_optionTwoValue(0) {}
}
