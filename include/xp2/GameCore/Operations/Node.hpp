#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Operations/Operation.hpp"

namespace xp2::GameCore::Operations {

class Node : public GameCore::Operations::Operation {
public:
    // XP2 declaration 0x2a50030
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    int iPushTurn;  // 0x28
};

} // namespace xp2::GameCore::Operations
