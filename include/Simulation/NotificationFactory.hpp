#pragma once

#include <initializer_list>
#include <memory>

namespace Simulation { struct AutoDecision; struct PlayerDecisions; struct NotificationRequest; }
namespace GameCore::Reporting::Notification { struct Manager; struct PoolType; struct Instance; }

namespace Simulation::Reporting {

// Manager owns a pool per concrete notification class. Several type hashes can
// register the same creator and therefore borrow the same pool.
using NotificationFactory = GameCore::Reporting::Notification::Instance(
    const std::shared_ptr<GameCore::Reporting::Notification::PoolType>&,
    const AutoDecision&, const PlayerDecisions&, const NotificationRequest&);

void RegisterFactory(GameCore::Reporting::Notification::Manager&, NotificationFactory*,
                     std::initializer_list<unsigned> types);

} // namespace Simulation::Reporting
