#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/Gossip/RegistrationEntry.hpp"
#include "GameCore/GossipTypes.hpp"

namespace GameCore::Game::Gossip {

using RegistrationMap = eastl::hash_map<GameCore::GossipTypes, GameCore::Game::Gossip::RegistrationEntry, eastl::hash<GameCore::GossipTypes>, eastl::equal_to<GameCore::GossipTypes>, eastl::allocator, false>;

} // namespace GameCore::Game::Gossip
