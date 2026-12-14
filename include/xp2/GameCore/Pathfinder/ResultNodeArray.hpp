#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Pathfinder {

// Native base: public Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1, 0> >
class ResultNodeArray {
public:
    // XP2 declaration 0x26b0da0
    ResultNodeArray();
    // XP2 declaration 0x29436d0
    GameCore::Pathfinder::ResultNodeArray & operator=(GameCore::Pathfinder::ResultNodeArray &&);
    // XP2 declaration 0x2a53a30
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2c04f80
    ResultNodeArray(const GameCore::Pathfinder::ResultNodeArray &);
};

} // namespace xp2::GameCore::Pathfinder
