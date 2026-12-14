#pragma once

#include "c6/player_operations/player_operations.hpp"

namespace c6::player_operations {

// The native identifier is the key in the simulator's handler table.
using HandlerEntry = decltype(Registry::handlers)::value_type;

// Linux XP2 RVA 0x2b5a3e0
inline HandlerEntry CopyHandlerEntry(const HandlerEntry& source) { return source; }

} // namespace c6::player_operations
