#pragma once
#include "GameCore/Game/Climate/ResourceConsumed.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Game::Climate {
inline AutoVariableString ResourceConsumed::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlayer=%i, m_eResource=%i, m_xAmount=%i",
        m_ePlayer, m_eResource, m_xAmount.AsInt());
    return text;
}
}
