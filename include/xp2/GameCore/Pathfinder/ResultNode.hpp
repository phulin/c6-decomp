#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Pathfinder {

class ResultNode {
protected:
    ResultNode() = default;
public:
    // XP2 declaration 0x26b0b90
    GameCore::Pathfinder::ResultNode & operator=(const GameCore::Pathfinder::ResultNode &);
    // XP2 declaration 0x26b17a0
    ResultNode(GameCore::Pathfinder::ResultNode &&);
    // XP2 declaration 0x2a539b0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2c05060
    ResultNode(const GameCore::Pathfinder::ResultNode &);
private:
    GameCore::FixedPoint m_xData1;  // 0x0
    int m_iData2;  // 0x4
    int m_iFlags;  // 0x8
    short m_iX;  // 0xc
    short m_iY;  // 0xe
};

} // namespace xp2::GameCore::Pathfinder
