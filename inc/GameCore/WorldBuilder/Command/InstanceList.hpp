#pragma once

#include "Libraries.hpp"

namespace GameCore::WorldBuilder::Command { class Instance; }

namespace GameCore::WorldBuilder::Command {

using InstanceList = eastl::list<std::shared_ptr<GameCore::WorldBuilder::Command::Instance>, eastl::allocator>;

} // namespace GameCore::WorldBuilder::Command
