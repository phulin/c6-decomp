#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/GreatWorkObjectTypes.hpp"

namespace GameCore::Player {

class GreatWorkObjectTourismModifier {
public:
    GameCore::GreatWorkObjectTypes m_eGreatWorkObjectType;
    int m_iTourismMod;
    bool m_bNoTourism;
    // XP2 declaration 0x2a7efa0
    GreatWorkObjectTourismModifier();
    // XP2 declaration 0x2a81ca0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
