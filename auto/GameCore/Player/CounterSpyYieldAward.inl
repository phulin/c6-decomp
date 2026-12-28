#pragma once
#include "GameCore/Player/CounterSpyYieldAward.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString CounterSpyYieldAward::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYieldType=%i, m_iAmount=%i, m_iPerXLevel=%i",
        m_eYieldType, m_iAmount, m_iPerXLevel);
    return text;
}
}
