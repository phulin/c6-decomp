#pragma once
#include "GameCore/Player/IncursionData.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Player/IncursionData.inl"
namespace GameCore::Player {
inline AutoVariableString IncursionData::toString() const {
    AutoVariableString text;
    text.sprintf("m_TurnMade=%d", m_TurnMade);
    return text;
}
}
