#pragma once

#include "Libraries.hpp"

namespace GameCore::WorldBuilder::Player::Remapping { class Entry; }

namespace GameCore::WorldBuilder::Player::Remapping {

using RemapListType = std::list<GameCore::WorldBuilder::Player::Remapping::Entry, std::allocator<GameCore::WorldBuilder::Player::Remapping::Entry> >;

} // namespace GameCore::WorldBuilder::Player::Remapping
