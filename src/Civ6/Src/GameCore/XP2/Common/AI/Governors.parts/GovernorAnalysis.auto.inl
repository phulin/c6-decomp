#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
namespace GameCore::AI {
inline void GovernorAnalysis::Initialize(GameCore::GovernorTypes governor, const GameCore::Player::Instance * player) {
    m_player = player;
    m_governor = governor;
    m_cityIds.clear();
    m_values.clear();
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint GovernorAnalysis::Value() const {
    const auto bestValue = std::max_element(m_values.begin(), m_values.end());
    return bestValue ? *bestValue : FixedPoint{-1};
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint GovernorAnalysis::Value(GameCore::Player::CityID cityId) const {
    if (m_cityIds.size() != m_values.size()) return FixedPoint{-1};
    for (std::size_t i = 0; i < m_cityIds.size(); ++i) {
        if (m_cityIds[i] == cityId) return m_values[i];
    }
    return FixedPoint{-1};
}
}
namespace GameCore::AI {
inline GovernorAnalysis::GovernorAnalysis()
    : m_player(nullptr), m_governor(static_cast<GameCore::GovernorTypes>(-1)) {}
}
namespace GameCore::AI {
inline AutoVariableString GovernorAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Gov Analysis governorType=%d,", m_governor);
    text += " m_cityIDs=";
    text << m_cityIds;
    text += ", m_values=";
    text << m_values;
    return text;
}
}
