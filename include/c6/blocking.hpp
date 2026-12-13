#pragma once

#include "c6/geometry.hpp"
#include "c6/game_components.hpp"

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

namespace c6::initialization { struct Initializer; }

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

#if 0 // XP2 scaffold
// GameCore::Player::ComponentID
public:
    // XP2 declaration 0x1fe21f0
    NotificationTarget();
    // XP2 declaration 0x1fe4710
    NotificationTarget(GameCore::PlayerTypes playerID, uint objectID, c6::NotificationTarget::Type eType);
    // XP2 declaration 0x1ff8e80
    NotificationTarget(const GameCore::Player::ComponentID & rhs);
    // XP2 declaration 0x2697520
    NotificationTarget(const GameCore::Player::ComponentID * prhs);
    // XP2 declaration 0x1fd0e20
    NotificationTarget(uint64 newBits);
    // No separate body
    GameCore::Player::ComponentID & operator=(const GameCore::Player::ComponentID *);
    // XP2 declaration 0x1fcd6d0
    GameCore::Player::ComponentID & operator=(const GameCore::Player::ComponentID & rhs);
    // No separate body
    void Set(uint64);
    // XP2 declaration 0x2d56260
    AutoVariableString toString() const;
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::PromoteUnit
// Native base: public GameCore::Reporting::Notification::Instance
// Native 0x1a0: Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1, 0> > m_aPromotableUnits;
public:
    // XP2 declaration 0x2d31df0
    // XP2 declaration 0x2d31e20
    virtual ~PromoteUnit();  // virtual slot 0
    // XP2 declaration 0x2d317b0
    PromoteUnit();
#endif // XP2 scaffold
};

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
    std::map<std::uint32_t, std::int32_t> integers{};
    std::optional<std::string> message{}, summary{};
    void SetInteger(std::uint32_t key, std::int32_t value);
};

struct NotificationRequest {
    bool automatic = true;
    NotificationParameters parameters{};
    const Map* map = nullptr;
};

struct Notification {
    [[nodiscard]] const PlotCoord& GetLocation() const;
    [[nodiscard]] const std::map<std::uint32_t, std::int32_t>& GetParameters() const;
    [[nodiscard]] std::int32_t GetAddedTurn() const;
    [[nodiscard]] std::int32_t GetCount() const;
    [[nodiscard]] std::int32_t GetPlayerID() const;
    [[nodiscard]] const initialization::Player* GetPlayer(const initialization::Initializer&) const;
    Notification& Assign(const Notification&);
    static void UnregisterDefault(NotificationPool&);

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
    bool blocks_turn_advancement = false, expired = false;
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

    std::string message{}, summary{};
    std::map<std::uint32_t, std::int32_t> integers{};
    using DuplicateCheck = bool (*)(const Notification&, const Notification&);
    DuplicateCheck duplicate_check = nullptr;
    [[nodiscard]] std::int32_t Integer(std::uint32_t key) const;
    [[nodiscard]] bool BaseDuplicate(const Notification&) const;
    void SetMessage(const std::string&);
    void SetSummary(const std::string&);
    void SetLocation(PlotCoord);
    void InitializeText(const AutoDecision* definition);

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

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseCityProduction
public:
    // XP2 declaration 0x2d29960
    virtual ~Notification();  // virtual slot 0
    // XP2 declaration 0x2d298a0
    static void Register();
protected:
    // XP2 declaration 0x2d29880
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseCivic
public:
    // XP2 declaration 0x2d29bd0
    virtual ~Notification();  // virtual slot 0
    // XP2 declaration 0x2d29a70
    static void Register();
protected:
    // XP2 declaration 0x2d29a50
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseTech
public:
    // XP2 declaration 0x2d2a490
    virtual ~Notification();  // virtual slot 0
    // XP2 declaration 0x2d2a3d0
    static void Register();
protected:
    // XP2 declaration 0x2d2a3b0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CommandUnits
public:
    // XP2 declaration 0x2d2abd0
    virtual ~Notification();  // virtual slot 0
    // XP2 declaration 0x2d2ab10
    static void Register();
protected:
    // XP2 declaration 0x2d2aaf0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ConsiderRazeCity
public:
    // XP2 declaration 0x2d2b910
    virtual ~Notification();  // virtual slot 0
    // XP2 declaration 0x2d2b710
    Notification();
    // XP2 declaration 0x2d2b850
    static void Register();
protected:
    // XP2 declaration 0x2d2b830
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::Instance
public:
    // XP2 declaration 0x2d2d780
    // XP2 declaration 0x2d2d7c0
    virtual ~Notification();  // virtual slot 0
    // XP2 declaration 0x2722dc0
    GameCore::Notifications::Types GetType() const;
    // XP2 declaration 0x2cd04f0
    GameCore::Notifications::Group::Types GetGroup() const;
    // XP2 declaration 0x2cd0640
    bool IsAutoNotify() const;
    // XP2 declaration 0x2d2e500
    bool IsVisibleInUI() const;
    // XP2 declaration 0x2d2e550
    bool IsIconDisplayable() const;
    // XP2 declaration 0x2cd0310
    Localization::String & GetMessageA() const;
    // XP2 declaration 0x2cd0320
    Localization::String & GetSummary() const;
    // No separate body
    int GetLockCount() const;
    // XP2 declaration 0x2cd0650
    bool IsLocationValid() const;
    // XP2 declaration 0x2cd0490
    int GetExpireTurn() const;
    // XP2 declaration 0x2d2df60
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 13
    // XP2 declaration 0x2d2e0b0
    virtual bool Write(Serialization::OStream & writeTo) const;  // virtual slot 14
    // XP2 declaration 0x2d2e4a0
    void SetPool(GameCore::Reporting::Notification::PoolType * pkPool);
    // XP2 declaration 0x2d2e650
    static void RegisterDefault();
protected:
    // XP2 declaration 0x2d2e630
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2e430
    void SetAddedTurn(int iTurn);
    // XP2 declaration 0x2d2e440
    void SetExpireTurnDelta(int iTurnDelta);
#endif // XP2 scaffold
};

struct CityRangeAttackNotice {
    static void Initialize(Notification&);
    static bool IsExpired(const PlayerDecisions&);
    static bool IsValidForPhase(const PlayerDecisions&);

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CityRangeAttack
public:
    // XP2 declaration 0x2d2a660
    virtual ~CityRangeAttackNotice();  // virtual slot 0
    // XP2 declaration 0x2d2a4b0
    CityRangeAttackNotice();
    // XP2 declaration 0x2d2a5a0
    static void Register();
protected:
    // XP2 declaration 0x2d2a580
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
private:
    // No separate body
    GameCore::Player::Processor::UnitCounts GetUnitCounts() const;
#endif // XP2 scaffold
};

struct ConsiderGovernmentChange {
    static void Initialize(Notification&);
    static bool IsExpired(const PlayerDecisions&);
    static bool IsValidForPhase(const PlayerDecisions&);

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ConsiderGovernmentChange
public:
    // XP2 declaration 0x2d2b6f0
    virtual ~ConsiderGovernmentChange();  // virtual slot 0
    // XP2 declaration 0x2d2b520
    ConsiderGovernmentChange();
    // XP2 declaration 0x2d2b630
    static void Register();
protected:
    // XP2 declaration 0x2d2b610
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
#endif // XP2 scaffold
};

struct FillCivicSlot {
    static void Initialize(Notification& record);
    [[nodiscard]] static bool IsExpired(const PlayerDecisions& player);
    [[nodiscard]] static bool IsValidForPhase(const PlayerDecisions& player);

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::FillCivicSlot
public:
    // XP2 declaration 0x2d2cb00
    virtual ~FillCivicSlot();  // virtual slot 0
    // XP2 declaration 0x2d2c8f0
    FillCivicSlot();
    // XP2 declaration 0x2d2ca20
    static void Register();
protected:
    // XP2 declaration 0x2d2ca00
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::DiplomacySession
// Native base: public GameCore::Reporting::Notification::Instance
public:
    // XP2 declaration 0x2d2c5a0
    virtual ~DiplomacyNotification();  // virtual slot 0
    // XP2 declaration 0x2d2bb10
    DiplomacyNotification();
    // XP2 declaration 0x2d2c0f0
    GameCore::Diplomacy::Action::Types::Type GetActionType() const;
    // XP2 declaration 0x2d2c450
    static void Register();
protected:
    // XP2 declaration 0x2d2c160
    GameCore::Diplomacy::SessionID GetSessionID() const;
    // XP2 declaration 0x2d2c430
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
#endif // XP2 scaffold
};

struct NotificationPool {
    void Clear();
    std::vector<Notification> available;
};

namespace notification_pools {
struct ChooseArtifactPlayer {
    // Linux XP2 RVA 0x2d29530
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ChooseBelief {
    // Linux XP2 RVA 0x2d296f0
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ChooseCivic {
    // Linux XP2 RVA 0x2d29aa0
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ChooseDragnetPriority {
    // Linux XP2 RVA 0x2d29cd0
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ChooseEscapeRoute {
    // Linux XP2 RVA 0x2d29e70
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ChooseCityProduction {
    // Linux XP2 RVA 0x2d298d0
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ChoosePantheon {
    // Linux XP2 RVA 0x2d2a020
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ChooseReligion {
    // Linux XP2 RVA 0x2d2a220
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ChooseTech {
    // Linux XP2 RVA 0x2d2a400
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ClaimGreatPerson {
    // Linux XP2 RVA 0x2d2a910
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ConsiderGovernmentChange {
    // Linux XP2 RVA 0x2d2b660
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ConsiderRazeCity {
    // Linux XP2 RVA 0x2d2b880
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct CommandUnits {
    // Linux XP2 RVA 0x2d2ab40
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct CityRangeAttack {
    // Linux XP2 RVA 0x2d2a5d0
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct FillCivicSlot {
    // Linux XP2 RVA 0x2d2ca50
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct GiveInfluenceToken {
    // Linux XP2 RVA 0x2d2cde0
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct PromoteUnit {
    // Linux XP2 RVA 0x2d31ca0
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct DiplomacySession {
    // Linux XP2 RVA 0x2d2c480
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct PlayerDefeated {
    // Linux XP2 RVA 0x2d31570
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ReciprocalPlayer {
    // Linux XP2 RVA 0x2d31fc0
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct BoostCivic {
    // Linux XP2 RVA 0x2d29150
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct BoostTech {
    // Linux XP2 RVA 0x2d292f0
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct CivicDiscovered {
    // Linux XP2 RVA 0x2d2a760
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct TechDiscovered {
    // Linux XP2 RVA 0x2d32150
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct PrideMomentRecorded {
    // Linux XP2 RVA 0x2d31700
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct GovernorAppointment {
    // Linux XP2 RVA 0x2d2cfa0
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct GovernorOpportunity {
    // Linux XP2 RVA 0x2d2d310
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct GovernorPromotionNotification {
    // Linux XP2 RVA 0x2d2d4d0
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct GovernorIdleNotification {
    // Linux XP2 RVA 0x2d2d150
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ConsiderDisloyalCity {
    // Linux XP2 RVA 0x2d2b470
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct AcknowledgeEmergency {
    // Linux XP2 RVA 0x2d28f00
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct EmergencyHappenings {
    // Linux XP2 RVA 0x2d2c840
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct DedicationQuest {
    // Linux XP2 RVA 0x2d2ba60
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ForeignCityBecameFreeCity {
    // Linux XP2 RVA 0x2d2cc20
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct ConsiderCongress {
    // Linux XP2 RVA 0x2d2b240
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct CongressInSession {
    // Linux XP2 RVA 0x2d2ae10
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
struct CongressResults {
    // Linux XP2 RVA 0x2d2afc0
    static void Unregister(NotificationPool& pool) { pool.Clear(); }
};
}  // namespace notification_pools

struct PlayerNotifications {
    [[nodiscard]] const std::list<Notification>& GetList() const;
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

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::PlayerNotifications
public:
    // XP2 declaration 0x2d2fa80
    PlayerNotifications();
    // XP2 declaration 0x2d2fe90
    ~PlayerNotifications();
private:
    // XP2 declaration 0x2d312b0
    void RestoreVisualState();
#endif // XP2 scaffold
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
    std::function<std::optional<Notification>(const AutoDecision&, const PlayerDecisions&)> create{};
};

struct NotificationManager : components::Component {
    using components::Component::Update;
    static const NotificationManager* Get(const components::Game&);
    static NotificationManager* Edit(components::Game&);
    static void RegisterComponent(components::Game&, const char*, components::Factory);
    static std::unique_ptr<NotificationManager> CreateComponent();
    void UnregisterNotifications();
    void UnregisterXP2Notifications();
    std::map<DecisionType, std::shared_ptr<NotificationPool>> pools;
    NotificationTarget Send(const Notification&, std::span<const AutoDecision>,
                            const PlayerDecisions&, const NotificationUpdate&, NotificationEffects&);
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
    void Initialize() override { Initialize(true); }
    void Initialize(bool has_game);
    void Uninitialize() override;
    // Linux XP2 RVA 0x2d2ef40
    [[nodiscard]] bool IsInitialized() const { return initialized; }
    [[nodiscard]] bool AcceptsNotifications(const NotificationUpdate&) const;
    [[nodiscard]] PlayerNotifications& EditPlayerNotifications(std::int32_t player);
    [[nodiscard]] const PlayerNotifications& GetPlayerNotifications(std::int32_t player) const;
    [[nodiscard]] std::optional<Notification> Create(const AutoDecision&, const PlayerDecisions&,
                                                     const NotificationUpdate&,
                                                     const NotificationRequest& = {}) const;
    [[nodiscard]] static PlayerNotifications CreatePlayerNotification();
    NotificationTarget Send(DecisionType type, std::uint32_t subtype, std::span<const AutoDecision> definitions,
                            const PlayerDecisions&, const NotificationUpdate&, NotificationEffects&);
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

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::Manager
public:
    // XP2 declaration 0x2d2ed70
    NotificationManager();
    // XP2 declaration 0x2d2edb0
    // XP2 declaration 0x2d2ede0
    virtual ~NotificationManager();  // virtual slot 0
    // XP2 declaration 0x2d2ef30
    virtual void Reset();  // virtual slot 4
    // XP2 declaration 0x2d2f650
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);  // virtual slot 7
    // XP2 declaration 0x2d2ef60
    virtual void RegisterNotifications();  // virtual slot 11
    // XP2 declaration 0x2d2f690
    virtual void RestoreVisualState(GameCore::PlayerTypes ePlayer);  // virtual slot 28
    // XP2 declaration 0x2d2f820
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 29
    // XP2 declaration 0x2d2f890
    virtual bool Write(Serialization::OStream & writeTo);  // virtual slot 30
protected:
    // XP2 declaration 0x2d2f900
    virtual void RegisterParameters();  // virtual slot 31
#endif // XP2 scaffold
};

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Player::ComponentID::(anonymous union in GameCore_PlayerComponentID.h:26)
namespace GameCore::Player {
union ComponentID::(anonymous union in GameCore_PlayerComponentID.h:26) {
public:
    GameCore::Player::ComponentID::union ::structure  /* anonymous */;  // offset 0x0
    struct (anonymous struct in GameCore_PlayerComponentID.h:28);
    uint64 m_bits;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::ComponentID::(anonymous union in GameCore_PlayerComponentID.h:26)::(anonymous struct in GameCore_PlayerComponentID.h:28)
namespace GameCore::Player {
struct ComponentID::(anonymous union in GameCore_PlayerComponentID.h:26)::(anonymous struct in GameCore_PlayerComponentID.h:28) {
public:
    int16 m_eOwner;  // offset 0x0
    int16 m_eType;  // offset 0x2
    GameCore::Player::ComponentID::IDType m_nID;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::AcknowledgeEmergency
namespace GameCore::Reporting::Notification {
class AcknowledgeEmergency : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d28fc0
    virtual ~AcknowledgeEmergency();  // virtual slot 0
    // XP2 declaration 0x2d28e10
    AcknowledgeEmergency();
    // XP2 declaration 0x2d28ed0
    static void Register();
protected:
    // XP2 declaration 0x2d28eb0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseArtifactPlayer
namespace GameCore::Reporting::Notification {
class ChooseArtifactPlayer : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d295c0
    virtual ~ChooseArtifactPlayer();  // virtual slot 0
    // XP2 declaration 0x2d293a0
    ChooseArtifactPlayer();
    // XP2 declaration 0x2d29500
    static void Register();
protected:
    // XP2 declaration 0x2d294e0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseBelief
namespace GameCore::Reporting::Notification {
class ChooseBelief : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d29780
    virtual ~ChooseBelief();  // virtual slot 0
    // XP2 declaration 0x2d295e0
    ChooseBelief();
    // XP2 declaration 0x2d296c0
    static void Register();
protected:
    // XP2 declaration 0x2d296a0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseDragnetPriority
namespace GameCore::Reporting::Notification {
class ChooseDragnetPriority : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d29d60
    virtual ~ChooseDragnetPriority();  // virtual slot 0
    // XP2 declaration 0x2d29bf0
    ChooseDragnetPriority();
    // XP2 declaration 0x2d29ca0
    static void Register();
protected:
    // XP2 declaration 0x2d29c80
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseEscapeRoute
namespace GameCore::Reporting::Notification {
class ChooseEscapeRoute : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d29f00
    virtual ~ChooseEscapeRoute();  // virtual slot 0
    // XP2 declaration 0x2d29d80
    ChooseEscapeRoute();
    // XP2 declaration 0x2d29e40
    static void Register();
protected:
    // XP2 declaration 0x2d29e20
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChoosePantheon
namespace GameCore::Reporting::Notification {
class ChoosePantheon : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2a0b0
    virtual ~ChoosePantheon();  // virtual slot 0
    // XP2 declaration 0x2d29f20
    ChoosePantheon();
    // XP2 declaration 0x2d29ff0
    static void Register();
protected:
    // XP2 declaration 0x2d29fd0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ChooseReligion
namespace GameCore::Reporting::Notification {
class ChooseReligion : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2a2b0
    virtual ~ChooseReligion();  // virtual slot 0
    // XP2 declaration 0x2d2a0d0
    ChooseReligion();
    // XP2 declaration 0x2d2a1f0
    static void Register();
protected:
    // XP2 declaration 0x2d2a1d0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ClaimGreatPerson
namespace GameCore::Reporting::Notification {
class ClaimGreatPerson : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2a9a0
    virtual ~ClaimGreatPerson();  // virtual slot 0
    // XP2 declaration 0x2d2a810
    ClaimGreatPerson();
    // XP2 declaration 0x2d2a8e0
    static void Register();
protected:
    // XP2 declaration 0x2d2a8c0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CongressInSession
namespace GameCore::Reporting::Notification {
class CongressInSession : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2af30
    virtual ~CongressInSession();  // virtual slot 0
    // XP2 declaration 0x2d2ada0
    CongressInSession();
    // XP2 declaration 0x2d2ade0
    static void Register();
protected:
    // XP2 declaration 0x2d2adc0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CongressResults
namespace GameCore::Reporting::Notification {
class CongressResults : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2b090
    virtual ~CongressResults();  // virtual slot 0
    // XP2 declaration 0x2d2af50
    CongressResults();
    // XP2 declaration 0x2d2af90
    static void Register();
protected:
    // XP2 declaration 0x2d2af70
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ConsiderCongress
namespace GameCore::Reporting::Notification {
class ConsiderCongress : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2b2e0
    virtual ~ConsiderCongress();  // virtual slot 0
    // XP2 declaration 0x2d2b0b0
    ConsiderCongress();
    // XP2 declaration 0x2d2b210
    static void Register();
protected:
    // XP2 declaration 0x2d2b1f0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::ConsiderDisloyalCity
namespace GameCore::Reporting::Notification {
class ConsiderDisloyalCity : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2b500
    virtual ~ConsiderDisloyalCity();  // virtual slot 0
    // XP2 declaration 0x2d2b300
    ConsiderDisloyalCity();
    // XP2 declaration 0x2d2b440
    static void Register();
protected:
    // XP2 declaration 0x2d2b420
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GiveInfluenceToken
namespace GameCore::Reporting::Notification {
class GiveInfluenceToken : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2ce70
    virtual ~GiveInfluenceToken();  // virtual slot 0
    // XP2 declaration 0x2d2ccd0
    GiveInfluenceToken();
    // XP2 declaration 0x2d2cdb0
    static void Register();
protected:
    // XP2 declaration 0x2d2cd90
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GovernorAppointment
namespace GameCore::Reporting::Notification {
class GovernorAppointment : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2d030
    virtual ~GovernorAppointment();  // virtual slot 0
    // XP2 declaration 0x2d2ce90
    GovernorAppointment();
    // XP2 declaration 0x2d2cf70
    static void Register();
protected:
    // XP2 declaration 0x2d2cf50
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GovernorIdleNotification
namespace GameCore::Reporting::Notification {
class GovernorIdleNotification : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2d1e0
    virtual ~GovernorIdleNotification();  // virtual slot 0
    // XP2 declaration 0x2d2d050
    GovernorIdleNotification();
    // XP2 declaration 0x2d2d120
    static void Register();
protected:
    // XP2 declaration 0x2d2d100
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GovernorOpportunity
namespace GameCore::Reporting::Notification {
class GovernorOpportunity : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2d3a0
    virtual ~GovernorOpportunity();  // virtual slot 0
    // XP2 declaration 0x2d2d200
    GovernorOpportunity();
    // XP2 declaration 0x2d2d2e0
    static void Register();
protected:
    // XP2 declaration 0x2d2d2c0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::GovernorPromotionNotification
namespace GameCore::Reporting::Notification {
class GovernorPromotionNotification : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2d560
    virtual ~GovernorPromotionNotification();  // virtual slot 0
    // XP2 declaration 0x2d2d3c0
    GovernorPromotionNotification();
    // XP2 declaration 0x2d2d4a0
    static void Register();
protected:
    // XP2 declaration 0x2d2d480
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::PlayerDefeated
namespace GameCore::Reporting::Notification {
class PlayerDefeated : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d31600
    virtual ~PlayerDefeated();  // virtual slot 0
    // XP2 declaration 0x2d313d0
    PlayerDefeated();
    // XP2 declaration 0x2d31540
    static void Register();
protected:
    // XP2 declaration 0x2d31520
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold
