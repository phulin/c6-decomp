#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Player/DiplomaticModifierTracker.cpp.h"

namespace GameCore::Player {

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
