#pragma once
#include "GameCore/WorldBuilder/Command/BlockCommand.hpp"
namespace GameCore::WorldBuilder::Command {
inline uint BlockCommand::GetType() const {
    return 0x16244647;
}
}
