#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"
#include "GameCore/Utilities/queue.hpp"
#include "c6/production.hpp"

namespace GameCore::City {

class BuildQueueType : public GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> {
public:
    // XP2 declaration 0x270bae0
    GameCore::City::BuildQueueType & operator=(const GameCore::City::BuildQueueType &);
    // XP2 declaration 0x270bbc0
    BuildQueueType();
    // XP2 declaration 0x285f3c0
    GameCore::City::BuildQueueType & operator=(GameCore::City::BuildQueueType &&);
    // XP2 declaration 0x28607e0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City
