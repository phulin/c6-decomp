#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Utilities/Queue.hpp"

namespace xp2::GameCore::City {

class BuildQueueType : public GameCore::Utilities::Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">> {
public:
    // XP2 declaration 0x270bae0
    GameCore::City::BuildQueueType & operator=(const GameCore::City::BuildQueueType &);
    // XP2 declaration 0x270bbc0
    BuildQueueType();
    // XP2 declaration 0x285f3c0
    GameCore::City::BuildQueueType & operator=(GameCore::City::BuildQueueType &&);
    // XP2 declaration 0x28607e0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
};

} // namespace xp2::GameCore::City
