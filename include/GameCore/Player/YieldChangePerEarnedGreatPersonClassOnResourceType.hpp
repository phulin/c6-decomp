#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class YieldChangePerEarnedGreatPersonClassOnResourceType {
public:
    // XP2 declaration 0x2b14890
    YieldChangePerEarnedGreatPersonClassOnResourceType();
    // XP2 declaration 0x2b14a30
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::YieldTypes m_eYield;  // 0x0
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;  // 0x4
    GameCore::ResourceTypes m_eResource;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace GameCore::Player
