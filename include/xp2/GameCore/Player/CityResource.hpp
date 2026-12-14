#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class CityResource {
public:
    // XP2 declaration 0x2b6bd00
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    unsigned int m_cityID;  // 0x0
    GameCore::ResourceTypes m_eResource;  // 0x4
};

} // namespace xp2::GameCore::Player
