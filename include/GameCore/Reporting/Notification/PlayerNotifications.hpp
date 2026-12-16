#pragma once

#include "GameCore/Reporting/Notification/Instance.hpp"

#include <bit>
#include <cstdint>
#include <list>

namespace GameCore::Reporting::Notification {

struct PlayerNotifications {
    [[nodiscard]] const std::list<Instance>& GetList() const;
    std::uint32_t next_id = 0;
    std::list<Instance> records;
    std::int32_t owner = -1;
    void Initialize(std::int32_t player);
    void Uninitialize();
    [[nodiscard]] Instance* Find(std::uint32_t id);
    [[nodiscard]] const Instance* Find(std::uint32_t id) const;
    [[nodiscard]] const Instance* FindType(std::uint32_t type) const;
    [[nodiscard]] const Instance* FindEndTurnBlocking(std::int32_t state,
                                                          const Simulation::PlayerDecisions& player) const;
    [[nodiscard]] bool HasEndTurnBlocking(std::int32_t state, const Simulation::PlayerDecisions& player) const;
    [[nodiscard]] std::int32_t GetEndTurnBlocking(const Simulation::PlayerDecisions& player) const;
    [[nodiscard]] bool IsRedundant(const Instance& candidate, const Simulation::PlayerDecisions& player) const;
    [[nodiscard]] Instance* FindAutoActivate(std::int32_t minimum_severity, bool network);
    // Linux XP2 RVA 0x2d30ec0
    [[nodiscard]] static Instance* FindAutoActivate(auto&& entries, std::int32_t minimum_severity,
                                                        bool network) {
        Instance* first = nullptr;
        for (auto* record : entries) {
            if (!record || !record->IsAutoActivate(network)) continue;
            const auto severity = std::bit_cast<std::int32_t>(record->GetSeverity());
            if (!record->bypass_severity && severity < minimum_severity) continue;
            if (record->IsLocked()) return record;
            if (!first && !record->HasBeenActivated()) first = record;
        }
        return first;
    }
    [[nodiscard]] bool CanUserDismiss(std::uint32_t id) const;
    GameCore::Player::ComponentID Add(Instance record, const Simulation::PlayerDecisions& player, Simulation::NotificationEffects& effects);
    void ExpireAllSupersededBy(const Instance& incoming);
    bool Activate(std::int32_t player, std::uint32_t id, bool activation_flag, Simulation::NotificationEffects& effects);
    bool Dismiss(std::int32_t player, std::uint32_t id, Simulation::NotificationEffects& effects);
    void DismissExpired(const Simulation::PlayerDecisions& player, Simulation::NotificationEffects& effects);
    void Cleanup();
    bool operator==(const PlayerNotifications&) const = default;

public:
    // XP2 declaration 0x2d2fa80
    static void Construct();
    // XP2 declaration 0x2d2fe90
    void Destruct();
    // XP2 declaration 0x2d312b0
    void RestoreVisualState();
};

} // namespace GameCore::Reporting::Notification

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::Reporting::Notification::PlayerNotifications&);
IStream& operator>>(IStream&, GameCore::Reporting::Notification::PlayerNotifications&);
} // namespace Serialization
