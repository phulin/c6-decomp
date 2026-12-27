#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Pathfinder { class ResultNode; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Pathfinder {

class ResultNodeArray : public ::Types::Vector<GameCore::Pathfinder::ResultNode, ::Types::LinearAlloc::Default<1, 0> > {
public:
    // XP2 declaration 0x2a53a30
    AutoVariableString toString() const;
    // XP2 declaration 0x2a51d40
    const GameCore::Pathfinder::ResultNode * GetTurnDest(int iTurn) const;
};

} // namespace GameCore::Pathfinder
