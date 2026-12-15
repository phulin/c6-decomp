#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/City/BuildQueueNode.hpp"

namespace GameCore::City {

class BuildQueueType : public GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> {
public:
    GameCore::City::BuildQueueType & operator=(const GameCore::City::BuildQueueType &);
    BuildQueueType();
    // XP2 declaration 0x285f3c0
    GameCore::City::BuildQueueType & operator=(GameCore::City::BuildQueueType &&);
    // XP2 declaration 0x28607e0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City
