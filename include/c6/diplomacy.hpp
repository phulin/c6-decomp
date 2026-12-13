#pragma once

#include "c6/blocking.hpp"
#include "c6/deals.hpp"
#include "c6/diplomacy_blackboard.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <list>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <variant>
#include <vector>

namespace c6 { class TurnEffects; }
namespace c6::city_range_attack { struct Manager; }
namespace c6::religion { struct CityReligion; struct GameReligion; }
namespace c6::city_transfer { struct World; }
namespace c6::congress { struct Player; }
namespace c6::found_city { struct Record; }
namespace c6::gossip { struct Manager; }
namespace c6::contact { struct Manager; struct VisibilitySource; }

namespace c6::diplomacy {

inline constexpr Int incoming = 0, outgoing = 1, either = 2;

[[nodiscard]] Id MakeID(Int first, Int second);

// Resolved payload of a diplomacy notification, keyed by its per-player id.
// The owning notification list remains the one used for end-turn decisions.
struct Notice {
    Int other;
    Id action;
    Int proposal = 0;
    bool requires_response = true, expired = false; // Non-deal override and resolved expiry.

    [[nodiscard]] bool RequiresResponse() const;
};

// Statement variants retain insertion order. Action parameters use an unsigned
// key tree and can own the complete statement of a StatementResult.
// Deal maps contain scalar fields followed by the serialized deal bytes.
using DealFields = std::vector<std::pair<Id, std::variant<bool, Int, Id, std::string>>>;
struct Fields;
using ActionFields = std::map<Id, std::variant<bool, Int, Id, Fields>>;
using Variant = std::variant<bool, Int, Id, PlotCoord, DealFields, ActionFields>;
struct Fields : std::vector<std::pair<Id, Variant>> {
    using vector::vector;
};

struct Participant {
    bool ai = false, alive = true, major = true, active = false;
    PlayerNotifications* notifications = nullptr;
    std::map<Id, Notice> notices{};
    std::map<Id, Fields> notice_statements{};

    [[nodiscard]] Int GetControlType() const;
};

struct Statement;
struct Session;
struct MeetingEffects;
struct ProposalEffects;
struct AiStateInformation {
    Int state = -1;
    Id reason = UINT32_MAX, auxiliary = UINT32_MAX;
    AiStateInformation();
    AiStateInformation(Int value, Id why, Id extra = UINT32_MAX)
        : state(value), reason(why), auxiliary(extra) {}
    bool operator==(const AiStateInformation&) const = default;
};
struct WarContext;
struct DiplomaticActions;
struct WarFailure;
struct Manager;

struct Action {
    Int from, to;
    Id type;
    Id subtype = UINT32_MAX, flags = 0;
    Int ai_state = -1;
    Id reason = UINT32_MAX;
    bool enabled = false, alternate = false;
    Int parameter = -1, duration = -1;
    Fields result{};
    Id ai_auxiliary = UINT32_MAX;
    Action();
    explicit Action(Id type);
    Action(Id type, Id subtype);
    Action(Int sender, Int recipient, Id kind, Id sub = UINT32_MAX, Id options = 0)
        : Action(kind, sub) { from = sender; to = recipient; flags = options; }
    void Process() const;
    bool TestProcess(std::vector<Id>*) const;
    Id GetType() const;
    Id GetSubType() const;
    Int GetFromPlayer() const;
    Int GetToPlayer() const;
    Id GetFlags() const;
    AiStateInformation GetAiState() const;
    void SetAiState(const AiStateInformation&);
    void SetSubType(Id);
    void SetFromPlayer(Int);
    void SetToPlayer(Int);
    void SetFlags(Id);
    bool operator==(const Action&) const = default;

    void ToVariants(ActionFields&) const;
    void FromVariants(const ActionFields&);
    void DelegationToVariants(ActionFields&) const;
    void DelegationFromVariants(const ActionFields&);
    void FriendToVariants(ActionFields&) const;
    void FriendFromVariants(const ActionFields&);
    void PromiseToVariants(ActionFields&) const;
    void PromiseFromVariants(const ActionFields&);
    void WarToVariants(ActionFields&) const;
    void WarFromVariants(const ActionFields&, std::span<const Id> wars);
    void ResultToVariants(ActionFields&) const;
    void ResultFromVariants(const ActionFields&);
    static Action CreateResult(const Statement&);


#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Diplomacy::Action::Instance
public:
    // XP2 declaration 0x290e1b0
    // XP2 declaration 0x290e1c0
    virtual ~Action();  // virtual slot 0
    // No separate body
    void SetType(GameCore::Diplomacy::Action::Types::Type);
    // No separate body
    void ShowUI(bool);
    // No separate body
    virtual bool IsValid() const = 0;  // virtual slot 2
#endif // XP2 scaffold
};

struct Statement {
    Int from, to;
    Id type;
    Id session = MakeID(from, to);
    Int initiator = -1;
    Id response = 0;
    Int ai_state = -1;
    Id reason = UINT32_MAX;
    Id subtype = 0xb6fa1284;
    PlotCoord hospitality_city{-9999, -9999};
    Id from_mood = UINT32_MAX, to_mood = UINT32_MAX;

    DealFields terms{};
    Id deal_action = 0, responding_to = 0;
    // ProposeAction owns both slots. Sending the primary action consumes it.
    std::optional<Action> proposed_action{}, second_action{};

    Id ai_auxiliary = UINT32_MAX; // Third word is absent from the variant map.

    // A direct FirstMeeting factory can produce a Greeting key. The class
    // survives in memory, then the receiving factory selects by key again.
    bool meeting_instance = false;

    static Statement Construct();
    static Statement Construct(Id type);
    Id GetType() const;
    Id GetSubType() const;
    Int GetFromPlayer() const;
    Int GetToPlayer() const;
    Id GetSessionID() const;
    void SetSessionID(Id);
    void ProcessResultAction() const;
    void SendNotification(const Session*, bool delivered, Manager&) const;
    void SetAiInformation(const AiStateInformation&);
    AiStateInformation GetAiInformation() const;
    Id GetResponseType() const;
    void SetResponseType(Id);
    void SetSubType(Id);
    void SetFromPlayer(Int);
    void SetToPlayer(Int);
    Int GetInitiator() const;
    void SetInitiator(Int);
    Int GetOtherPlayer(Int) const;
    Id GetInitiatorType(const Manager&) const;
    void DealToVariants(Fields&, const Session* = nullptr) const;
    void DealFromVariants(const Fields&);
    void ToVariants(Fields&, const Session* = nullptr) const;
    void FromVariants(const Fields&);
    void MeetingToVariants(Fields&, const Session* = nullptr) const;
    void MeetingFromVariants(const Fields&);
    Statement MakeResponse(Id reply) const;
    Statement MakeResponse(Id reply, Id sub) const;
    Statement MakeResponse(Id reply, Id sub, std::optional<Statement> target) const;
    Statement MeetingResponse(Id reply, Id sub, std::optional<Statement> target) const;


#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Diplomacy::Statement::Instance
public:
    // XP2 declaration 0x2918110
    // XP2 declaration 0x2918120
    virtual ~Statement();  // virtual slot 0
    // No separate body
    void SetType(GameCore::Diplomacy::Statement::Types::Type);
    // No separate body
    GameCore::Diplomacy::MoodTypes::Type GetFromPlayerMood() const;
    // No separate body
    void SetFromPlayerMood(GameCore::Diplomacy::MoodTypes::Type);
    // No separate body
    GameCore::Diplomacy::MoodTypes::Type GetToPlayerMood() const;
    // No separate body
    void SetToPlayerMood(GameCore::Diplomacy::MoodTypes::Type);
    // No separate body
    virtual bool GetNotificationText(Localization::String &, Localization::String &) const = 0;  // virtual slot 9
    // No separate body
    virtual GameCore::Diplomacy::Action::Types::Type GetActionType() const = 0;  // virtual slot 10
    // No separate body
    virtual bool ActionRequiresResponse() const = 0;  // virtual slot 11
    // No separate body
    virtual bool IsValid() const = 0;  // virtual slot 12
protected:
    // XP2 declaration 0x29187a0
    virtual bool GetDefaultNotificationText(const char * szKey, Localization::String & kMessage, Localization::String & kSummary) const;  // virtual slot 13
    // XP2 declaration 0x2918960
    virtual bool GetDefaultNotificationText(const char * szKey, const char * szSuffix, Localization::String & kMessage, Localization::String & kSummary) const;  // virtual slot 14
#endif // XP2 scaffold
};

using StatementFactory = Statement (*)(Id);
using StatementRegistry = std::map<Id, StatementFactory>;

struct Session {
    Int from, to;
    Id id = MakeID(from, to);
    std::list<Statement> pending{}, queued{}, history{};

    Session();
    Session(Int sender, Int recipient) : Session(sender, recipient, MakeID(sender, recipient)) {}
    Session(Int sender, Int recipient, Id sid) : Session() {
        SetID(sid);
        SetFromPlayer(sender);
        SetToPlayer(recipient);
    }
    Id GetID() const;
    Int GetFromPlayer() const;
    Int GetToPlayer() const;
    void SetID(Id);
    void SetFromPlayer(Int);
    void SetToPlayer(Int);
    const Statement* GetResponseStatement(Int player) const;
    Id GetStatementCount(Int player, Int direction) const;
    Id GetPendingStatementCount(Int player, Int direction) const;
    Id GetQueuedStatementCount(Int player, Int direction) const;
    bool HasQueuedStatement(Int player, Int direction) const;
    bool AddStatement(Int actor, Id type, const Fields* fields, Manager&);
    bool AddResponse(Int actor, Id reply, const Fields* fields, Manager&);
    bool AddCommand(Id command, Int actor, const Fields* fields, Manager&);
    bool Close(Int actor, Manager&);
    void Process(Id command, Int actor, const Fields&);
    bool Add(Statement statement, Manager& manager);
    [[nodiscard]] bool HasPendingStatement(Int player, Int direction) const;
    [[nodiscard]] std::optional<Statement> RemoveNextPendingStatement(Int player, Int other, Int direction);
    void RemoveMatchingPendingStatement(const Statement& statement);
    void Validate(const Manager& manager);
    [[nodiscard]] bool HasQueuedStatements() const;
    void AddToQueue(std::optional<Statement> statement);
    void Process(std::optional<Statement> statement, Manager& manager);
    bool ProcessQueue(Manager& manager);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Diplomacy::Session::Instance
public:
    // XP2 declaration 0x2916d70
    ~Session();
    // No separate body
    const GameCore::Diplomacy::Statement::Instance * GetStatement(uint, GameCore::Diplomacy::DiplomacyDirection) const;
#endif // XP2 scaffold
};

struct PendingAction {
    Id type;
    Int from, to;
    PendingAction(Id type, Int from, Int to);
    PendingAction(const Action& action)
        : PendingAction(action.GetType(), action.GetFromPlayer(), action.GetToPlayer()) {}
    Id GetType() const;
    Int GetFromPlayer() const;
    Int GetToPlayer() const;
    bool operator==(const PendingAction&) const = default;

#if 0 // XP2 scaffold
// GameCore::Diplomacy::PendingAction
public:
    // No separate body
    PendingAction();
#endif // XP2 scaffold
};

struct PendingDeal {
    Int first, second;
    PendingDeal(Int from, Int to);
    Int GetFromPlayer() const;
    Int GetToPlayer() const;
    bool operator==(const PendingDeal&) const = default;

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Deal::PendingDeal
public:
    // No separate body
    PendingDeal();
#endif // XP2 scaffold
};

struct MessageRegistry;
struct NameRows;

struct Manager {
    void Initialize(MessageRegistry&, const NameRows&, TurnEffects* game);
    void Uninitialize(MessageRegistry&, TurnEffects* game);
    // Supply all valid participants, including eliminated ones, in players.
    std::map<Int, Participant> players;
    std::vector<Int> ever_alive;
    Int local_player = -1;
    bool any_multiplayer = false, synchronous = false, hotseat = false, network = false;
    bool diplomacy_enabled = true, deals_enabled = true;
    std::list<Session> open, closed;
    std::vector<PendingAction> actions;
    std::vector<Id> war_types{};
    std::vector<PendingDeal> pending_deals;

    // Virtual statement/action behavior and message delivery are synchronous.
    // Validation must not mutate either the session list or its statements.
    std::function<bool(const Statement&)> valid;
    std::function<void(const Statement&)> broadcast_statement;
    std::function<void(const Statement&, Session*)> process_statement;
    std::function<void(const Statement&, bool)> notify;
    std::function<void(Int recipient, Id kind, const Fields&)> send_notice{};
    std::function<void(Int recipient)> after_notice{};
    std::function<void(Id)> report_closed;
    std::function<void(Action, Id)> broadcast_action;
    std::function<void(Action)> process_action;
    std::function<void(Id, Id, Int)> broadcast_command;
    MeetingEffects* meetings = nullptr;
    WarContext* wars = nullptr;
    ProposalEffects* proposals = nullptr;
    deals::Manager* deal_manager = nullptr;
    std::function<void(Id, const Fields&)> deal_report{};
    NotificationEffects* notification_effects = nullptr;
    std::function<Int(Int, const deals::Instance&, bool)> ai_process_deal;

    [[nodiscard]] bool IsAI(Int player) const;
    [[nodiscard]] bool IsDiplomacyAllowed(Id mode) const;
    [[nodiscard]] bool IsActionAllowed(Id action, Id mode) const;
    [[nodiscard]] bool HasOpenSession(Int player, Int other) const;
    [[nodiscard]] bool HasOpenSession(Id id) const;
    [[nodiscard]] bool HasOpenControlSession(Int control) const;
    [[nodiscard]] Session* FindOpenSession(Id id);
    [[nodiscard]] Session* FindOpenSession(Int first, Int second);
    [[nodiscard]] Session* FindClosedSession(Id id);
    [[nodiscard]] Id GetOpenSessionCount(Int player) const;
    [[nodiscard]] Session* GetOpenSession(Id index);
    [[nodiscard]] Session* GetActiveSession();
    void SetActiveSession(Id id);
    [[nodiscard]] bool HasPendingSessionStatements() const;
    [[nodiscard]] bool HasPendingSessionStatements(Int player, Int direction) const;
    [[nodiscard]] bool HasPendingSessionStatements(Int player, Int other, Int direction) const;
    [[nodiscard]] bool HasPendingControlStatements(Int control, Int direction) const;
    [[nodiscard]] bool HasQueuedSession(Int player) const;
    Int GetSessionMemberType(Id id) const;
    bool RestoreSession(Statement);
    void DismissMatching(const Statement&);
    void DismissMatching(Int player, const Statement&);
    bool RequestSession(Int from, Int to, Id type, const Fields* fields = nullptr);
    bool AddStatement(Id id, Int actor, Id type, const Fields* fields = nullptr);
    bool AddResponse(Id id, Int actor, Id reply, const Fields* fields = nullptr);
    bool AddCommand(Id id, Id command, Int actor, const Fields* fields = nullptr);
    bool CloseSession(Id id);
    bool ProcessSession(Id id, Id command, Int actor, const Fields&);
    bool ProcessStatement(Int from, Int to, const Fields&);
    bool RequestSession(Statement statement);
    bool AddStatement(Id id, Statement statement);
    bool AbandonSession(Id id, Int actor);
    bool HandleCloseSession(Id id, Int actor);
    void CloseAllOpenSessions();
    void OnGameTurnEnded(Id turn);
    void ValidatePending(Int player);
    bool ProcessStatement(std::optional<Statement> statement);
    bool ProcessPendingSessionStatement(Int player, Int other, Int direction);
    void ProcessPending();
    void Process();

    [[nodiscard]] bool HasPendingActions() const;
    [[nodiscard]] bool HasPendingAction(Int player, Int direction) const;
    void RemovePendingAction(PendingAction action);
    bool TestAction(const Action*, std::vector<Id>* report_keys) const;
    bool TestAction(Int from, Int to, Id type, const ActionFields*, std::vector<Id>* report_keys) const;
    bool ProcessAction(std::optional<Action> decoded);
    bool ProcessAction(Int from, Int to, const ActionFields&);
    bool SendAction(Int from, Int to, Id type, const ActionFields* fields = nullptr);
    bool SendAction(std::optional<Action> action);
    bool SendAction(std::optional<Action> action, Id flags);
    bool SendActionFrom(Int sender, Action action, Id flags);
    void Dispatch(Statement&, Session*);
    void Dispatch(const Action&);

    [[nodiscard]] bool HasPendingDeal(Int player, Int direction) const;
    [[nodiscard]] bool HasPendingDealBetween(Int from, Int to) const;
    void RemovePendingDeal(Int from, Int to);
    void RemoveNotifications(Int from, Int to);
    Int ProcessDeal(Int action, Int from, Int to, const deals::Instance& proposal,
                    bool flag, deals::Manager& deals);
    [[nodiscard]] bool HasPendingNotificationForAction(Id action, Int player, Int other) const;
    [[nodiscard]] bool HasDirectionalNotification(Id action, Int player, Int other) const;
    void RemovePendingNotificationsForAction(Id action, Int player, Int other);
    void RemoveDirectionalNotification(Id action, Int player, Int other, std::optional<Id> except);

private:
    std::optional<Id> active_;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Diplomacy::Manager
public:
    // XP2 declaration 0x2912270
    static void Log(const GameCore::Diplomacy::Statement::Instance * pkStatement, const char * szMessage);
    // XP2 declaration 0x2912990
    static void Log(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const char * szMessage);
    // XP2 declaration 0x2912fe0
    static void Log(const GameCore::Diplomacy::Action::Instance * pkAction, const char * szMessage);
    // XP2 declaration 0x2911220
    static const char * GetSafeKeyName(uint uiKey);
    // XP2 declaration 0x2911240
    static const char * GetKeyNameOrNumber(uint uiKey, char * pszBuffer, uint uiBufferSize);
    // XP2 declaration 0x2914040
    static bool FindTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x29143a0
    static bool FindReasonTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
    // XP2 declaration 0x2914760
    static Localization::String FindReasonAgendaTextKey(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
#endif // XP2 scaffold
};

[[nodiscard]] bool DealRequiresResponse(Int proposal);
[[nodiscard]] Id ConvertAIDiplomaticActionID(Id action);
deals::Instance& AssignDeal(deals::Instance& target, const deals::Instance& source);
deals::Instance* SetWorkingDeal(deals::Manager&, deals::Direction, Int first,
                               Int second, const deals::Instance& source);

struct Message {
    bool kudo;
    Int other;
    Id reason;
    bool alternate;
    bool operator==(const Message&) const = default;
};

[[nodiscard]] Id GetPromiseType(Id reason);

struct DiplomaticRelations;

struct VisibilityAddition {
    Int amount, source, origin;
    bool operator==(const VisibilityAddition&) const = default;
};

struct PromiseData {
    Int turn;
    bool refused, broken, reported, repeated;
    Int broken_turn;
    PromiseData();

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::PromiseData
public:
    // XP2 declaration 0x2ab8b40
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct IncursionData {
    Int turn;
    IncursionData();

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::IncursionData
public:
    // XP2 declaration 0x2ab8ba0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct DiploActionPrereqOverride {
    Int action, civic, tech;
};

[[nodiscard]] Int GetPromiseComplianceAllowanceTurns(Id type);
[[nodiscard]] Int GetPromiseCompletionTurns(Id type);
[[nodiscard]] Int GetNumberOfTurnsIncurionIsRemembered(Id type);

struct DiplomacyState;
struct PlayerDiploInitParameters {
    bool scratch, serialization;
    PlayerDiploInitParameters();
};

struct DiplomaticYieldModifier {
    Int source, turns, yield, amount;
    bool stack;
    bool operator==(const DiplomaticYieldModifier&) const = default;
};
struct DiplomaticMovementModifier { Int source, turns, amount; };
struct DiplomaticCombatModifier { Int source, turns, amount; bool religious; };

struct PlayerDiplomacy {
    Int player = -1;
    Manager* manager = nullptr;
    std::vector<Int> alive_majors{};
    std::array<Int, 64> denounced_turn = [] {
        std::array<Int, 64> turns;
        turns.fill(-1);
        return turns;
    }();
    std::array<Int, 64> weariness{};
    std::array<bool, 64> met{}, at_war{}, allied{};
    std::vector<Message> messages{};
    // Denounce time already adjusted for game speed with key 0xafc894aa.
    Int denounce_limit = 0, decay_war = 0, decay_peace = 0;
    Int favor = 0;
    std::vector<std::pair<Id, Int>> promise_costs{};
    std::function<void()> update_blackboard{}, apply_weariness{}, update_casus_belli{};
    std::function<void(Int)> denouncement_expired{};
    std::function<void(Message)> sent{};

    std::map<Int, std::map<Id, PromiseData>> promises{}, last_promises{};
    std::map<Int, std::map<Id, std::vector<IncursionData>>> incursions{};
    [[nodiscard]] bool IsPromiseMade(Int other, Id type, Int* turn = nullptr,
                                     bool* broken = nullptr, bool* refused = nullptr) const;
    [[nodiscard]] bool GetLastPromiseMade(Int other, Id type, Int* turn = nullptr, bool* broken = nullptr) const;
    [[nodiscard]] Int GetIncursionsSince(Int other, Id type, Int turn,
                                          std::vector<IncursionData>* out = nullptr) const;
    void AddIncursionData(Int other, Id type, Int turn);
    void ClearPromiseData(Int other);
    void ClearPromiseData(Int other, Id type);
    void ClearLastPromiseData(Int other);
    void ClearIncursionData(Int other);
    void ClearIncursionData(Int other, Id type);
    void UpdateIncursionData(Int turn);
    void BreakPromise(Int other, Id type, const ProposalEffects&);
    void UpdatePromise(Int other, Id type, const ProposalEffects&);
    void OnPromiseBroken(Int other, Id type, Int turn, WarContext&);
    void OnPromiseBehaviorRepeated(Int other, Id type, const WarContext&);
    void OnPromiseKept(Int other, Id type, WarContext&);
    void ProcessPromises(Int turn, WarContext&);
    void OnPlayerTurnStart(Int actor, Int turn, WarContext&);

    std::vector<DiploActionPrereqOverride> action_overrides{};
    void AddDiploActionPrereqOverride(Int action, Int civic, Int tech);
    [[nodiscard]] bool GetDiploActionPrereqOverride(Int action, Int& civic, Int& tech) const;
    [[nodiscard]] bool IsDiplomaticActionValid(Id action, Int target, bool, bool skip_denouncement,
        bool skip_state, Fields* reasons, bool notifications, const DiplomaticActions&) const;
    std::array<std::array<bool, 9>, 64> available_casus_belli{};
    void UpdateAvailableCasusBelli(const WarContext&);

    DiplomacyBlackboard blackboard{};
    [[nodiscard]] const DiplomacyBlackboard& GetBlackboard() const;
    DiplomacyBlackboard& EditBlackboard();
    void RecordLastPromiseData(Int other, Id type, Int turn);
    void AddPromiseData(Int other, Id type, Int turn, bool refused, const ProposalEffects&);
    void SetHasDenounced(Int other, bool enabled, const ProposalEffects&);

    std::array<Int, 64> tiles_culture_bombed{};
    std::array<Int, 64> warmonger_modifiers{}; // Saved separately from the live grievance table.
    Int enemy_weariness = 0, domestic_weariness = 0, overall_weariness = 0;
    Int joint_experience_range = 0, joint_plunder_multiplier = 0;
    Int allied_war_discount = 0, max_warmonger_percent = INT32_MAX;
    Int grievance_generation_modifier = 0;
    Int alliance_culture = 0, alliance_envoys = 0, alliance_pressure = 0;
    Int alliance_science = 0, alliance_faith = 0;
    std::vector<Int> alliance_points = std::vector<Int>(64);
    Int alliance_modifier = 0, trade_modifier = 0, common_enemy_modifier = 0;
    Int alliance_research_turns = 0, grievance_decay_modifier = 0;
    bool shared_visibility = false, grievance_decay_disabled = false;
    std::array<Int, 64> open_borders_from{}, borders_closed_turn{};

    std::map<Int, std::map<Id, Id>> gossip{};
    std::array<bool, 64> delegation{}, embassy{}, friendly_meeting{};
    std::array<Int, 64> visibility{};
    std::array<Int, 64> visibility_source = [] {
        std::array<Int, 64> sources;
        sources.fill(-1);
        return sources;
    }();
    std::array<Int, 64> met_era = [] {
        std::array<Int, 64> eras;
        eras.fill(-1);
        return eras;
    }();
    std::vector<VisibilityAddition> additions{};
    Int favor_per_delegation = 0, favor_per_embassy = 0;

    void ChangeFavorPerDelegation(Int amount);
    void ChangeFavorPerEmbassy(Int amount);
    [[nodiscard]] Int GetFavorPerDelegation() const;
    [[nodiscard]] Int GetFavorPerEmbassy() const;
    [[nodiscard]] Int CalculateFavorPerDelegation(const DiplomaticRelations&, std::span<const Int> living) const;
    [[nodiscard]] Int CalculateFavorPerEmbassy(const DiplomaticRelations&, std::span<const Int> living) const;
    [[nodiscard]] Int CalcFavorPerTurnFromAlliances(const DiplomaticRelations&, std::span<const Int> living,
                                                  const congress::Player&, Int rate) const;

    [[nodiscard]] bool HasMet(Int other, const DiplomaticRelations&) const;
    [[nodiscard]] Int GetMetTurn(Int other, const DiplomaticRelations&) const;
    [[nodiscard]] Int GetNumMinorsMet(const contact::Manager&) const;
    void SetHasMet(Int other, const contact::Manager&);
    void OnPlayersMet(Int first, Int second, const contact::Manager&);
    [[nodiscard]] bool HasAllied(Int other, const DiplomaticRelations&) const;
    [[nodiscard]] bool HadFriendlyMeeting(Int other) const;
    void SetHadFriendlyMeeting(Int other, bool value);
    [[nodiscard]] bool HasDelegationAt(Int other) const;
    [[nodiscard]] bool HasEmbassyAt(Int other) const;
    [[nodiscard]] Int GetVisibilityOn(Int other) const;
    [[nodiscard]] Int GetVisibilitySource(Int other) const;
    void SetVisibilityOn(Int other, Int level, const DiplomaticRelations&);
    void SetVisibilitySource(Int other, Int source);
    void AddDynamicVisibility(Int amount, Int source, Int origin);
    void RemoveDynamicVisibility(Int source);
    [[nodiscard]] std::vector<VisibilityAddition> GetDynamicVisibility(Int source) const;
    [[nodiscard]] bool IsVisibilitySourceActive(Int other, const contact::VisibilitySource&,
                                                const contact::Manager&) const;
    void RecheckVisibilityOn(Int other, const contact::Manager&);
    void RecheckVisibilityOnAll(const contact::Manager&);
    void RecordVisibilityLevels(gossip::Manager&) const;

    void ChangeAlliedWarWarmongerDiscount(Int delta);
    void ChangeJointWarExperienceRange(Int delta);
    [[nodiscard]] Int GetJointWarExperienceRange() const;
    void ChangeJointWarPlunderMultiplier(Int delta);
    [[nodiscard]] Int GetJointWarPlunderMultiplier() const;
    void ChangeEnemyWarWearinessMultiplier(Int delta);
    [[nodiscard]] Int GetEnemyWarWearinessMultiplier() const;
    void ChangeDomesticWarWearinessMultiplier(Int delta);
    [[nodiscard]] Int GetDomesticWarWearinessMultiplier() const;
    void ChangeOverallWarWearinessMultiplier(Int delta);
    [[nodiscard]] Int GetOverallWarWearinessMultiplier() const;
    void ChangeAlliancePointsForCommonEnemyModifier(Int delta);
    [[nodiscard]] Int GetAlliancePointsForCommonEnemyModifier() const;
    void ChangeAlliancePointsModifier(Int delta);
    [[nodiscard]] Int GetAlliancePointsModifier() const;
    void ChangeAlliancePointsForTradeModifier(Int delta);
    [[nodiscard]] Int GetAlliancePointsForTradeModifier() const;
    void ChangeGrievanceDecayModifier(Int delta);
    [[nodiscard]] Int GetGrievanceDecayModifier() const;
    void ChangeGrievanceGenerationModifier(Int delta);
    [[nodiscard]] Int GetGrievanceGenerationModifier() const;
    [[nodiscard]] Int GetNumTilesCultureBombed(Int other) const;
    void ChangeNumTilesCultureBombed(Int other, Int delta);
    void SetMaxWarmongerPercent(Int value);
    [[nodiscard]] Int GetMaxWarmongerPercent() const;
    [[nodiscard]] Int GetWarmongerModifierWith(Int other, const DiplomaticRelations& game) const;
    void SetAlliancesProvideSharedVis(bool value);
    [[nodiscard]] bool IsAlliancesProvideSharedVis() const;
    void SetGrievanceDecayDisabled(bool value);
    [[nodiscard]] bool IsGrievanceDecayDisabled() const;

    [[nodiscard]] bool HasDeclaredFriendship(Int other, const DiplomaticRelations& game) const;
    [[nodiscard]] Int GetDeclaredFriendshipTurn(Int other, const DiplomaticRelations& game) const;
    [[nodiscard]] bool HasPermanentAlliance(Int other, const DiplomaticRelations& game) const;
    void SetPermanentAlliance(Int other, DiplomaticRelations& game, Int turn);
    [[nodiscard]] Int GetAllianceType(Int other, const DiplomaticRelations& game) const;
    [[nodiscard]] Int GetAllianceTurnsUntilEnd(Int other, const DiplomaticRelations& game, Int turn) const;
    void SetHasDefensivePact(Int other, bool value, DiplomaticRelations& game, Int turn);
    [[nodiscard]] Int GetResearchAgreementTech(Int other, const DiplomaticRelations& game) const;
    void CheckForEarlyResearchAgreementTrigger(Int tech, const DiplomaticRelations&) const;
    std::array<Int, 64> last_deal_turn{};
    [[nodiscard]] Int GetLastTurnOfferedDeal(Int other) const;
    void SetLastTurnOfferedDeal(Int other, Int turn);
    void StartTradeRouteFrom(WorkerCityID origin, WorkerCityID destination, const contact::Manager&);
    void EndTradeRouteFrom(Int origin, Int destination, const contact::Manager&);
    void SetResearchAgreementTech(Int other, Int tech, DiplomaticRelations& game, Int turn);
    void SetFightingJointWar(Int target, Int partner, DiplomaticRelations& game, Int turn);
    [[nodiscard]] Int NumMajorCivWars(const DiplomaticRelations& game) const;

    void ApplyGrievancesFromPlayer(Int other, Int amount, DiplomaticRelations&, Int turn,
                                   const char* reason, const char* detail = nullptr, bool flag = false);
    void ForgiveGrievancesFromPlayer(Int other, Int amount, DiplomaticRelations&, Int turn,
                                     const char* reason, const char* detail = nullptr, bool flag = false);
    void SetAllianceCultureMultiplier(Int value);
    void SetAllianceEnvoysIncrease(Int value);
    void SetAllianceReligiousPressureIncrease(Int value);
    void SetAllianceResearchTurns(Int value);
    void SetAllianceScienceMultiplier(Int value);
    void SetAllianceFaithFromCitizens(Int value);
    // Alliance yields and multipliers are signed Q8.
    [[nodiscard]] Int GetScienceMultiplierFromAlliances(const deals::Treaties&) const;
    [[nodiscard]] Int GetCultureFromAlliances(const deals::Treaties&) const;
    [[nodiscard]] Int GetFaithBonusFromAlliances(const deals::Treaties&, const religion::GameReligion&) const;
    [[nodiscard]] Int GetReligiousPressureIncreaseFromAlliances(const religion::CityReligion&,
        const deals::Treaties&, const religion::GameReligion&) const;
    [[nodiscard]] Int GetAlliancePointsWithPlayer(Int other) const;
    void ChangeAlliancePointsWithPlayer(Int other, Int delta);
    [[nodiscard]] Int GetGrievancesFromPlayer(Int other, const DiplomaticRelations&) const;
    [[nodiscard]] Int GetAllianceLevelWithPlayer(Int other, const DiplomaticRelations&) const;
    [[nodiscard]] Int GetAllianceResearchTurns() const;
    void RenewAlliance(Int other, DiplomaticRelations&, Int turn);
    void SetHasDeclaredFriendship(Int other, bool value, DiplomaticRelations&, Int turn);
    void SetHasOpenBordersFrom(Int other, bool open, DiplomaticRelations&, Int turn);
    void IndividualSetHasAllied(Int other, Int type, DiplomaticRelations&, Int turn);
    void SetHasAllied(Int other, Int type, DiplomaticRelations&, Int turn);
    [[nodiscard]] bool IsAtWarWithHumans(std::span<const Int> alive, const Manager& game) const;
    [[nodiscard]] Int GetAtWarChangeTurn(Int other, const DiplomaticRelations&) const;
    void ResetOccupiedCities(Int other, city_transfer::World&) const;
    [[nodiscard]] bool AreTeamsFriendly(Int other, const WarContext&) const;
    [[nodiscard]] bool HasBeenDenouncedBy(Int other, const DiplomaticRelations&) const;
    [[nodiscard]] bool HasDefensivePact(Int other, const DiplomaticRelations&) const;
    [[nodiscard]] bool IsWarOnAlliedCityState(Int other, const WarContext&) const;
    [[nodiscard]] Int ComputeDOWWarmongerPoints(Int other, Id type, const WarContext&) const;
    [[nodiscard]] Int AdjustAnyWarmongerByFriendship(Int amount, Int other, const WarContext&) const;
    [[nodiscard]] bool IsDiplomaticActionValidIgnoringNotifications(Int action, Int target, bool, bool second,
        bool third, Fields* reasons, const WarContext&) const;
    [[nodiscard]] bool IsJointWarTypeAllowed(Id type, Int other, Int target, const WarContext&) const;
    [[nodiscard]] bool IsThirdPartyWarTypeAllowed(Id type, Int other, Int target, const WarContext&) const;
    [[nodiscard]] std::vector<Int> GetJointWarPlunderPartners(Int enemy, Int& plunder,
        const city_range_attack::Manager&) const;
    [[nodiscard]] bool CanDeclareWarOn(Int other, Id war, bool skip_denouncement, bool skip_cause,
                                       Int delay, const WarContext&, WarFailure* = nullptr) const;
    void DeclareWarOn(Int other, Id war, bool force, bool skip_denouncement, bool joint, WarContext&);
    void IndividualDeclareWarOn(Int other, Id war, bool force, bool joint, WarContext&);
    void SetHasDelegationAt(Int other, bool value, const WarContext&);
    void SetHasEmbassyAt(Int other, bool value, const WarContext&);
    [[nodiscard]] bool HasDenounced(Int other) const;
    [[nodiscard]] Int GetDenouncedTurn(Int other) const;
    void ResetDenouncement(Int other);
    [[nodiscard]] Int GetWarWearinessFrom(Int other) const;
    void ChangeWarWearinessFrom(Int other, Int delta);
    void DoWarWearinessDecay();
    [[nodiscard]] bool HasFavorFor(Id reason) const;
    void SendKudoTo(Int other, Id reason, bool alternate);
    void SendWarningTo(Int other, Id reason, bool alternate);
    DiplomacyState* state = nullptr;
    std::uint64_t archive_id = UINT32_MAX;
    std::vector<std::function<void()>> subscriptions{};
    std::vector<bool> blocked_entry{};
    bool enforce_borders = false;
    Int warmonger_scaling_q8 = 256, wars_declared = 0, surprise_wars = 0;
    std::array<Int, 9> source_turn{};
    std::vector<DiplomaticYieldModifier> yield_modifiers{};
    std::vector<DiplomaticMovementModifier> movement_modifiers{};
    std::vector<DiplomaticCombatModifier> combat_modifiers{};
    std::vector<Int> per_delegation{}, per_embassy{};
    [[nodiscard]] Int current_turn() const;
    void Reset(const PlayerDiploInitParameters&);
    void Initialize(Int owner, DiplomacyState&, const PlayerDiploInitParameters&);
    void Uninitialize();
    void OnPlayerDestroyed(Int other);
    void OnPlayerConnected(Int actor);
    void TechResearched(Int actor, Int tech);
    void CivicCulturevated(Int actor, Int civic);
    void OnCityBuilt(const found_city::Record&, bool);
    void OnCityOccupied(Int previous, const found_city::Record&);
    void OnLastCityOccupied(Int previous, const found_city::Record&);
    void OnCityLiberated(Int liberator, const found_city::Record&);
    void OnCityCeded(Int previous, const found_city::Record&);
    void OnCityRazed(Int previous, const found_city::Record&);
    void OnCityReturned(Int previous, const found_city::Record&);
    void OnWarDeclared(Int actor, Int target, Id type, bool joint);
    [[nodiscard]] Int ComputeCityWarmongerPoints(const found_city::Record&, Int previous, Id war, bool raze) const;
    [[nodiscard]] Int AdjustCityWarmongerBySize(Int amount, const found_city::Record&) const;
    void SetWarmongerScalingMultiplier(Int value_q8);
    [[nodiscard]] Int GetMetEra(Int other, const DiplomaticRelations&) const;
    [[nodiscard]] Int GetNumPlayersMet(const contact::Manager&) const;
    [[nodiscard]] Int GetNumMajorsMet(const contact::Manager&) const;
    [[nodiscard]] Id GetNumGossipReports(Int other, Id type) const;
    void IncrementGossipReports(Int other, Id type);
    bool ExpelFromTerritory(Int territory, Int reason, PlotCoord* result = nullptr);
    bool ExpelFromTile(Int reason, PlotCoord tile, PlotCoord* result = nullptr);
    void SetCanEnforceBorders(bool value);
    [[nodiscard]] bool IsEnforcingBorders(Int other) const;
    void SetBlockedEntry(Int unit, bool blocked);
    [[nodiscard]] Int GetCurrentDiplomaticYieldModifier(Int yield, Int turn) const;
    void AddDiplomaticYieldModifier(Int source, Int turns, Int yield, Int amount, bool stack);
    void RemoveDiplomaticYieldModifier(Int source, Int turns, Int yield, Int amount, bool stack);
    [[nodiscard]] Int GetCurrentDiplomaticMovementModifier(Int turn) const;
    void AddDiplomaticMovementModifier(Int source, Int turns, Int amount);
    [[nodiscard]] Int GetCurrentDiplomaticCombatModifier(bool religious, Int turn) const;
    void AddDiplomaticCombatModifier(Int source, Int turns, Int amount, bool religious);
    [[nodiscard]] Int GetYieldPerDelegation(Int yield) const;
    [[nodiscard]] Int CalculateYieldPerDelegation(Int yield) const;
    void ChangeYieldPerDelegation(Int amount, Int yield);
    [[nodiscard]] Int GetYieldPerEmbassy(Int yield) const;
    [[nodiscard]] Int CalculateYieldPerEmbassy(Int yield) const;
    void ChangeYieldPerEmbassy(Int amount, Int yield);

    void DoTurn(Int turn);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Diplomacy
public:
    // XP2 declaration 0x2a9eae0  stock constructor
    PlayerDiplomacy();
    // XP2 declaration 0x2aa0a90
    ~PlayerDiplomacy();
    // XP2 declaration 0x2aa7920
    void NeverMakePeaceWith(GameCore::PlayerTypes eRecipient);
    // XP2 declaration 0x206df80
    int NukesUsedAgainstMe(GameCore::PlayerTypes ePlayer) const;
    // No separate body
    int GetAlliedWarWarmongerDiscount() const;
    // No separate body
    GameCore::FixedPoint GetWarmongerScalingMultiplier() const;
    // XP2 declaration 0x2421780
    void SetNoOccupationPenalties(bool bNewValue);
    // XP2 declaration 0x2910560  stock game-access
    GameCore::Player::DiplomacyBlackboard & GetBlackboard();
    // XP2 declaration 0x2aaec30
    GameCore::AI::DiplomaticStates GetDiplomaticState(GameCore::PlayerTypes eOtherPlayer) const;
    // XP2 declaration 0x2429330
    int GetTurnLastWarInitiated() const;
    // No separate body
    void SetTurnLastWarInitiated(int);
    // XP2 declaration 0x2429340
    int GetTurnLastWarReceived() const;
    // No separate body
    void SetTurnLastWarReceived(int);
    // No separate body
    int GetTurnLastCityLiberated() const;
    // No separate body
    void SetTurnLastCityLiberated(int);
    // XP2 declaration 0x2423680
    int GetTurnLastSurpriseWarInitiated() const;
    // No separate body
    void SetTurnLastSurpriseWarInitiated(int);
    // No separate body
    int GetTurnLastLiberationWarInitiated() const;
    // No separate body
    void SetTurnLastLiberationWarInitiated(int);
    // No separate body
    int GetTurnLastProtectorateWarInitiated() const;
    // No separate body
    void SetTurnLastProtectorateWarInitiated(int);
    // No separate body
    int GetTurnLastTerritorialWarInitiated() const;
    // No separate body
    void SetTurnLastTerritorialWarInitiated(int);
    // XP2 declaration 0x2429320
    int GetNumWarsDeclared() const;
    // No separate body
    void ChangeNumWarsDeclared(int);
    // XP2 declaration 0x2423670
    int GetNumSurpriseWarsDeclared() const;
    // No separate body
    void ChangeNumSurpriseWarsDeclared(int);
private:
    // XP2 declaration 0x2aa2070
    void OnNukeUsed(const GameCore::Player::Instance * aggressor, const GameCore::PlotCoord & target, const GameCore::WMDTypes eWMD);
#endif // XP2 scaffold
};

} // namespace c6::diplomacy
