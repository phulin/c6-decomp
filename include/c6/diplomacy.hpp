#pragma once

#include "c6/blocking.hpp"
#include "c6/deals.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <list>
#include <map>
#include <optional>
#include <span>
#include <vector>

namespace c6::contact { struct Manager; struct VisibilitySource; }

namespace c6::diplomacy {

using Int = std::int32_t;
using Id = std::uint32_t;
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

struct Participant {
    bool ai = false, alive = true, major = true, active = false;
    PlayerNotifications* notifications = nullptr;
    std::map<Id, Notice> notices{};

    [[nodiscard]] Int GetControlType() const;
};

struct Action {
    Int from, to;
    Id type;
    bool operator==(const Action&) const = default;
};

struct Statement {
    Int from, to;
    Id type;
    Id session = MakeID(from, to);
    Int initiator = -1;
    Id response = 0;
    Int ai_state = 0;
    Id reason = 0;
    Id subtype = 0xb6fa1284;
    PlotCoord hospitality_city{-9999, -9999};
};

struct Manager;

struct Session {
    Int from, to;
    Id id = MakeID(from, to);
    std::list<Statement> pending{}, queued{}, history{};

    bool Add(Statement statement, Manager& manager);
    [[nodiscard]] bool HasPendingStatement(Int player, Int direction) const;
    [[nodiscard]] std::optional<Statement> RemoveNextPendingStatement(Int player, Int other, Int direction);
    void RemoveMatchingPendingStatement(const Statement& statement);
    void Validate(const Manager& manager);
    [[nodiscard]] bool HasQueuedStatements() const;
    void AddToQueue(std::optional<Statement> statement);
    void Process(std::optional<Statement> statement, Manager& manager);
    bool ProcessQueue(Manager& manager);
};

struct Manager {
    // Supply all valid participants, including eliminated ones, in players.
    std::map<Int, Participant> players;
    std::vector<Int> ever_alive;
    Int local_player = -1;
    bool any_multiplayer = false, synchronous = false, hotseat = false, network = false;
    bool diplomacy_enabled = true, deals_enabled = true;
    std::list<Session> open, closed;
    std::vector<Action> actions;
    std::vector<std::pair<Int, Int>> pending_deals;

    // Virtual statement/action behavior and message delivery are synchronous.
    // Validation must not mutate either the session list or its statements.
    std::function<bool(const Statement&)> valid;
    std::function<void(const Statement&)> broadcast_statement;
    std::function<void(const Statement&, Session*)> process_statement;
    std::function<void(const Statement&, bool)> notify;
    std::function<void(Id)> report_closed;
    std::function<void(Action, Id)> broadcast_action;
    std::function<void(Action)> process_action;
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
    void RemovePendingAction(Action action);
    bool ProcessAction(std::optional<Action> decoded);
    bool SendAction(std::optional<Action> action, Id flags = 0);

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

    std::vector<Int> alliance_points = std::vector<Int>(64);
    Int alliance_modifier = 0, trade_modifier = 0, common_enemy_modifier = 0;
    Int alliance_research_turns = 0, grievance_decay_modifier = 0;
    bool shared_visibility = false, grievance_decay_disabled = false;
    std::array<Int, 64> open_borders_from{}, borders_closed_turn{};

    std::map<Int, std::map<Id, Id>> gossip{};
    std::array<bool, 64> delegation{}, embassy{};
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

    [[nodiscard]] bool HasMet(Int other, const DiplomaticRelations&) const;
    [[nodiscard]] Int GetMetTurn(Int other, const DiplomaticRelations&) const;
    [[nodiscard]] Int GetNumMinorsMet(const contact::Manager&) const;
    void SetHasMet(Int other, const contact::Manager&);
    void OnPlayersMet(Int first, Int second, const contact::Manager&);
    [[nodiscard]] bool HasAllied(Int other, const DiplomaticRelations&) const;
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

    [[nodiscard]] Int GetAlliancePointsWithPlayer(Int other) const;
    void ChangeAlliancePointsWithPlayer(Int other, Int delta);
    [[nodiscard]] Int GetGrievancesFromPlayer(Int other, const DiplomaticRelations&) const;
    [[nodiscard]] Int GetAllianceLevelWithPlayer(Int other, const DiplomaticRelations&) const;
    [[nodiscard]] Int GetAllianceResearchTurns() const;
    void SetHasOpenBordersFrom(Int other, bool open, DiplomaticRelations&, Int turn);
    void IndividualSetHasAllied(Int other, Int type, DiplomaticRelations&, Int turn);
    void SetHasAllied(Int other, Int type, DiplomaticRelations&, Int turn);
    [[nodiscard]] bool IsAtWarWithHumans(std::span<const Int> alive, const Manager& game) const;
    [[nodiscard]] bool HasDenounced(Int other) const;
    [[nodiscard]] Int GetDenouncedTurn(Int other) const;
    void ResetDenouncement(Int other);
    [[nodiscard]] Int GetWarWearinessFrom(Int other) const;
    void ChangeWarWearinessFrom(Int other, Int delta);
    void DoWarWearinessDecay();
    [[nodiscard]] bool HasFavorFor(Id reason) const;
    void SendKudoTo(Int other, Id reason, bool alternate);
    void SendWarningTo(Int other, Id reason, bool alternate);
    void DoTurn(Int turn);
};

} // namespace c6::diplomacy
