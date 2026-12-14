#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class GreatWorkObjectTourismModifier {
public:
    // XP2 declaration 0x2a81ca0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::GreatWorkObjectTypes m_eGreatWorkObjectType;  // 0x0
    int m_iTourismMod;  // 0x4
    bool m_bNoTourism;  // 0x8
};

} // namespace xp2::GameCore::Player
