#pragma once

#include "Localization/String.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Game/Components.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <functional>
#include <list>
#include <optional>
#include <map>
#include <memory>
#include <span>
#include <string>
#include <vector>
#include <variant>

namespace Simulation::Initialization { struct Initializer; }

namespace Simulation {

namespace Policies {
struct PlayerPolicies;
struct Context;
}

// Results of the unit and formation queries, in player unit iteration order.
struct UnitDecision {
    bool processed_turn = false;
    bool delayed_death = false;
    bool needs_attention = false;
    bool can_move = false;
    bool can_cycle_past = false;
    bool ready_to_move = false;
    bool automated = false;
    std::int32_t ai_type = -1;
    bool formation_moved = false;
};

// Linux XP2 RVA 0x27a9f20 (default member initialization)
struct UnitCounts {
    std::uint32_t total = 0;
    std::uint32_t movable = 0;
    std::uint32_t excluded = 0;
    std::uint32_t attention = 0;
    bool operator==(const UnitCounts&) const = default;
};

void GetUnitCounts(std::span<const UnitDecision> units, bool human, UnitCounts& counts);

struct CityCommandManager;
namespace CityCommandRequests { struct Definitions; }

struct DecisionSources;
struct UnitStart;
struct ActivationCity;

struct CityDecision {
    std::uint32_t id;
    bool delayed_death;
    bool queue_empty;
    std::int32_t just_conquered_from = -1;
    // Null when the center lookup finds no district.
    const CityCommandManager* center_commands = nullptr;
    const ActivationCity* activation = nullptr;
};

struct PolicyDecision {
    const Policies::PlayerPolicies& state;
    const Policies::Context& context;
};

// One player's current query inputs. Spans are borrowed for the call.
struct PlayerDecisions {
    std::int32_t player = -1;
    std::int32_t turn = 0;
    bool human = false;
    bool strategic_commands = false;
    bool tactical_commands = false;
    std::span<const UnitDecision> units{};
    std::span<const CityDecision> cities{};
    std::int32_t researching_tech = -1;
    bool more_to_research = false;
    bool can_research_current = false;
    std::int32_t progressing_civic = -1;
    bool more_civics = false;
    bool can_progress_current = false;
    bool previously_active_this_turn = false;
    const PolicyDecision* policies = nullptr;

    const CityCommandRequests::Definitions* command_definitions = nullptr;
    std::int32_t start_turn = 0;
    bool has_era = false, has_start_era = false;
    std::span<const bool> starting_government_changes{};
    const DecisionSources* sources = nullptr;
    const UnitStart* unit_start = nullptr; // Live activation roster for unit queries.

    [[nodiscard]] bool GetStartingGovernmentNotification() const;
    [[nodiscard]] std::uint32_t GetFirstRangedAttackCityID() const;
    [[nodiscard]] std::uint32_t CityCount() const;

    [[nodiscard]] UnitCounts CommandUnitCounts() const;
    [[nodiscard]] std::int32_t CommandUnitCount() const;
};

}

namespace GameCore::Player {

struct ComponentID {
    std::int16_t owner = -1;
    std::int16_t type = -1;
    std::uint32_t id = UINT32_MAX;
    // Linux XP2 RVA 0x1fd0e30
    [[nodiscard]] std::int32_t GetPlayer() const noexcept { return owner; }
    // Linux XP2 RVA 0x1fe6b70
    [[nodiscard]] std::int32_t GetOwner() const noexcept { return owner; }
    // Linux XP2 RVA 0x1fd1080
    [[nodiscard]] std::uint32_t GetID() const noexcept { return id; }
    // Linux XP2 RVA 0x2724910
    void SetOwner(std::int32_t player) noexcept { owner = static_cast<std::int16_t>(player); }
    // Linux XP2 RVA 0x277c7f0
    void SetPlayer(std::int32_t player) noexcept { owner = static_cast<std::int16_t>(player); }
    // Linux XP2 RVA 0x2724930
    void SetID(std::uint32_t value) noexcept { id = value; }
    // Linux XP2 RVA 0x2724940
    void SetType(std::int32_t kind) noexcept { type = static_cast<std::int16_t>(kind); }
    // Linux XP2 RVA 0x2724990
    void Set(std::int32_t player, std::uint32_t value) noexcept {
        owner = static_cast<std::int16_t>(player);
        id = value;
    }
    // Linux XP2 RVA 0x2c9b100
    void Set(std::int32_t player, std::uint32_t value, std::int32_t kind) noexcept {
        owner = static_cast<std::int16_t>(player);
        type = static_cast<std::int16_t>(kind);
        id = value;
    }
    // Linux XP2 RVA 0x2003840
    void Reset() noexcept {
        owner = -1;
        id = UINT32_MAX;
    }
    // Linux XP2 RVA 0x21a37d0
    [[nodiscard]] bool IsInvalid() const noexcept {
        return owner == -1 && id == UINT32_MAX;
    }
    // Linux XP2 RVA 0x208e9e0
    [[nodiscard]] bool IsValid() const {
        return owner != -1 && id != UINT32_MAX;
    }
    // Linux XP2 RVA 0x2006720
    bool operator==(const ComponentID& rhs) const {
        return owner == rhs.owner && id == rhs.id && type == rhs.type;
    }
    // Linux XP2 RVA 0x1fe2480
    bool operator!=(const ComponentID& rhs) const {
        return owner != rhs.owner || id != rhs.id || type != rhs.type;
    }
    // Linux XP2 RVA 0x2166b20
    [[nodiscard]] std::int32_t GetType() const noexcept { return type; }
    // Linux XP2 RVA 0x1fe5c30
    [[nodiscard]] std::uint64_t GetBits() const noexcept {
        return (std::uint64_t{id} << 32) | (std::uint32_t{static_cast<std::uint16_t>(type)} << 16)
            | static_cast<std::uint16_t>(owner);
    }

public:
    // XP2 declaration 0x1fcd6d0
    GameCore::Player::ComponentID & Assign(const GameCore::Player::ComponentID & rhs);
    // XP2 declaration 0x1fd0e20
    static void Construct(uint64_t newBits);
    // XP2 declaration 0x1fe21f0
    static void Construct();
    // XP2 declaration 0x1fe4710
    // DWARF: ComponentID(GameCore::PlayerTypes playerID, uint objectID, GameCore::Player::ComponentID::Type eType);
    static void Construct(GameCore::PlayerTypes playerID, unsigned int objectID, int eType);
    // XP2 declaration 0x1ff8e80
    static void Construct(const GameCore::Player::ComponentID & rhs);
    // XP2 declaration 0x2697520
    static void Construct(const GameCore::Player::ComponentID * prhs);
    // XP2 declaration 0x2d56260
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Reporting::Notification {

struct Instance;

struct Manager;

struct PoolType;

} // namespace GameCore::Reporting::Notification

namespace Simulation {
struct AutoDecision;
struct NotificationRequest;

}

namespace GameCore::Reporting::Notification {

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

namespace Simulation {

enum class DecisionType : std::uint32_t {
    DiplomacySession = 0xe661da67,
    AcknowledgeEmergency = 0x7dc3b971,
    ChooseArtifactPlayer = 0x6819cf98,
    ChooseBelief = 0x276cf66c,
    ChooseDragnetPriority = 0x652183a2,
    ChooseEscapeRoute = 0x23d49db5,
    ChoosePantheon = 0x9456ed4a,
    ChooseReligion = 0xa6fdd52e,
    ClaimGreatPerson = 0xeb9cfe56,
    CommemorationAvailable = 0x403ba153,
    CongressInSession = 0x3b627e38,
    CongressResults = 0x05c859e1,
    ConsiderCongress = 0x35600c64,
    ConsiderDisloyalCity = 0x291bf084,
    ForeignCityBecameFreeCity = 0x01084acd,
    GiveInfluenceToken = 0x579b28d1,
    GovernorAppointment = 0x77af5297,
    GovernorIdleNotification = 0x22508f03,
    GovernorOpportunity = 0x66b458a0,
    GovernorPromotionNotification = 0xe713cfb6,
    PlayerDefeated = 0x85ace716,
    PromoteUnit = 0x2ba6e111,
    ChooseCityProduction = 0x40fb81ed,
    ChooseCivic = 0xe1d3d3ac,
    ChooseTech = 0x592df4c8,
    CommandUnits = 0xfe4d413d,
    ConsiderRazeCity = 0xdac0133b,
    CityRangeAttack = 0xb9985c59,
    ConsiderGovernmentChange = 0xb6bfb191,
    FillCivicSlot = 0x6331a2b6,
};

class NotificationEffects;
}

namespace GameCore::Reporting::Notification { struct DiplomacySession; }

namespace Simulation {

// Input after variant conversion. Nested coordinates require a valid pair,
// while a directly typed PlotCoord is assigned even if invalid.
struct NotificationParameters {
    struct Coordinates {
        std::optional<std::int32_t> x{}, y{};
    };
    std::variant<std::monostate, Coordinates, PlotCoord, std::int32_t> location{};
    std::optional<GameCore::Player::ComponentID> target{};
    std::optional<bool> auto_activate{}, bypass_severity{};
    std::optional<std::uint32_t> group{}, severity{};
    bool check_expiry_on_add = false;
    std::optional<std::int32_t> expire_delta{};
    bool expires_this_turn = false, expires_next_turn = false;
    bool can_user_dismiss = true, allow_duplicates = false;
    std::optional<std::int32_t> duplicate_key{};
    std::int32_t defeated_player = -1;
    bool request_defeat_session = false;
    std::map<std::uint32_t, std::int32_t> integers{};
    std::optional<std::string> message{}, summary{};
    void SetInteger(std::uint32_t key, std::int32_t value);
};

struct NotificationRequest {
    bool automatic = true;
    NotificationParameters parameters{};
    const GameCore::Map::IInstance* map = nullptr;
};

}

namespace GameCore::Reporting::Notification {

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
    GameCore::Player::ComponentID target{-1, 0, UINT32_MAX};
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
    // Linux XP2 RVA 0x2722e10
    [[nodiscard]] GameCore::Player::ComponentID GetID() const { return {owner, component_type, id}; }
    // Linux XP2 RVA 0x2d2dd00
    void SetPlayerID(std::int32_t player) { owner = static_cast<std::int16_t>(player); }
    void SetID(std::int32_t player, std::uint32_t number);
    // Linux XP2 RVA 0x2d2e410
    void SetAddedTurn(const Simulation::PlayerDecisions& player) { added_turn = player.turn; }
    // Linux XP2 RVA 0x2722dd0
    [[nodiscard]] bool IsDismissed() const { return dismissed; }
    void Activate(std::int32_t player, bool flag, Simulation::NotificationEffects& effects);
    void Dismiss(std::int32_t player, Simulation::NotificationEffects& effects);

    // Apply the subclass overrides to a fresh, definition-initialized record.
    void InitializeDecision(Simulation::DecisionType kind, const Simulation::PlayerDecisions& player);
    // Linux XP2 RVA 0x2cd05c0
    [[nodiscard]] std::uint32_t GetSeverity() const { return severity; }
    // Linux XP2 RVA 0x2d313c0
    [[nodiscard]] bool HasBeenActivated() const { return activated; }
    // Linux XP2 RVA 0x2ab70e0
    [[nodiscard]] bool IsLocked() const { return locks > 0; }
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
    // XP2 declaration 0x2722dc0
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
    // XP2 declaration 0x2d2df60
    bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d2e0b0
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
    // XP2 declaration 0x2d2e650
    static void RegisterDefault();
};

struct CityRangeAttack {
    static void Initialize(Instance&);
    static bool IsExpired(const Simulation::PlayerDecisions&);
    static bool IsValidForPhase(const Simulation::PlayerDecisions&);

public:
    // XP2 declaration 0x2d2a4b0
    static void Construct();
    // XP2 declaration 0x2d2a580
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2a5a0
    static void Register();
    // XP2 declaration 0x2d2a660
    void Destruct();
};

struct ConsiderGovernmentChange {
    static void Initialize(Instance&);
    static bool IsExpired(const Simulation::PlayerDecisions&);
    static bool IsValidForPhase(const Simulation::PlayerDecisions&);

public:
    // XP2 declaration 0x2d2b520
    static void Construct();
    // XP2 declaration 0x2d2b610
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2b630
    static void Register();
    // XP2 declaration 0x2d2b6f0
    void Destruct();
};

struct FillCivicSlot {
    static void Initialize(Instance& record);
    [[nodiscard]] static bool IsExpired(const Simulation::PlayerDecisions& player);
    [[nodiscard]] static bool IsValidForPhase(const Simulation::PlayerDecisions& player);

public:
    // XP2 declaration 0x2d2c8f0
    static void Construct();
    // XP2 declaration 0x2d2ca00
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2ca20
    static void Register();
    // XP2 declaration 0x2d2cb00
    void Destruct();
};

} // namespace GameCore::Reporting::Notification

namespace Simulation {

class NotificationEffects {
public:
    virtual ~NotificationEffects() = default;
    // Request a session with the current local player. Only used by PlayerDefeated.
    virtual void RequestSession(std::int32_t from, std::uint32_t statement);
    virtual void Added(std::int32_t player, const GameCore::Reporting::Notification::Instance& record) = 0;
    virtual void Activated(std::int32_t player, const GameCore::Reporting::Notification::Instance& record, bool activation_flag) = 0;
    virtual void Dismissed(std::int32_t player, const GameCore::Reporting::Notification::Instance& record) = 0;
    virtual void LocalBlockingChanged(std::int32_t previous, std::int32_t current) = 0;
};

namespace Diplomacy { struct Notice; }

}

namespace GameCore::Diplomacy { struct Manager; }
namespace Simulation::Diplomacy { struct Fields; }
namespace GameCore::Diplomacy::Statement { struct Instance; }
namespace Simulation::Messages { class Manager; }
namespace Simulation::Deals { struct Context; }

namespace GameCore::Reporting::Notification {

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

struct PoolType {
    void Clear();
    std::vector<Instance> available;

public:
    // XP2 declaration 0x2d28f90
    static void Construct();
};

} // namespace GameCore::Reporting::Notification

namespace Simulation {

namespace NotificationPools {
struct ChooseArtifactPlayer {
    // Linux XP2 RVA 0x2d29530
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct ChooseBelief {
    // Linux XP2 RVA 0x2d296f0
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct ChooseCivic {
    // Linux XP2 RVA 0x2d29aa0
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct ChooseDragnetPriority {
    // Linux XP2 RVA 0x2d29cd0
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct ChooseEscapeRoute {
    // Linux XP2 RVA 0x2d29e70
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct ChooseCityProduction {
    // Linux XP2 RVA 0x2d298d0
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct ChoosePantheon {
    // Linux XP2 RVA 0x2d2a020
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct ChooseReligion {
    // Linux XP2 RVA 0x2d2a220
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct ChooseTech {
    // Linux XP2 RVA 0x2d2a400
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct ClaimGreatPerson {
    // Linux XP2 RVA 0x2d2a910
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct ConsiderGovernmentChange {
    // Linux XP2 RVA 0x2d2b660
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct ConsiderRazeCity {
    // Linux XP2 RVA 0x2d2b880
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct CommandUnits {
    // Linux XP2 RVA 0x2d2ab40
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct CityRangeAttack {
    // Linux XP2 RVA 0x2d2a5d0
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct FillCivicSlot {
    // Linux XP2 RVA 0x2d2ca50
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct GiveInfluenceToken {
    // Linux XP2 RVA 0x2d2cde0
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct PromoteUnit {
    // Linux XP2 RVA 0x2d31ca0
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct DiplomacySession {
    // Linux XP2 RVA 0x2d2c480
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct PlayerDefeated {
    // Linux XP2 RVA 0x2d31570
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct ReciprocalPlayer {
    // Linux XP2 RVA 0x2d31fc0
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct BoostCivic {
    // Linux XP2 RVA 0x2d29150
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct BoostTech {
    // Linux XP2 RVA 0x2d292f0
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct CivicDiscovered {
    // Linux XP2 RVA 0x2d2a760
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct TechDiscovered {
    // Linux XP2 RVA 0x2d32150
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct PrideMomentRecorded {
    // Linux XP2 RVA 0x2d31700
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct GovernorAppointment {
    // Linux XP2 RVA 0x2d2cfa0
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct GovernorOpportunity {
    // Linux XP2 RVA 0x2d2d310
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct GovernorPromotionNotification {
    // Linux XP2 RVA 0x2d2d4d0
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct GovernorIdleNotification {
    // Linux XP2 RVA 0x2d2d150
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct ConsiderDisloyalCity {
    // Linux XP2 RVA 0x2d2b470
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct AcknowledgeEmergency {
    // Linux XP2 RVA 0x2d28f00
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct EmergencyHappenings {
    // Linux XP2 RVA 0x2d2c840
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct DedicationQuest {
    // Linux XP2 RVA 0x2d2ba60
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
}
}

namespace GameCore::Reporting::Notification {

struct ForeignCityBecameFreeCity {
    // Linux XP2 RVA 0x2d2cc20
    static void Unregister(PoolType& pool) { pool.Clear(); }

public:
    // XP2 declaration 0x2d2cb20
    static void Construct();
    // XP2 declaration 0x2d2cbd0
    static void Register();
    // XP2 declaration 0x2d2cc00
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2ccb0
    void Destruct();
};

} // namespace GameCore::Reporting::Notification

namespace Simulation {

namespace NotificationPools {
struct ConsiderCongress {
    // Linux XP2 RVA 0x2d2b240
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct CongressInSession {
    // Linux XP2 RVA 0x2d2ae10
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
struct CongressResults {
    // Linux XP2 RVA 0x2d2afc0
    static void Unregister(GameCore::Reporting::Notification::PoolType& pool) { pool.Clear(); }
};
}  // namespace NotificationPools

}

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

namespace Simulation {

// Resolved notification definition. Preserve registration order for automatic updates.
struct AutoDecision {
    DecisionType kind;
    std::uint32_t severity;
    bool auto_activate;
    bool force_offline_activation = false;
    bool auto_notify = true;
    bool expires_this_turn = false, expires_next_turn = false;
    std::uint32_t group = 0xb6fa1284;
    std::optional<std::string> message{}, summary{};
};

struct NotificationUpdate {
    std::span<const AutoDecision> automatic{};
    bool configured_human = false;
    bool turn_active = false;
    bool network = false;
    bool play_by_cloud = false;
    std::int32_t local_player = -1;
    bool game_uninitializing = false;
    // Optional override of the manager's virtual Create call.
    std::function<std::optional<GameCore::Reporting::Notification::Instance>(const AutoDecision&, const PlayerDecisions&)> create{};
};

}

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
    Manager() { Initialize(); }
    bool Register(Simulation::DecisionType, Creator);
    void Initialize() override { Initialize(true); }
    void Initialize(bool has_game);
    void Uninitialize() override;
    // Linux XP2 RVA 0x2d2ef40
    [[nodiscard]] bool IsInitialized() const { return initialized; }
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
