#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
inline bool GameCore::Player::DiplomaticModifierTracker::IsActive() const {
    return m_isActive;
}
namespace GameCore::Player {
inline DiplomaticModifierTracker::DiplomaticModifierTracker()
    : m_isActive(false), m_currentValue(0), m_accumulationTurnCount(0), m_modifierName("Unknown"),
      m_visibility(DiplomaticVisibilityTypes(-1)), m_initialValue(0), m_maxValue(0), m_increment(0),
      m_incrementTurns(0), m_reduction(0), m_cooldownTurns(0) {}
}
namespace GameCore::Player {
inline GameCore::FixedPoint DiplomaticModifierTracker::Value() const {
    return m_currentValue;
}
}
namespace GameCore::Player {
inline const ::String::Basic & DiplomaticModifierTracker::GetName() const {
    return m_modifierName;
}
}
namespace GameCore::Player {
inline GameCore::DiplomaticVisibilityTypes DiplomaticModifierTracker::Visibility() const {
    return m_visibility;
}
}
namespace GameCore::Player {
inline void DiplomaticModifierTracker::Activate() {
    if (m_isActive) return;
    m_isActive = true;
    m_accumulationTurnCount = 0;
    if (m_initialValue > FixedPoint(0))
        m_currentValue = m_currentValue > m_initialValue ? m_currentValue : m_initialValue;
    else if (m_initialValue < FixedPoint(0))
        m_currentValue = m_currentValue < m_initialValue ? m_currentValue : m_initialValue;
}
}
namespace GameCore::Player {
inline void DiplomaticModifierTracker::Deactivate() {
    if (!m_isActive) return;
    m_isActive = false;
    m_accumulationTurnCount = 0;
    if (m_cooldownTurns <= 0) m_currentValue = 0;
}
}
namespace GameCore::Player {
inline AutoVariableString DiplomaticModifierTracker::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("%s %s active, %3.2f current",
        m_modifierName.c_str(), (m_isActive ? "is" : "not"), m_currentValue.AsFloat());
    return text;
}
}
