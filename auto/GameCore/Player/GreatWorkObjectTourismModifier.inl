#pragma once
#include "GameCore/Player/GreatWorkObjectTourismModifier.hpp"
namespace GameCore::Player {
inline GreatWorkObjectTourismModifier::GreatWorkObjectTourismModifier()
    : m_eGreatWorkObjectType(GreatWorkObjectTypes::NO_GREATWORKOBJECTTYPE), m_iTourismMod(0), m_bNoTourism(false) {}
}
