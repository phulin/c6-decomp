#pragma once
#include "GameCore/AI/Control/Factory.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::AI::Control {
inline AutoVariableString Factory::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Factory: %d", m_currentContractId);
    return text;
}
}
