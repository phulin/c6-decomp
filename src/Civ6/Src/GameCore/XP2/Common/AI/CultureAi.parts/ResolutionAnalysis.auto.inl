#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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
namespace GameCore::AI {
inline void ResolutionAnalysis::Execute() {
    const auto discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    m_optionOneValue = ValueManager::Value(m_resolution, 1, discount, 0, 30, *m_player);
    m_optionTwoValue = ValueManager::Value(m_resolution, 2, discount, 0, 30, *m_player);
    if (m_player->GetCultureAI().IsResolutionFavored(m_resolution)) {
        m_bestOption = 1;
        m_value = m_optionOneValue;
    } else if (m_player->GetCultureAI().IsResolutionDisfavored(m_resolution)) {
        m_bestOption = 2;
        m_value = m_optionTwoValue;
    } else {
        m_bestOption = m_optionOneValue >= m_optionTwoValue ? 1 : 2;
        m_value = std::max(m_optionOneValue, m_optionTwoValue);
    }
}
}
namespace GameCore::AI {
inline AutoVariableString ResolutionAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Resolution %d, %3.1f value", m_resolution, m_value.AsFloat());
    return text;
}
}
