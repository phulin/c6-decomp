#pragma once

#include "GameCore/Player/ComponentID.hpp"

#include <memory>
#include <vector>

namespace Simulation { struct AutoDecision; struct NotificationRequest; struct PlayerDecisions; }

namespace GameCore::Reporting::Notification {

struct Instance;
struct Manager;
struct PoolType;

struct PromoteUnit {
    GameCore::Player::ComponentID target{-1, 0, UINT32_MAX};
    std::vector<GameCore::Player::ComponentID> units{};
    [[nodiscard]] const GameCore::Player::ComponentID& GetTarget() const noexcept;
    void SetTarget(const GameCore::Player::ComponentID&) noexcept;
    bool operator==(const PromoteUnit&) const = default;
    void AddPromotableUnit(GameCore::Player::ComponentID unit);
    static Instance Create(const std::shared_ptr<PoolType>&, const Simulation::AutoDecision&,
                               const Simulation::PlayerDecisions&, const Simulation::NotificationRequest&);
    static bool Register(Manager&);

public:
    // XP2 declaration 0x2d317b0
    static void Construct();
    // XP2 declaration 0x2d31df0
    // XP2 declaration 0x2d31e20
    void Destruct();
};

} // namespace GameCore::Reporting::Notification
