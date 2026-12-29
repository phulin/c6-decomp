#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Messages { struct MessageEntry; }

namespace GameCore::Messages {

using MessageQueue = eastl::list<GameCore::Messages::MessageEntry, eastl::allocator>;

} // namespace GameCore::Messages
