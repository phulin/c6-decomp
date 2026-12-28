#pragma once
#include "GameCore/Game/Climate/CarbonSequestered.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Game::Climate {
inline AutoVariableString CarbonSequestered::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlayer=%i, m_iAmount=%i", m_ePlayer, m_iAmount);
    return text;
}
}
