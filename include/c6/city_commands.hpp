#pragma once

#include "c6/turn.hpp"

namespace c6 {

// Partial. The caller binds the decoded handler. The callback returns
// false for a missing registration. Preview skips all three turn gates.
// Linux XP2 RVA 0x281b230
template<class CanStart>
bool CheckCityCommand(const Processor& turns, std::int32_t id, bool paused, bool preview, CanStart can_start) {
    const auto& player = turns.players.at(id);
    if (!preview && (!player.IsTurnActive() || !turns.IsAllowStrategicCommands(id) ||
        (player.human && paused))) return false;
    return can_start();
}

// Partial. Call with a registered handler only. Start does not revalidate.
// Linux XP2 RVA 0x281b1b0
template<class Start, class UpdatesBlocking, class Update>
void StartCityCommand(Start start, UpdatesBlocking updates_blocking, Update update) {
    start();
    if (updates_blocking()) update();
}

} // namespace c6
