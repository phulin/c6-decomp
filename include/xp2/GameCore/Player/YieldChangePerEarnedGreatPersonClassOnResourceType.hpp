#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class YieldChangePerEarnedGreatPersonClassOnResourceType {
public:
    // XP2 declaration 0x2b14890
    YieldChangePerEarnedGreatPersonClassOnResourceType();
    // XP2 declaration 0x2b14a30
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::YieldTypes m_eYield;  // 0x0
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;  // 0x4
    GameCore::ResourceTypes m_eResource;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameCore::Player
