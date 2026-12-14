#pragma once

#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"

namespace Simulation {

// The NPC managers own copyable disconnect functions. Keep one native signal
// handle alive until the manager disconnects or drops its last copy.
inline NpcGame::Handle BindCampLocation(Initialization::Initializer& game, NpcGame::Receiver receiver) {
    const auto bind = [&game](auto* manager, auto lookup) -> NpcGame::Handle {
        auto& owner = game.players.at(manager->player->id);
        if (!owner.player_signals) owner.player_signals = std::make_unique<GameCore::Player::Signals>();
        auto link = owner.GetSignals().request_camp_location.Subscribe(
            [manager, lookup](GameCore::PlayerTypes player, int index) {
                return (manager->*lookup)(int(player), index);
            });
        return [handle = std::make_shared<GameCore::Message::Handle>(std::move(link))] { handle->Unsubscribe(); };
    };
    if (auto* manager = std::get_if<GameCore::Barbarian::Manager*>(&receiver))
        return bind(*manager, &GameCore::Barbarian::Manager::GetCampForTribe);
    return bind(std::get<GameCore::FreeCities::Manager*>(receiver), &GameCore::FreeCities::Manager::GetFreeCityLocation);
}

} // namespace Simulation
