#pragma once
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/Definition/Policy.hpp"
namespace GameCore::AI {
inline PolicyAnalysis::PolicyAnalysis()
    : m_policy(static_cast<decltype(m_policy)>(-1)), m_darkAgePolicy(false), m_goldenAgePolicy(false),
      m_minEraChronology(-1), m_maxEraChronology(-1), m_player(nullptr), m_value(-1) {}
}
namespace GameCore::AI {
inline GameCore::PolicyTypes PolicyAnalysis::Policy() const { return m_policy; }
}
namespace GameCore::AI {
inline GameCore::GovernmentSlotTypes PolicyAnalysis::SlotType() const { return m_slotType; }
}
namespace GameCore::AI {
inline GameCore::FixedPoint PolicyAnalysis::Value() const {
    return m_value;
}
}
#include "AutoVariableString.hpp"
namespace GameCore::AI {
inline AutoVariableString PolicyAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Policy %d, %3.1f value", m_policy, m_value.AsFloat());
    return text;
}
}
