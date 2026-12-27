#pragma once
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/AI/ResolutionBestOption.inl"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::AI {
inline ResolutionAnalysis::ResolutionAnalysis()
    : m_resolution(static_cast<decltype(m_resolution)>(-1)), m_player(nullptr), m_value(-1), m_bestOption(-1),
      m_optionOneValue(0), m_optionTwoValue(0) {}
}
namespace GameCore::AI {
inline void ResolutionAnalysis::Initialize(GameCore::ResolutionTypes resolution, const GameCore::Player::Instance * player) {
    if (resolution != static_cast<ResolutionTypes>(-1))
        (void)Definitions::GetResolutionDefinitions().At(unsigned(resolution));
    m_resolution = resolution;
    m_player = player;
    m_value = 0;
    m_bestOption = -1;
    m_optionOneValue = 0;
    m_optionTwoValue = 0;
}
}
