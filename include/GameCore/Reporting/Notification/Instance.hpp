#pragma once

#include "Data/TypedVariant.hpp"
#include "Serialization/SavedText.hpp"

#include "GameCore/Reporting/Notification/PromoteUnit.hpp"
#include "Simulation/DecisionType.hpp"
#include "Simulation/NotificationRequest.hpp"

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <string>

namespace Data {
bool operator==(const TypedVariantVectorMap&, const TypedVariantVectorMap&);
}
namespace GameCore::Notifications { enum class Types : int; }
namespace GameCore::Notifications::Group { enum class Types : int; }
namespace GameCore::Player { struct Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; class OStream; }
namespace Simulation { class NotificationEffects; }
namespace Simulation::Initialization { struct Initializer; }

namespace GameCore::Reporting::Notification {

struct DiplomacySession;

struct Instance {
    [[nodiscard]] const Simulation::PlotCoord& GetLocation() const;
    [[nodiscard]] const std::map<std::uint32_t, std::int32_t>& GetParameters() const;
    [[nodiscard]] std::int32_t GetAddedTurn() const;
    [[nodiscard]] std::int32_t GetCount() const;
    [[nodiscard]] std::int32_t GetPlayerID() const;
    [[nodiscard]] const GameCore::Player::Instance* GetPlayer(const Simulation::Initialization::Initializer&) const;
    Instance& Assign(const Instance&);
    static void UnregisterDefault(PoolType&);

    std::uint32_t type = 0;
    std::uint32_t severity = 0;
    Simulation::PlotCoord location = Simulation::PlotCoord::Default();
    GameCore::Player::ComponentID target{};
    bool allow_duplicates = false;
    std::optional<std::int32_t> duplicate_key{};
    std::int32_t blocking = 0;
    std::int32_t added_turn = -1;
    std::int32_t expire_delta = 0;
    std::int32_t count = 1;
    mutable std::int32_t locks = 0;
    bool dismissed = false;
    bool can_user_dismiss = true;
    bool check_expiry_on_add = false;
    bool auto_activate = false;
    bool force_offline_activation = false;
    bool bypass_severity = false;
    bool activated = false;
    bool blocks_turn_advancement = false, expired = false;
    std::uint32_t id = UINT32_MAX;

    std::int16_t owner = -1, component_type = 0x26;
    std::uint32_t group = 0xb6fa1284;
    bool automatic = false;
    bool base_only = false;

    std::shared_ptr<PoolType> pool{};
    const DiplomacySession* diplomacy = nullptr;
    std::optional<PromoteUnit> promotion{};
    std::int32_t defeated_player = -1;
    bool request_defeat_session = false, defeat_expired = false;

    std::string message{}, summary{};
    std::map<std::uint32_t, std::int32_t> integers{};
    std::vector<Simulation::SavedText::Argument> message_arguments{}, summary_arguments{};
    Data::TypedVariantVectorMap parameters{};
    using DuplicateCheck = bool (*)(const Instance&, const Instance&);
    DuplicateCheck duplicate_check = nullptr;
    [[nodiscard]] std::int32_t Integer(std::uint32_t key) const;
    [[nodiscard]] bool BaseDuplicate(const Instance&) const;
    void SetMessage(const std::string&);
    void SetSummary(const std::string&);
    void SetLocation(Simulation::PlotCoord);
    void InitializeText(const Simulation::AutoDecision* definition);

    [[nodiscard]] bool IsTargetValid() const;
    [[nodiscard]] bool BaseExpired(const Simulation::PlayerDecisions&) const;
    void ActivateDefeat(std::int32_t player, Simulation::NotificationEffects&);

    static Instance Create(const std::shared_ptr<PoolType>&, const Simulation::AutoDecision&,
                               const Simulation::PlayerDecisions&, bool base, const Simulation::NotificationRequest& = {});
    void Release();
    void OnAdd();
    void ExpireIfSupersededBy(const Instance& incoming);
    [[nodiscard]] static Instance Construct(std::uint32_t type);
    [[nodiscard]] static std::uint32_t GetSeverityTypeFromHash(std::uint32_t hash);
    void Initialize(std::uint32_t hash, const Simulation::PlayerDecisions& player, bool is_automatic,
                    const Simulation::AutoDecision* definition, const Simulation::NotificationParameters& parameters = {},
                    const GameCore::Map::IInstance* map = nullptr);
    [[nodiscard]] GameCore::Player::ComponentID GetID() const;
    void SetPlayerID(std::int32_t player);
    void SetID(std::int32_t player, std::uint32_t number);
    void SetAddedTurn(const Simulation::PlayerDecisions& player);
    [[nodiscard]] bool IsDismissed() const;
    void Activate(std::int32_t player, bool flag, Simulation::NotificationEffects& effects);
    void Dismiss(std::int32_t player, Simulation::NotificationEffects& effects);

    // Apply the subclass overrides to a fresh, definition-initialized record.
    void InitializeDecision(Simulation::DecisionType kind, const Simulation::PlayerDecisions& player);
    [[nodiscard]] std::uint32_t GetSeverity() const;
    [[nodiscard]] bool HasBeenActivated() const;
    [[nodiscard]] bool IsLocked() const;
    std::int32_t GetLock() const;
    std::int32_t ReleaseLock() const;
    [[nodiscard]] bool IsAutoActivate(bool network) const;
    [[nodiscard]] bool IsExpired(const Simulation::PlayerDecisions& player) const;
    [[nodiscard]] bool IsValidForPhase(const Simulation::PlayerDecisions& player) const;
    [[nodiscard]] bool IsNeeded(const Simulation::PlayerDecisions& player) const;
    [[nodiscard]] bool IsDuplicate(const Instance& existing) const;
    [[nodiscard]] std::int32_t GetEndTurnBlocking(const Simulation::PlayerDecisions& player) const;
    bool operator==(const Instance&) const = default;

public:
    GameCore::Notifications::Types GetType() const;
    // XP2 declaration 0x2cd0310
    // DWARF: Localization::String & GetMessageA() const;
    Localization::String & GetMessageA() const;
    // XP2 declaration 0x2cd0320
    // DWARF: Localization::String & GetSummary() const;
    Localization::String & GetSummary() const;
    // XP2 declaration 0x2cd0490
    int GetExpireTurn() const;
    // XP2 declaration 0x2cd04f0
    GameCore::Notifications::Group::Types GetGroup() const;
    // XP2 declaration 0x2cd0640
    bool IsAutoNotify() const;
    // XP2 declaration 0x2cd0650
    bool IsLocationValid() const;
    // XP2 declaration 0x2d2d780
    // XP2 declaration 0x2d2d7c0
    void Destruct();
    bool Read(Serialization::IStream & loadFrom);
    bool Write(Serialization::OStream & writeTo) const;
    // XP2 declaration 0x2d2e430
    void SetAddedTurn(int iTurn);
    // XP2 declaration 0x2d2e440
    void SetExpireTurnDelta(int iTurnDelta);
    // XP2 declaration 0x2d2e4a0
    void SetPool(GameCore::Reporting::Notification::PoolType * pkPool);
    // XP2 declaration 0x2d2e500
    bool IsVisibleInUI() const;
    // XP2 declaration 0x2d2e550
    bool IsIconDisplayable() const;
    // XP2 declaration 0x2d2e630
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    static void RegisterDefault();
};

} // namespace GameCore::Reporting::Notification
