#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Messages { class BaseMessage; }

namespace GameCore::Messages {

using MessageMap = eastl::map<unsigned int, GameCore::Messages::BaseMessage *, eastl::less<unsigned int>, eastl::allocator>;

} // namespace GameCore::Messages
