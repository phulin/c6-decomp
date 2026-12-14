#pragma once

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Message/Handle.hpp"

namespace Simulation::History {

// The typed slot returned by SubscribeHandle retains the signal endpoint.
// With no current game XP2 clears the token without touching that endpoint.
inline void Unsubscribe(GameCore::Message::Handle& handle) {
    if (GameCore::Context::Globals::GetGame()) handle.Unsubscribe();
    handle.clear();
}

} // namespace Simulation::History
