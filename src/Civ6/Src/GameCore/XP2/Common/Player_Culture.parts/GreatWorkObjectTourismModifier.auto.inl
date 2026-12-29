#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
namespace GameCore::Player {
inline GreatWorkObjectTourismModifier::GreatWorkObjectTourismModifier()
    : m_eGreatWorkObjectType(GreatWorkObjectTypes::NO_GREATWORKOBJECTTYPE), m_iTourismMod(0), m_bNoTourism(false) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString GreatWorkObjectTourismModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("GreatWorkObject: %i, Tourism: %i", m_eGreatWorkObjectType, m_iTourismMod);
    return text;
}
}
