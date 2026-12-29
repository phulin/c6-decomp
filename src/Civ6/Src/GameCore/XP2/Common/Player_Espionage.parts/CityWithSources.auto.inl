#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
namespace GameCore::Player {
inline CityWithSources::CityWithSources()
    : m_ePlayer(PlayerTypes(-1)), m_uiID(0), m_iExpireTurn(0) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString CityWithSources::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlayer=%i, m_uiID=%i, m_iExpireTurn=%i", m_ePlayer, m_uiID, m_iExpireTurn);
    return text;
}
}
