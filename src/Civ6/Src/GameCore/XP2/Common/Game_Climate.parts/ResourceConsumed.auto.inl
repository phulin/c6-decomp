#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game::Climate {
inline AutoVariableString ResourceConsumed::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlayer=%i, m_eResource=%i, m_xAmount=%i",
        m_ePlayer, m_eResource, m_xAmount.AsInt());
    return text;
}
}
