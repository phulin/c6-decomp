#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class CityResource {
public:
    // XP2 declaration 0x2b6bd00
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    unsigned int m_cityID;  // 0x0
    GameCore::ResourceTypes m_eResource;  // 0x4
};

} // namespace GameCore::Player
