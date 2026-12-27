#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/City/BuildQueueNode.hpp"
#include "GameCore/Utilities/Queue.hpp"

namespace GameCore::City {

class BuildQueueType : public GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> {
public:
    // XP2 declaration 0x28607e0
    AutoVariableString toString() const;
};

} // namespace GameCore::City
