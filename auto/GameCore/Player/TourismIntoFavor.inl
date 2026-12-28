#pragma once
#include "GameCore/Player/TourismIntoFavor.hpp"
namespace GameCore::Player {
inline TourismIntoFavor::TourismIntoFavor()
    : m_iTourism(0), m_iFavor(0) {}
}
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString TourismIntoFavor::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_iTourism: %d, m_iFavor: %d", m_iTourism, m_iFavor);
    return text;
}
}
