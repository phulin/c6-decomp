#include "FixedPointT.inl"
#include "String/BasicT.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "AutoVariableString.hpp"

// Linux XP2 RVA 0x2adccc0
bool GameCore::Player::DiplomaticModifierTracker::IsActive() const {
    return m_isActive;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2adaef0
DiplomaticModifierTracker::DiplomaticModifierTracker()
    : m_isActive(false), m_currentValue(0), m_accumulationTurnCount(0), m_modifierName("Unknown"),
      m_visibility(DiplomaticVisibilityTypes(-1)), m_initialValue(0), m_maxValue(0), m_increment(0),
      m_incrementTurns(0), m_reduction(0), m_cooldownTurns(0) {}

// Linux XP2 RVA 0x2adaf80
bool DiplomaticModifierTracker::Initialize(FixedPoint value, FixedPoint max, FixedPoint accumulateAmount,
                                           int accumulateTurns, int cooldownTurns, FixedPoint reduction,
                                           const char* modifierName, DiplomaticVisibilityTypes visibility) {
    m_initialValue = value;
    m_maxValue = max;
    m_increment = accumulateAmount;
    m_incrementTurns = accumulateTurns;
    m_reduction = reduction;
    m_cooldownTurns = cooldownTurns;
    m_modifierName = modifierName;
    m_visibility = visibility;
    if (m_increment * m_maxValue < FixedPoint(0)) m_increment *= FixedPoint(-1);
    if (m_reduction * value > FixedPoint(0)) m_reduction *= FixedPoint(-1);
    if (m_isActive && m_incrementTurns <= 1) {
        m_increment = m_maxValue - m_currentValue;
        Update();
    }
    if (m_currentValue.Abs() > m_maxValue.Abs()) m_currentValue = m_maxValue;
    return true;
}

// Linux XP2 RVA 0x2adb110
void DiplomaticModifierTracker::Update() {
    m_accumulationTurnCount = int(unsigned(m_accumulationTurnCount) + 1);
    if (m_isActive) {
        if (m_accumulationTurnCount >= m_incrementTurns && m_currentValue != m_maxValue) {
            m_accumulationTurnCount = 0;
            m_currentValue += m_increment;
            if (m_increment == FixedPoint(0) || m_maxValue == FixedPoint(0)) m_currentValue = m_maxValue;
            else if (m_maxValue > FixedPoint(0))
                m_currentValue = m_currentValue < m_maxValue ? m_currentValue : m_maxValue;
            else
                m_currentValue = m_currentValue > m_maxValue ? m_currentValue : m_maxValue;
        }
    }
    if (!m_isActive && m_currentValue != FixedPoint(0) && m_accumulationTurnCount >= m_cooldownTurns) {
        m_accumulationTurnCount = 0;
        const auto previous = m_currentValue;
        if (m_currentValue != FixedPoint(0)) {
            if (m_currentValue * m_reduction > FixedPoint(0)) m_currentValue -= m_reduction;
            else m_currentValue += m_reduction;
            if (m_currentValue * previous < FixedPoint(0)) m_currentValue = 0;
        }
    }
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x20a0960
GameCore::FixedPoint DiplomaticModifierTracker::Value() const {
    return m_currentValue;
}

// Linux XP2 RVA 0x2adcce0
const ::String::Basic & DiplomaticModifierTracker::GetName() const {
    return m_modifierName;
}

// Linux XP2 RVA 0x2adcd70
GameCore::DiplomaticVisibilityTypes DiplomaticModifierTracker::Visibility() const {
    return m_visibility;
}

// Linux XP2 RVA 0x2adb2f0
void DiplomaticModifierTracker::Activate() {
    if (m_isActive) return;
    m_isActive = true;
    m_accumulationTurnCount = 0;
    if (m_initialValue > FixedPoint(0))
        m_currentValue = m_currentValue > m_initialValue ? m_currentValue : m_initialValue;
    else if (m_initialValue < FixedPoint(0))
        m_currentValue = m_currentValue < m_initialValue ? m_currentValue : m_initialValue;
}

// Linux XP2 RVA 0x2adb390
void DiplomaticModifierTracker::Deactivate() {
    if (!m_isActive) return;
    m_isActive = false;
    m_accumulationTurnCount = 0;
    if (m_cooldownTurns <= 0) m_currentValue = 0;
}

} // namespace GameCore::Player
