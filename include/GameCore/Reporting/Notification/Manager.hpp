#pragma once

#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "Simulation/Component.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <span>

namespace GameCore::Game::Component { enum class VisualStateSequence : int; }
namespace Simulation { struct NotificationUpdate; }

namespace GameCore::Reporting::Notification {

struct Manager : Simulation::Components::Component {
    using Simulation::Components::Component::Update;
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, Simulation::Components::Factory);
    static std::unique_ptr<Manager> CreateComponent();
    void UnregisterNotifications();
    void UnregisterXP2Notifications();
    std::map<Simulation::DecisionType, std::shared_ptr<PoolType>> pools;
    GameCore::Player::ComponentID Send(const Instance&, std::span<const Simulation::AutoDecision>,
                            const Simulation::PlayerDecisions&, const Simulation::NotificationUpdate&, Simulation::NotificationEffects&);
    std::array<PlayerNotifications, 64> players{};

    using Creator = std::function<std::optional<Instance>(
        const Simulation::AutoDecision&, const Simulation::PlayerDecisions&, const Simulation::NotificationRequest&)>;
    std::map<Simulation::DecisionType, Creator> creators;
    std::shared_ptr<PoolType> base_pool;
    bool initialized = false;
    bool game_attached = false;

    // Local convenience for existing turn bindings.
    Manager();
    bool Register(Simulation::DecisionType, Creator);
    void Initialize() override;
    void Initialize(bool has_game);
    void Uninitialize() override;
    [[nodiscard]] bool IsInitialized() const;
    [[nodiscard]] bool AcceptsNotifications(const Simulation::NotificationUpdate&) const;
    [[nodiscard]] PlayerNotifications& EditPlayerNotifications(std::int32_t player);
    [[nodiscard]] const PlayerNotifications& GetPlayerNotifications(std::int32_t player) const;
    [[nodiscard]] std::optional<Instance> Create(const Simulation::AutoDecision&, const Simulation::PlayerDecisions&,
                                                     const Simulation::NotificationUpdate&,
                                                     const Simulation::NotificationRequest& = {}) const;
    [[nodiscard]] static PlayerNotifications CreatePlayerNotification();
    GameCore::Player::ComponentID Send(Simulation::DecisionType type, std::uint32_t subtype, std::span<const Simulation::AutoDecision> definitions,
                            const Simulation::PlayerDecisions&, const Simulation::NotificationUpdate&, Simulation::NotificationEffects&);
    GameCore::Player::ComponentID Send(std::optional<Instance>, bool has_definition, const Simulation::PlayerDecisions&,
                            const Simulation::NotificationUpdate&, Simulation::NotificationEffects&);
    void SendAutoNotify(const Simulation::PlayerDecisions&, const Simulation::NotificationUpdate&, Simulation::NotificationEffects&);
    void ProcessAutoActivate(std::int32_t player, const Simulation::NotificationUpdate&, Simulation::NotificationEffects&);
    void DismissExpired(const Simulation::PlayerDecisions&, Simulation::NotificationEffects&);
    void Cleanup(std::int32_t player);

    [[nodiscard]] const Instance* Find(GameCore::Player::ComponentID target) const;
    bool Activate(GameCore::Player::ComponentID target, Simulation::NotificationEffects& effects);
    bool Dismiss(GameCore::Player::ComponentID target, Simulation::NotificationEffects& effects);
    [[nodiscard]] const Instance* FindType(std::uint32_t type, std::int32_t player) const;
    [[nodiscard]] Instance* FindType(std::uint32_t type, std::int32_t player);
    [[nodiscard]] const Instance* FindEndTurnBlocking(std::int32_t state,
                                                          const Simulation::PlayerDecisions& player) const;
    [[nodiscard]] bool HasEndTurnBlocking(std::int32_t state, const Simulation::PlayerDecisions& player) const;
    [[nodiscard]] std::int32_t GetEndTurnBlocking(const Simulation::PlayerDecisions& player) const;

    void Update(const Simulation::PlayerDecisions& player, const Simulation::NotificationUpdate& update,
                Simulation::NotificationEffects& effects);
    // Pass the scheduler's blocking_state by reference so the local event
    // observes the new state. Return it for TurnEffects::EndTurnBlockingState.
    static void SetEndTurnBlockingState(std::int32_t& state, std::int32_t next, bool local,
                                        Simulation::NotificationEffects& effects);
    std::int32_t UpdateEndTurnBlockingState(std::int32_t& state, bool refresh,
                                            const Simulation::PlayerDecisions& player,
                                            const Simulation::NotificationUpdate& update,
                                            Simulation::NotificationEffects& effects);

public:
    // XP2 declaration 0x2d2ed70
    static void Construct();
    // XP2 declaration 0x2d2edb0
    // XP2 declaration 0x2d2ede0
    void Destruct();
    // XP2 declaration 0x2d2ef30
    void Reset();
    // XP2 declaration 0x2d2ef60
    void RegisterNotifications();
    // XP2 declaration 0x2d2f650
    bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2d2f690
    void RestoreVisualState(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d2f820
    bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d2f890
    bool Write(Serialization::OStream & writeTo);
    // XP2 declaration 0x2d2f900
    void RegisterParameters();
};

} // namespace GameCore::Reporting::Notification
