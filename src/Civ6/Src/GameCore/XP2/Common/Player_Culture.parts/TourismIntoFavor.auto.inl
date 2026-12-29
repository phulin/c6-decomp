#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
namespace GameCore::Player {
inline TourismIntoFavor::TourismIntoFavor()
    : m_iTourism(0), m_iFavor(0) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString TourismIntoFavor::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_iTourism: %d, m_iFavor: %d", m_iTourism, m_iFavor);
    return text;
}
}
