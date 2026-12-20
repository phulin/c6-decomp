#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class GreatPersonEarnedBoost {
public:
    // XP2 declaration 0x2b14a90
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    int person_class;
    bool tech_boost, other_players;
    bool operator==(const GreatPersonEarnedBoost&) const;
};

} // namespace GameCore::Player
