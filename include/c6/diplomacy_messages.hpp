#pragma once

#include "c6/diplomacy.hpp"
#include "c6/messages.hpp"
#include "c6/war_declaration.hpp"

namespace c6::visibility { struct Manager; }

namespace c6::diplomacy {

inline constexpr Id close_command = 0x1baabc8b, restore_command = 0x476d2e1a;
inline constexpr Id statement_result = 0x6ecb4120;
inline constexpr Id initial = 0x7e9d1c4a, positive = 0x7332f7d6;

Id WarTypeHash(Int, std::span<const Id>);
Int GetPlayer1FromID(Id);
Int GetPlayer2FromID(Id);
bool RegisterStatement(StatementRegistry&, Id, StatementFactory);
const StatementRegistry& StockStatements();
bool IsValidStatementType(Id, const StatementRegistry& = StockStatements());
bool IsProposal(Id);
std::optional<Statement> CreateStatement(Id, const StatementRegistry& = StockStatements());
std::optional<Statement> CreateNoticeStatement(const Fields&, std::span<const Id> wars = {});
Int NoticeSender(const Fields&);
Int NoticeRecipient(const Fields&);
Int NoticeOtherPlayer(const Fields&, Int owner);
void ActivateStatement(const Fields&, messages::Manager&, Int local, std::span<const Id> wars = {});
void ActivateNotice(Notice&, const Fields&, const Manager&, messages::Manager&, bool paused);
std::optional<Statement> CreateStatement(Id, Int from, Int to, const AiStateInformation* = nullptr);
std::optional<Action> CreateAction(const ActionFields&, std::span<const Id> wars = {});
std::optional<Action> CreateAction(Id);
std::optional<Action> CreateAction(Id, Int from, Int to);

void ProcessBase(const Statement&, const Session*, Manager&,
                 const std::function<void(Id, const Fields&)>& report);

struct DeclareFriend : ProposeAction {
    static constexpr Id statement_type = 0xc0b4a8bf, action_type = 0xc0b4a8bf;
    explicit DeclareFriend(Id);
    DeclareFriend(Id, Int from, Int to);
    static Statement Create(Id);
    static Statement Create(Int from, Int to);
    static Action CreateAction(Int from, Int to, bool enabled, bool ignored);
    static void FromVariants(Statement&, const Fields&, std::span<const Id> wars = {});
    static void Register(StatementRegistry&);
};

struct Delegation : ProposeAction {
    static constexpr Id statement_type = 0xcb570780, action_type = 0xc08d3473;
    explicit Delegation(Id);
    Delegation(Id, Int from, Int to);
    static Statement Create(Id);
    static Statement Create(Int from, Int to);
    static Action CreateAction(Int from, Int to, bool enabled);
    static void FromVariants(Statement&, const Fields&, std::span<const Id> wars = {});
    static void Register(StatementRegistry&);
};

struct Embassy : ProposeAction {
    static constexpr Id statement_type = 0x3ab7164c, action_type = 0xe7bac8f1;
    explicit Embassy(Id);
    Embassy(Id, Int from, Int to);
    static Statement Create(Id);
    static Statement Create(Int from, Int to);
    static Action CreateAction(Int from, Int to, bool enabled);
    static void FromVariants(Statement&, const Fields&, std::span<const Id> wars = {});
    static void Register(StatementRegistry&);
};

struct MakeAlliance : ProposeAction {
    static constexpr Id statement_type = 0x4e5674c5, action_type = 0xcae88246;
    explicit MakeAlliance(Id);
    MakeAlliance(Id, Int from, Int to);
    static Statement Create(Id);
    static Statement Create(Int from, Int to);
    static Action CreateAction(Int from, Int to, bool enabled);
    static void FromVariants(Statement&, const Fields&, std::span<const Id> wars = {});
    static void Register(StatementRegistry&);
};

struct OpenBorders : ProposeAction {
    static constexpr Id statement_type = 0x2b27c6b5, action_type = 0xb4f9542d;
    explicit OpenBorders(Id);
    OpenBorders(Id, Int from, Int to);
    static Statement Create(Id);
    static Statement Create(Int from, Int to);
    static Action CreateAction(Int from, Int to, bool enabled);
    static void FromVariants(Statement&, const Fields&, std::span<const Id> wars = {});
    static void Register(StatementRegistry&);
};

struct RenewAlliance : ProposeAction {
    static constexpr Id statement_type = 0x0f46727f, action_type = 0x0f46727f;
    explicit RenewAlliance(Id);
    RenewAlliance(Id, Int from, Int to);
    static Statement Create(Id);
    static Statement Create(Int from, Int to);
    static Action CreateAction(Int from, Int to, bool enabled);
    static void FromVariants(Statement&, const Fields&, std::span<const Id> wars = {});
    static void Register(StatementRegistry&);
};

// The world holds the shared treaties, player treasuries, visibility and reports.
// Costs are resolved whole gold. Response and result callbacks are external.
struct ProposalEffects {
    WarContext& world;
    std::optional<Int> delegation_cost{}, embassy_cost{}, open_borders_cost{};
    std::function<Int(const Action&, Int sender)> response{};
    std::function<void(const Action&, Int other, Int result)> result{};
    std::function<bool(Int from, Id action, Int to)> valid_action{};
    std::map<Int, std::vector<std::optional<Int>>> alliance_actions{};

    bool ValidDelegation(const Action&) const;
    bool ValidEmbassy() const;
    bool ValidFriend(const Action&) const;
    bool ValidOpenBorders(const Action&) const;
    bool ValidRenewal(const Action&) const;
    bool ValidAllied() const;
    void SetDelegation(const Action&, Manager&) const;
    void SetEmbassy(const Action&, Manager&) const;
    void SetFriend(const Action&, Manager&) const;
    void SetOpenBorders(const Action&, Manager&) const;
    void Renew(const Action&, Manager&) const;
    void SetAllied() const;
};

// Bind this to Manager::meetings for first-contact gameplay. Capital lookup
// returns a plot index or no city. Other statement and action handlers stay
// with the caller, including the result of any other statement type.
struct MeetingEffects {
    const Map& map;
    visibility::Manager& visibility;
    std::map<Int, PlayerDiplomacy*> players;
    std::function<std::optional<Int>(Int)> capital;
    std::function<void(Id, const Fields&)> report{};
    std::function<void(const Statement&)> other_result{};

    void ProcessMeeting(const Statement&, const Session*, Manager&) const;
    void ProcessResult(const Action&) const;
    void ProcessMeetingResult(const Statement&) const;
    void SendResultAction(const Statement&, Manager&) const;
};

} // namespace c6::diplomacy

namespace c6::messages {

struct DiplomacyStatement {
    static constexpr Hash type = 0xa4172391;
    Id from = -1, to = -1;
    diplomacy::Fields fields{};

    DiplomacyStatement();
    DiplomacyStatement(Id, Id, const diplomacy::Fields&);
    explicit DiplomacyStatement(const diplomacy::Statement&);
    void Init(Id, Id, const diplomacy::Fields&);
    void Init(const diplomacy::Statement&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<DiplomacyStatement> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(diplomacy::Manager&) const;
};

struct DiplomacyAction {
    static constexpr Hash type = 0xa797ad1c;
    Id from = -1, to = -1;
    diplomacy::ActionFields fields{};

    DiplomacyAction();
    DiplomacyAction(Id, Id, const diplomacy::ActionFields&);
    explicit DiplomacyAction(const diplomacy::Action&);
    void Init(Id, Id, const diplomacy::ActionFields&);
    void Init(const diplomacy::Action&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<DiplomacyAction> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(diplomacy::Manager&, Processor&, TurnEffects&) const;
};

struct DiplomacySession {
    static constexpr Hash type = 0x08a6cf5f;
    Hash id = UINT32_MAX, command = 0x3dc84696;
    Id actor = -1;
    diplomacy::Fields parameters{}, statement{};

    DiplomacySession();
    explicit DiplomacySession(Hash);
    DiplomacySession(Hash, Hash, Id);
    DiplomacySession(Hash, const diplomacy::Statement&);
    void Init(Hash, Hash, Id);
    void Init(Hash, const diplomacy::Statement&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<DiplomacySession> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(diplomacy::Manager&, Processor&, TurnEffects&) const;
};

// Bind after Initialize. The queue and gameplay owners must outlive dispatch.
// Loopback connects outbound requests to the same queue for local simulation.
void BindDiplomacy(Manager&, diplomacy::Manager&, Processor&, TurnEffects&, bool loopback = true);

} // namespace c6::messages
