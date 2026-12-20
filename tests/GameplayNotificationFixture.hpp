#pragma once

#include "DefinitionContext.hpp"
#include "GameCore/Reporting/Notification.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

namespace Simulation::Test {

struct GameplayNotifications final : NotificationEffects {
    DefinitionContext live;
    GameCore::XP2::Reporting::Notification::Manager manager;
    std::vector<AutoDecision> types;
    TurnNotifications slot{manager, *this};
    int activations = 0, blocks = 0;

    GameplayNotifications(Initialization::Initializer& game, std::initializer_list<unsigned> hashes)
        : live(game) {
        manager.Initialize(nullptr);
        for (unsigned hash : hashes) types.push_back({DecisionType(hash), 0, false});
        slot.update.automatic = types;
        slot.update.configured_human = true;
        slot.update.turn_active = true;
        live.notifications[0] = live.notifications[1] = &slot;
    }

    void Added(int, const GameCore::Reporting::Notification::Instance&) override {}
    void Activated(int, const GameCore::Reporting::Notification::Instance&, bool) override { ++activations; }
    void Dismissed(int, const GameCore::Reporting::Notification::Instance&) override {}
    void LocalBlockingChanged(int, int) override { ++blocks; }
};

} // namespace Simulation::Test
