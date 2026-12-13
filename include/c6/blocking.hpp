#pragma once

#include "c6/geometry.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <functional>
#include <list>
#include <optional>
#include <map>
#include <memory>
#include <span>
#include <vector>
#include <variant>

namespace c6 {

namespace policies {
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
namespace city_command_requests { struct Definitions; }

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
    const policies::PlayerPolicies& state;
    const policies::Context& context;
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

    const city_command_requests::Definitions* command_definitions = nullptr;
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

struct NotificationTarget {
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
    bool operator==(const NotificationTarget& rhs) const {
        return owner == rhs.owner && id == rhs.id && type == rhs.type;
    }
    // Linux XP2 RVA 0x1fe2480
    bool operator!=(const NotificationTarget& rhs) const {
        return owner != rhs.owner || id != rhs.id || type != rhs.type;
    }
    // Linux XP2 RVA 0x2166b20
    [[nodiscard]] std::int32_t GetType() const noexcept { return type; }
    // Linux XP2 RVA 0x1fe5c30
    [[nodiscard]] std::uint64_t GetBits() const noexcept {
        return (std::uint64_t{id} << 32) | (std::uint32_t{static_cast<std::uint16_t>(type)} << 16)
            | static_cast<std::uint16_t>(owner);
    }
};

struct Notification;
struct NotificationManager;
struct NotificationPool;
struct AutoDecision;
struct NotificationRequest;

struct PromoteUnit {
    NotificationTarget target{-1, 0, UINT32_MAX};
    std::vector<NotificationTarget> units{};
    [[nodiscard]] const NotificationTarget& GetTarget() const noexcept;
    void SetTarget(const NotificationTarget&) noexcept;
    bool operator==(const PromoteUnit&) const = default;
    void AddPromotableUnit(NotificationTarget unit);
    static Notification Create(const std::shared_ptr<NotificationPool>&, const AutoDecision&,
                               const PlayerDecisions&, const NotificationRequest&);
    static bool Register(NotificationManager&);
};

enum class DecisionType : std::uint32_t {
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
struct DiplomacyNotification;

// Input after variant conversion. Nested coordinates require a valid pair,
// while a directly typed PlotCoord is assigned even if invalid.
struct NotificationParameters {
    struct Coordinates {
        std::optional<std::int32_t> x{}, y{};
    };
    std::variant<std::monostate, Coordinates, PlotCoord, std::int32_t> location{};
    std::optional<NotificationTarget> target{};
    std::optional<bool> auto_activate{}, bypass_severity{};
    std::optional<std::uint32_t> group{}, severity{};
    bool check_expiry_on_add = false;
    std::optional<std::int32_t> expire_delta{};
    bool expires_this_turn = false, expires_next_turn = false;
    bool can_user_dismiss = true, allow_duplicates = false;
    std::optional<std::int32_t> duplicate_key{};
    std::int32_t defeated_player = -1;
    bool request_defeat_session = false;
};

struct NotificationRequest {
    bool automatic = true;
    NotificationParameters parameters{};
    const Map* map = nullptr;
};

struct Notification {
    std::uint32_t type = 0;
    std::uint32_t severity = 0;
    PlotCoord location = PlotCoord::Default();
    NotificationTarget target{-1, 0, UINT32_MAX};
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
    std::uint32_t id = UINT32_MAX;

    std::int16_t owner = -1, component_type = 0x26;
    std::uint32_t group = 0xb6fa1284;
    bool automatic = false;
    bool base_only = false;

    std::shared_ptr<NotificationPool> pool{};
    const DiplomacyNotification* diplomacy = nullptr;
    std::optional<PromoteUnit> promotion{};
    std::int32_t defeated_player = -1;
    bool request_defeat_session = false, defeat_expired = false;

    [[nodiscard]] bool IsTargetValid() const;
    [[nodiscard]] bool BaseExpired(const PlayerDecisions&) const;
    void ActivateDefeat(std::int32_t player, NotificationEffects&);

    static Notification Create(const std::shared_ptr<NotificationPool>&, const AutoDecision&,
                               const PlayerDecisions&, bool base, const NotificationRequest& = {});
    void Release();
    void OnAdd();
    void ExpireIfSupersededBy(const Notification& incoming);
    [[nodiscard]] static Notification Construct(std::uint32_t type);
    [[nodiscard]] static std::uint32_t GetSeverityTypeFromHash(std::uint32_t hash);
    void Initialize(std::uint32_t hash, const PlayerDecisions& player, bool is_automatic,
                    const AutoDecision* definition, const NotificationParameters& parameters = {},
                    const Map* map = nullptr);
    // Linux XP2 RVA 0x2722e10
    [[nodiscard]] NotificationTarget GetID() const { return {owner, component_type, id}; }
    // Linux XP2 RVA 0x2d2dd00
    void SetPlayerID(std::int32_t player) { owner = static_cast<std::int16_t>(player); }
    void SetID(std::int32_t player, std::uint32_t number);
    // Linux XP2 RVA 0x2d2e410
    void SetAddedTurn(const PlayerDecisions& player) { added_turn = player.turn; }
    // Linux XP2 RVA 0x2722dd0
    [[nodiscard]] bool IsDismissed() const { return dismissed; }
    void Activate(std::int32_t player, bool flag, NotificationEffects& effects);
    void Dismiss(std::int32_t player, NotificationEffects& effects);

    // Apply the subclass overrides to a fresh, definition-initialized record.
    void InitializeDecision(DecisionType kind, const PlayerDecisions& player);
    // Linux XP2 RVA 0x2cd05c0
    [[nodiscard]] std::uint32_t GetSeverity() const { return severity; }
    // Linux XP2 RVA 0x2d313c0
    [[nodiscard]] bool HasBeenActivated() const { return activated; }
    // Linux XP2 RVA 0x2ab70e0
    [[nodiscard]] bool IsLocked() const { return locks > 0; }
    std::int32_t GetLock() const;
    std::int32_t ReleaseLock() const;
    [[nodiscard]] bool IsAutoActivate(bool network) const;
    [[nodiscard]] bool IsExpired(const PlayerDecisions& player) const;
    [[nodiscard]] bool IsValidForPhase(const PlayerDecisions& player) const;
    [[nodiscard]] bool IsNeeded(const PlayerDecisions& player) const;
    [[nodiscard]] bool IsDuplicate(const Notification& existing) const;
    [[nodiscard]] std::int32_t GetEndTurnBlocking(const PlayerDecisions& player) const;
    bool operator==(const Notification&) const = default;
};

struct CityRangeAttackNotice {
    static void Initialize(Notification&);
    static bool IsExpired(const PlayerDecisions&);
    static bool IsValidForPhase(const PlayerDecisions&);
};

struct ConsiderGovernmentChange {
    static void Initialize(Notification&);
    static bool IsExpired(const PlayerDecisions&);
    static bool IsValidForPhase(const PlayerDecisions&);
};

struct FillCivicSlot {
    static void Initialize(Notification& record);
    [[nodiscard]] static bool IsExpired(const PlayerDecisions& player);
    [[nodiscard]] static bool IsValidForPhase(const PlayerDecisions& player);
};

class NotificationEffects {
public:
    virtual ~NotificationEffects() = default;
    // Request a session with the current local player. Only used by PlayerDefeated.
    virtual void RequestSession(std::int32_t from, std::uint32_t statement);
    virtual void Added(std::int32_t player, const Notification& record) = 0;
    virtual void Activated(std::int32_t player, const Notification& record, bool activation_flag) = 0;
    virtual void Dismissed(std::int32_t player, const Notification& record) = 0;
    virtual void LocalBlockingChanged(std::int32_t previous, std::int32_t current) = 0;
};

namespace diplomacy { struct Notice; struct Manager; struct Fields; struct Statement; }
namespace messages { class Manager; }
namespace deals { struct Context; }

// Borrow the caller's statement and its existing per-owner notice metadata.
// Keep these bindings live until the corresponding list occurrence is removed.
struct DiplomacyNotification {
    diplomacy::Manager& game;
    diplomacy::Notice& notice;
    const diplomacy::Fields& fields;
    messages::Manager& queue;
    deals::Context& deals;
    // Return the war change turn only if the recipient is at war with the sender.
    std::function<std::optional<std::int32_t>(std::int32_t, std::int32_t)> war_changed_turn;
    bool paused = false;

    static bool IsStatementTypeInGroup(std::uint32_t type, std::uint32_t group);
    static bool HasDealItems(const diplomacy::Statement&);
    [[nodiscard]] std::uint32_t GetStatementType() const;
    void Initialize(Notification&) const;
    void OnNotificationAdded(const Notification*) const;
    void RemoveOlderPendingNotificationsForAction(std::uint32_t action, std::int32_t from,
                                                  std::int32_t to, NotificationTarget except) const;
    void ExpireIfSupersededBy(const Notification& self, const Notification& incoming) const;
    [[nodiscard]] bool IsExpired(const Notification&) const;
    [[nodiscard]] bool IsNeeded() const;
};

struct NotificationPool {
    std::vector<Notification> available;
};

struct PlayerNotifications {
    std::uint32_t next_id = 0;
    std::list<Notification> records;
    std::int32_t owner = -1;
    void Initialize(std::int32_t player);
    void Uninitialize();
    [[nodiscard]] Notification* Find(std::uint32_t id);
    [[nodiscard]] const Notification* Find(std::uint32_t id) const;
    [[nodiscard]] const Notification* FindType(std::uint32_t type) const;
    [[nodiscard]] const Notification* FindEndTurnBlocking(std::int32_t state,
                                                          const PlayerDecisions& player) const;
    [[nodiscard]] bool HasEndTurnBlocking(std::int32_t state, const PlayerDecisions& player) const;
    [[nodiscard]] std::int32_t GetEndTurnBlocking(const PlayerDecisions& player) const;
    [[nodiscard]] bool IsRedundant(const Notification& candidate, const PlayerDecisions& player) const;
    [[nodiscard]] Notification* FindAutoActivate(std::int32_t minimum_severity, bool network);
    // Linux XP2 RVA 0x2d30ec0
    [[nodiscard]] static Notification* FindAutoActivate(auto&& entries, std::int32_t minimum_severity,
                                                        bool network) {
        Notification* first = nullptr;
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
    NotificationTarget Add(Notification record, const PlayerDecisions& player, NotificationEffects& effects);
    void ExpireAllSupersededBy(const Notification& incoming);
    bool Activate(std::int32_t player, std::uint32_t id, bool activation_flag, NotificationEffects& effects);
    bool Dismiss(std::int32_t player, std::uint32_t id, NotificationEffects& effects);
    void DismissExpired(const PlayerDecisions& player, NotificationEffects& effects);
    void Cleanup();
    bool operator==(const PlayerNotifications&) const = default;
};

// Resolved notification definition. Preserve registration order for automatic updates.
struct AutoDecision {
    DecisionType kind;
    std::uint32_t severity;
    bool auto_activate;
    bool force_offline_activation = false;
    bool auto_notify = true;
    bool expires_this_turn = false, expires_next_turn = false;
    std::uint32_t group = 0xb6fa1284;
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
    std::function<std::optional<Notification>(const AutoDecision&, const PlayerDecisions&)> create{};
};

struct NotificationManager {
    std::array<PlayerNotifications, 64> players{};

    using Creator = std::function<std::optional<Notification>(
        const AutoDecision&, const PlayerDecisions&, const NotificationRequest&)>;
    std::map<DecisionType, Creator> creators;
    std::shared_ptr<NotificationPool> base_pool;
    bool initialized = false;
    bool game_attached = false;

    // Local convenience for existing turn bindings.
    NotificationManager() { Initialize(); }
    bool Register(DecisionType, Creator);
    void Initialize(bool has_game = true);
    void Uninitialize();
    // Linux XP2 RVA 0x2d2ef40
    [[nodiscard]] bool IsInitialized() const { return initialized; }
    [[nodiscard]] bool AcceptsNotifications(const NotificationUpdate&) const;
    [[nodiscard]] PlayerNotifications& EditPlayerNotifications(std::int32_t player);
    [[nodiscard]] const PlayerNotifications& GetPlayerNotifications(std::int32_t player) const;
    [[nodiscard]] std::optional<Notification> Create(const AutoDecision&, const PlayerDecisions&,
                                                     const NotificationUpdate&,
                                                     const NotificationRequest& = {}) const;
    NotificationTarget Send(std::optional<Notification>, bool has_definition, const PlayerDecisions&,
                            const NotificationUpdate&, NotificationEffects&);
    void SendAutoNotify(const PlayerDecisions&, const NotificationUpdate&, NotificationEffects&);
    void ProcessAutoActivate(std::int32_t player, const NotificationUpdate&, NotificationEffects&);
    void DismissExpired(const PlayerDecisions&, NotificationEffects&);
    void Cleanup(std::int32_t player);

    [[nodiscard]] const Notification* Find(NotificationTarget target) const;
    bool Activate(NotificationTarget target, NotificationEffects& effects);
    bool Dismiss(NotificationTarget target, NotificationEffects& effects);
    [[nodiscard]] const Notification* FindType(std::uint32_t type, std::int32_t player) const;
    [[nodiscard]] Notification* FindType(std::uint32_t type, std::int32_t player);
    [[nodiscard]] const Notification* FindEndTurnBlocking(std::int32_t state,
                                                          const PlayerDecisions& player) const;
    [[nodiscard]] bool HasEndTurnBlocking(std::int32_t state, const PlayerDecisions& player) const;
    [[nodiscard]] std::int32_t GetEndTurnBlocking(const PlayerDecisions& player) const;

    void Update(const PlayerDecisions& player, const NotificationUpdate& update,
                NotificationEffects& effects);
    // Pass the scheduler's blocking_state by reference so the local event
    // observes the new state. Return it for TurnEffects::EndTurnBlockingState.
    static void SetEndTurnBlockingState(std::int32_t& state, std::int32_t next, bool local,
                                        NotificationEffects& effects);
    std::int32_t UpdateEndTurnBlockingState(std::int32_t& state, bool refresh,
                                            const PlayerDecisions& player,
                                            const NotificationUpdate& update,
                                            NotificationEffects& effects);
};

} // namespace c6
