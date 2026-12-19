#pragma once

#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "XP2/Types.hpp"

#include <vector>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <span>

namespace GameCore::Game::Component { enum class VisualStateSequence : int; }
namespace GameCore::Configuration::Game { struct Instance; }
namespace Simulation { struct NotificationUpdate; }

namespace GameCore::Reporting::Notification {

struct Manager : GameCore::Game::Component::IInstance {
    using Simulation::Components::Component::Update;
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static std::unique_ptr<Manager> CreateComponent();
    virtual void RegisterNotifications();
    virtual void UnregisterNotifications();
    std::map<Simulation::DecisionType, std::shared_ptr<PoolType>> pools;
    GameCore::Player::ComponentID Send(const Instance&, std::span<const Simulation::AutoDecision>,
                            const Simulation::PlayerDecisions&, const Simulation::NotificationUpdate&, Simulation::NotificationEffects&);
    std::vector<PlayerNotifications> players;

    using Creator = std::function<std::optional<Instance>(
        const Simulation::AutoDecision&, const Simulation::PlayerDecisions&, const Simulation::NotificationRequest&)>;
    std::map<Simulation::DecisionType, Creator> creators;
    std::shared_ptr<PoolType> base_pool;

    Manager();
    ~Manager() override;
    bool Register(Simulation::DecisionType, Creator);
    void Initialize(GameCore::Game::IInstance*) override;
    void Uninitialize() override;
    [[nodiscard]] bool IsInitialized() const;
    [[nodiscard]] bool AcceptsNotifications(const Simulation::NotificationUpdate&) const;
    [[nodiscard]] PlayerNotifications& EditPlayerNotifications(std::int32_t player);
    [[nodiscard]] const PlayerNotifications& GetPlayerNotifications(std::int32_t player) const;
    [[nodiscard]] std::optional<Instance> Create(const Simulation::AutoDecision&, const Simulation::PlayerDecisions&,
                                                     const Simulation::NotificationUpdate&,
                                                     const Simulation::NotificationRequest& = {}) const;
    [[nodiscard]] virtual PlayerNotifications CreatePlayerNotification();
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
    virtual void Reset();
    // XP2 declaration 0x2d2f650
    bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) override;
    void RestoreVisualState(std::int32_t player, const GameCore::Configuration::Game::Instance&,
                            const Simulation::NotificationUpdate&, Simulation::NotificationEffects&,
                            const std::function<void(PlayerNotifications&)>& restore_visual = {});
    bool Read(Serialization::IStream & loadFrom);
    bool Write(Serialization::OStream & writeTo);
    virtual void RegisterParameters();
};

} // namespace GameCore::Reporting::Notification
