#pragma once

#include "GameCore/Diplomacy/Session/Instance.hpp"
#include "Simulation/Diplomacy/Participant.hpp"
#include "Simulation/Diplomacy/Pending.hpp"
#include "XP2/Types.hpp"

#include <functional>
#include <list>
#include <map>
#include <optional>
#include <vector>

namespace Simulation { class TurnEffects; class NotificationEffects; }
namespace GameCore::Diplomacy::Deal { struct Instance; class Manager; }

namespace Simulation::Diplomacy {

struct MeetingEffects;
struct ProposalEffects;
struct WarContext;
struct MessageRegistry;
struct NameRows;

} // namespace Simulation::Diplomacy

namespace GameCore::Diplomacy {

struct Manager {
    void Initialize(Simulation::Diplomacy::MessageRegistry&, const Simulation::Diplomacy::NameRows&, Simulation::TurnEffects* game);
    void Uninitialize(Simulation::Diplomacy::MessageRegistry&, Simulation::TurnEffects* game);
    // Supply all valid participants, including eliminated ones, in players.
    std::map<Simulation::Diplomacy::Int, Simulation::Diplomacy::Participant> players;
    std::vector<Simulation::Diplomacy::Int> ever_alive;
    Simulation::Diplomacy::Int local_player = -1;
    bool any_multiplayer = false, synchronous = false, hotseat = false, network = false;
    bool diplomacy_enabled = true, deals_enabled = true;
    std::list<GameCore::Diplomacy::Session::Instance> open, closed;
    std::vector<Simulation::Diplomacy::PendingAction> actions;
    std::vector<Simulation::Diplomacy::Id> war_types{};
    std::vector<Simulation::Diplomacy::PendingDeal> pending_deals;

    // Virtual statement/action behavior and message delivery are synchronous.
    // Validation must not mutate either the session list or its statements.
    std::function<bool(const GameCore::Diplomacy::Statement::Instance&)> valid;
    std::function<void(const GameCore::Diplomacy::Statement::Instance&)> broadcast_statement;
    std::function<void(const GameCore::Diplomacy::Statement::Instance&, GameCore::Diplomacy::Session::Instance*)> process_statement;
    std::function<void(const GameCore::Diplomacy::Statement::Instance&, bool)> notify;
    std::function<void(Simulation::Diplomacy::Int recipient, Simulation::Diplomacy::Id kind, const Simulation::Diplomacy::Fields&)> send_notice{};
    std::function<void(Simulation::Diplomacy::Int recipient)> after_notice{};
    std::function<void(Simulation::Diplomacy::Id)> report_closed;
    std::function<void(Simulation::Diplomacy::ActionValue, Simulation::Diplomacy::Id)> broadcast_action;
    std::function<void(Simulation::Diplomacy::ActionValue)> process_action;
    std::function<void(Simulation::Diplomacy::Id, Simulation::Diplomacy::Id, Simulation::Diplomacy::Int)> broadcast_command;
    Simulation::Diplomacy::MeetingEffects* meetings = nullptr;
    Simulation::Diplomacy::WarContext* wars = nullptr;
    Simulation::Diplomacy::ProposalEffects* proposals = nullptr;
    GameCore::Diplomacy::Deal::Manager* deal_manager = nullptr;
    std::function<void(Simulation::Diplomacy::Id, const Simulation::Diplomacy::Fields&)> deal_report{};
    Simulation::NotificationEffects* notification_effects = nullptr;
    std::function<Simulation::Diplomacy::Int(Simulation::Diplomacy::Int, const GameCore::Diplomacy::Deal::Instance&, bool)> ai_process_deal;

    [[nodiscard]] bool IsAI(Simulation::Diplomacy::Int player) const;
    [[nodiscard]] bool IsDiplomacyAllowed(Simulation::Diplomacy::Id mode) const;
    [[nodiscard]] bool IsActionAllowed(Simulation::Diplomacy::Id action, Simulation::Diplomacy::Id mode) const;
    [[nodiscard]] bool HasOpenSession(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other) const;
    [[nodiscard]] bool HasOpenSession(Simulation::Diplomacy::Id id) const;
    [[nodiscard]] bool HasOpenControlSession(Simulation::Diplomacy::Int control) const;
    [[nodiscard]] GameCore::Diplomacy::Session::Instance* FindOpenSession(Simulation::Diplomacy::Id id);
    [[nodiscard]] GameCore::Diplomacy::Session::Instance* FindOpenSession(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second);
    [[nodiscard]] GameCore::Diplomacy::Session::Instance* FindClosedSession(Simulation::Diplomacy::Id id);
    [[nodiscard]] Simulation::Diplomacy::Id GetOpenSessionCount(Simulation::Diplomacy::Int player) const;
    [[nodiscard]] GameCore::Diplomacy::Session::Instance* GetOpenSession(Simulation::Diplomacy::Id index);
    [[nodiscard]] GameCore::Diplomacy::Session::Instance* GetActiveSession();
    void SetActiveSession(Simulation::Diplomacy::Id id);
    [[nodiscard]] bool HasPendingSessionStatements() const;
    [[nodiscard]] bool HasPendingSessionStatements(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const;
    [[nodiscard]] bool HasPendingSessionStatements(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int direction) const;
    [[nodiscard]] bool HasPendingControlStatements(Simulation::Diplomacy::Int control, Simulation::Diplomacy::Int direction) const;
    [[nodiscard]] bool HasQueuedSession(Simulation::Diplomacy::Int player) const;
    Simulation::Diplomacy::Int GetSessionMemberType(Simulation::Diplomacy::Id id) const;
    bool RestoreSession(Simulation::Diplomacy::StatementOwner);
    void DismissMatching(const GameCore::Diplomacy::Statement::Instance&);
    void DismissMatching(Simulation::Diplomacy::Int player, const GameCore::Diplomacy::Statement::Instance&);
    bool RequestSession(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::Fields* fields = nullptr);
    bool AddStatement(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::Fields* fields = nullptr);
    bool AddResponse(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Id reply, const Simulation::Diplomacy::Fields* fields = nullptr);
    bool AddCommand(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Id command, Simulation::Diplomacy::Int actor, const Simulation::Diplomacy::Fields* fields = nullptr);
    bool CloseSession(Simulation::Diplomacy::Id id);
    bool ProcessSession(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Id command, Simulation::Diplomacy::Int actor, const Simulation::Diplomacy::Fields&);
    bool ProcessStatement(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, const Simulation::Diplomacy::Fields&);
    bool RequestSession(Simulation::Diplomacy::StatementOwner statement);
    bool AddStatement(Simulation::Diplomacy::Id id, Simulation::Diplomacy::StatementOwner statement);
    bool AbandonSession(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int actor);
    bool HandleCloseSession(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int actor);
    void CloseAllOpenSessions();
    void OnGameTurnEnded(Simulation::Diplomacy::Id turn);
    void ValidatePending(Simulation::Diplomacy::Int player);
    bool ProcessStatement(Simulation::Diplomacy::StatementOwner statement);
    bool ProcessPendingSessionStatement(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int direction);
    void ProcessPending();
    void Process();

    [[nodiscard]] bool HasPendingActions() const;
    [[nodiscard]] bool HasPendingAction(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const;
    void RemovePendingAction(Simulation::Diplomacy::PendingAction action);
    bool TestAction(const Simulation::Diplomacy::ActionValue*, std::vector<Simulation::Diplomacy::Id>* report_keys) const;
    bool TestAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::ActionFields*, std::vector<Simulation::Diplomacy::Id>* report_keys) const;
    bool ProcessAction(std::optional<Simulation::Diplomacy::ActionValue> decoded);
    bool ProcessAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, const Simulation::Diplomacy::ActionFields&);
    bool SendAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::ActionFields* fields = nullptr);
    bool SendAction(std::optional<Simulation::Diplomacy::ActionValue> action);
    bool SendAction(std::optional<Simulation::Diplomacy::ActionValue> action, Simulation::Diplomacy::Id flags);
    bool SendActionFrom(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::ActionValue action, Simulation::Diplomacy::Id flags);
    void Dispatch(GameCore::Diplomacy::Statement::Instance&, GameCore::Diplomacy::Session::Instance*);
    void Dispatch(const Simulation::Diplomacy::ActionValue&);

    [[nodiscard]] bool HasPendingDeal(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const;
    [[nodiscard]] bool HasPendingDealBetween(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) const;
    void RemovePendingDeal(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    void RemoveNotifications(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    Simulation::Diplomacy::Int ProcessDeal(Simulation::Diplomacy::Int action, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, const GameCore::Diplomacy::Deal::Instance& proposal,
                    bool flag, GameCore::Diplomacy::Deal::Manager& deals);
    [[nodiscard]] bool HasPendingNotificationForAction(Simulation::Diplomacy::Id action, Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other) const;
    [[nodiscard]] bool HasDirectionalNotification(Simulation::Diplomacy::Id action, Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other) const;
    void RemovePendingNotificationsForAction(Simulation::Diplomacy::Id action, Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other);
    void RemoveDirectionalNotification(Simulation::Diplomacy::Id action, Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other, std::optional<Simulation::Diplomacy::Id> except);

private:
    std::optional<Simulation::Diplomacy::Id> active_;

public:
    static const char * GetSafeKeyName(const Simulation::Diplomacy::MessageRegistry&, unsigned int uiKey);
    // XP2 declaration 0x2911240
    static const char * GetKeyNameOrNumber(unsigned int uiKey, char * pszBuffer, unsigned int uiBufferSize);
    // XP2 declaration 0x2912270
    static void Log(const GameCore::Diplomacy::Statement::Instance * pkStatement, const char * szMessage);
    // XP2 declaration 0x2912990
    static void Log(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const char * szMessage);
    // XP2 declaration 0x2912fe0
    static void Log(const GameCore::Diplomacy::Action::Instance * pkAction, const char * szMessage);
    // XP2 declaration 0x2914040
    static bool FindTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x29143a0
    static bool FindReasonTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
    // XP2 declaration 0x2914760
    // DWARF: static Localization::String FindReasonAgendaTextKey(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
    static Localization::String FindReasonAgendaTextKey(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
};

} // namespace GameCore::Diplomacy
