#pragma once

#include "XP2/Types.hpp"

#include <functional>
#include <optional>

namespace GameCore::Diplomacy { struct Manager; }
namespace Simulation::Diplomacy { struct Fields; struct Notice; }
namespace GameCore::Diplomacy::Statement { struct Instance; }
namespace Simulation::Messages { class Manager; }
namespace Simulation::Deals { struct Context; }

namespace GameCore::Reporting::Notification {

struct Instance;

// Borrow the caller's statement and its existing per-owner notice metadata.
// Keep these bindings live until the corresponding list occurrence is removed.
struct DiplomacySession {
    GameCore::Diplomacy::Manager& game;
    Simulation::Diplomacy::Notice& notice;
    const Simulation::Diplomacy::Fields& fields;
    Simulation::Messages::Manager& queue;
    Simulation::Deals::Context& deals;
    // Return the war change turn only if the recipient is at war with the sender.
    std::function<std::optional<std::int32_t>(std::int32_t, std::int32_t)> war_changed_turn;
    bool paused = false;

    static bool IsStatementTypeInGroup(std::uint32_t type, std::uint32_t group);
    static bool HasDealItems(const GameCore::Diplomacy::Statement::Instance&);
    [[nodiscard]] std::uint32_t GetStatementType() const;
    void Initialize(Instance&) const;
    void OnNotificationAdded(const Instance*) const;
    void RemoveOlderPendingNotificationsForAction(std::uint32_t action, std::int32_t from,
                                                  std::int32_t to, GameCore::Player::ComponentID except) const;
    void ExpireIfSupersededBy(const Instance& self, const Instance& incoming) const;
    [[nodiscard]] bool IsExpired(const Instance&) const;
    [[nodiscard]] bool IsNeeded() const;

public:
    // XP2 declaration 0x2d2bb10
    static void Construct();
    // XP2 declaration 0x2d2c0f0
    GameCore::Diplomacy::Action::Types::Type GetActionType() const;
    // XP2 declaration 0x2d2c160
    GameCore::Diplomacy::SessionID GetSessionID() const;
    // XP2 declaration 0x2d2c430
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2c450
    static void Register();
    // XP2 declaration 0x2d2c5a0
    void Destruct();
};

} // namespace GameCore::Reporting::Notification
