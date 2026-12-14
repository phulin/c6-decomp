#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"

#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "Data/VariantKeys.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"

namespace GameCore::Map::Player::Visibility { struct Manager; }

namespace Simulation::Diplomacy {

inline constexpr Id close_command = 0x1baabc8b, restore_command = 0x476d2e1a;
inline constexpr Id statement_result = 0x6ecb4120;
inline constexpr Id initial = 0x7e9d1c4a, positive = 0x7332f7d6;

using Simulation::VariantKeys;
using ActionFactory = GameCore::Diplomacy::Action::Instance (*)(Id);
// Query results in database order. Modifier IDs are filtered by DIPLOMACY_MODIFIER.
struct NameRows {
    std::vector<std::string> moods, statements, subtypes, modifiers;
};

struct MessageRegistry {
    StatementRegistry statements;
    std::map<Id, ActionFactory> actions;
    std::map<Id, std::string> names;
    VariantKeys keys;

    VariantKeys& GetVariantManager();
    void RegisterName(const char*);
    [[nodiscard]] const char* GetKeyName(Id) const;
    bool RegisterAction(Id, ActionFactory);
    void RegisterStatementKeys();
    void RegisterActionKeys();
    void RegisterMakeDeal();
    void RegisterWar();
    void RegisterDelegation();
    void RegisterEmbassy();
    void RegisterOpenBorders();
    void RegisterFriendship();
    void RegisterDenouncement();
    void RegisterAlliance();
    void RegisterResult();
    void RegisterPromise();
    void RegisterRenewal();
};

struct SessionSetup {
    struct TurnEnded {
        GameCore::Diplomacy::Manager& sessions;
        void operator()(Id turn) const;
    };
    GameCore::Diplomacy::Manager& sessions;
    MessageRegistry& registry;
    TurnEffects& turns;
    NameRows rows{};
};

const MessageRegistry& StockMessages();
Id WarTypeHash(Int, std::span<const Id>);
Int GetPlayer1FromID(Id);
Int GetPlayer2FromID(Id);
bool RegisterStatement(StatementRegistry&, Id, StatementFactory);
const StatementRegistry& StockStatements();
bool IsValidStatementType(Id, const StatementRegistry& = StockStatements());
bool IsProposal(Id);
bool IsValidActionType(Id);
bool IsMeeting(Id);
std::optional<GameCore::Diplomacy::Statement::Instance> CreateStatement(Id, const StatementRegistry& = StockStatements());
std::optional<GameCore::Diplomacy::Statement::Instance> CreateNoticeStatement(const Fields&, std::span<const Id> wars = {});
Int NoticeSender(const Fields&);
Int NoticeRecipient(const Fields&);
Int NoticeOtherPlayer(const Fields&, Int owner);
void ActivateStatement(const Fields&, Messages::Manager&, Int local, std::span<const Id> wars = {});
void ActivateNotice(Notice&, const Fields&, const GameCore::Diplomacy::Manager&, Messages::Manager&, bool paused);
std::optional<GameCore::Diplomacy::Statement::Instance> CreateStatement(Id, Int from, Int to, const AiStateInformation* = nullptr);
std::optional<GameCore::Diplomacy::Action::Instance> CreateAction(const ActionFields&, std::span<const Id> wars = {});
std::optional<GameCore::Diplomacy::Action::Instance> CreateAction(Id);
std::optional<GameCore::Diplomacy::Action::Instance> CreateAction(Id, Int from, Int to);

void ProcessBase(const GameCore::Diplomacy::Statement::Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&,
                 const std::function<void(Id, const Fields&)>& report);

}

namespace GameCore::Diplomacy::Statement {

struct Defeat : Instance {
    static constexpr Simulation::Diplomacy::Id statement_type = 0x07ad627c;
    explicit Defeat(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int, const Simulation::Diplomacy::AiStateInformation* = nullptr);
    static Simulation::Diplomacy::Id GetActionType();
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    static void Process(const Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x2919330
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x29194c0
    void Destruct();
};

struct Denounce : Instance {
    static constexpr Simulation::Diplomacy::Id statement_type = 0x95fde458;
    explicit Denounce(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int, const Simulation::Diplomacy::AiStateInformation* = nullptr);
    static Simulation::Diplomacy::Id GetActionType();
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    static void Process(const Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x2919820
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x29199c0
    void Destruct();
};

struct Greeting : Instance {
    static constexpr Simulation::Diplomacy::Id statement_type = 0x7f2fc718;
    explicit Greeting(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int);
    static Instance Create(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int, Simulation::Diplomacy::Int);
    static void ToVariants(const Instance&, Simulation::Diplomacy::Fields&, const GameCore::Diplomacy::Session::Instance*);
    static void FromVariants(Instance&, const Simulation::Diplomacy::Fields&);
    static Instance MakeResponse(const Instance&, Simulation::Diplomacy::Id, Simulation::Diplomacy::Id, std::optional<Instance>);
    static Simulation::Diplomacy::Id GetActionType();
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    static void Process(const Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x291a5c0
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x291a6d0
    void Destruct();
};

struct Response : Instance {
    static constexpr Simulation::Diplomacy::Id statement_type = 0x07b76848;
    explicit Response(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int);
    static Simulation::Diplomacy::Id GetActionType();
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    static void Process(const Instance&, GameCore::Diplomacy::Session::Instance*);

public:
    // XP2 declaration 0x291c0a0
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x291c1e0
    void Destruct();
};

struct FirstMeeting : Instance {
    explicit FirstMeeting(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int);
    static Simulation::PlotCoord GetHospitalityCityLocation(const Instance&);
    static Simulation::Diplomacy::Id GetActionType();
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);

public:
    // XP2 declaration 0x291a180
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x291a3a0
    void Destruct();
};

struct Warning : Instance {
    explicit Warning(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int, Simulation::Diplomacy::Int, const Simulation::Diplomacy::AiStateInformation* = nullptr);
    static bool Registered(Simulation::Diplomacy::Id);
    static Simulation::Diplomacy::Id GetActionType(Simulation::Diplomacy::Id);
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    static void Process(const Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x291c7d0
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x291cb10
    void Destruct();
};

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Action {

struct SetDenounced : Instance {
    explicit SetDenounced(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled, const Simulation::Diplomacy::AiStateInformation* = nullptr);
    static bool IsValid(const Instance&, const Simulation::Diplomacy::ProposalEffects&);
    static void Process(const Instance&, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x290f010
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x290f040
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x290f390
    void Destruct();
};

struct SetPromise : Instance {
    static constexpr Simulation::Diplomacy::Id action_type = 0x7a5c1020;
    explicit SetPromise(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, Simulation::Diplomacy::Id promise, Simulation::Diplomacy::Int turn, bool refused);
    static bool IsValid();
    static bool TestProcess(std::vector<Simulation::Diplomacy::Id>*);
    static void Process(const Instance&, const GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x2910580
    void Destruct();
};

struct StatementResult : Instance {
    explicit StatementResult(Simulation::Diplomacy::Id);
    static Instance Create(const Simulation::Diplomacy::Fields&);
    static Instance Create(Simulation::Diplomacy::Id);
    static bool IsValid();
    static bool TestProcess(std::vector<Simulation::Diplomacy::Id>*);

public:
    // XP2 declaration 0x29110c0
    // XP2 declaration 0x29110f0
    void Destruct();
};

} // namespace GameCore::Diplomacy::Action

namespace Simulation::Diplomacy {

struct PromiseRule {
    Id type;
    Int cost, grievances_for_refusal, grievances_per_incursion = 0;
};

}

namespace GameCore::Diplomacy::Action {

struct SetFriend : GameCore::Diplomacy::Statement::ProposeAction {
    static constexpr Simulation::Diplomacy::Id statement_type = 0xc0b4a8bf, action_type = 0xc0b4a8bf;
    explicit SetFriend(Simulation::Diplomacy::Id);
    SetFriend(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static GameCore::Diplomacy::Statement::Instance Create(Simulation::Diplomacy::Id);
    static GameCore::Diplomacy::Statement::Instance Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static GameCore::Diplomacy::Action::Instance CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled, bool ignored);
    static void FromVariants(GameCore::Diplomacy::Statement::Instance&, const Simulation::Diplomacy::Fields&, std::span<const Simulation::Diplomacy::Id> wars = {});
    static void Register(Simulation::Diplomacy::StatementRegistry&);

public:
    // XP2 declaration 0x290f800
    static void Construct(GameCore::Diplomacy::Action::Types::Type eType);
    // XP2 declaration 0x290fb30
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290fc90
    void Destruct();
};

struct SetDelegation : GameCore::Diplomacy::Statement::ProposeAction {
    static constexpr Simulation::Diplomacy::Id statement_type = 0xcb570780, action_type = 0xc08d3473;
    explicit SetDelegation(Simulation::Diplomacy::Id);
    SetDelegation(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static GameCore::Diplomacy::Statement::Instance Create(Simulation::Diplomacy::Id);
    static GameCore::Diplomacy::Statement::Instance Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static GameCore::Diplomacy::Action::Instance CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled);
    static void FromVariants(GameCore::Diplomacy::Statement::Instance&, const Simulation::Diplomacy::Fields&, std::span<const Simulation::Diplomacy::Id> wars = {});
    static void Register(Simulation::Diplomacy::StatementRegistry&);

public:
    // XP2 declaration 0x290eb00
    static void Construct(GameCore::Diplomacy::Action::Types::Type eType);
    // XP2 declaration 0x290eea0
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290efd0
    void Destruct();
};

struct SetEmbassy : GameCore::Diplomacy::Statement::ProposeAction {
    static constexpr Simulation::Diplomacy::Id statement_type = 0x3ab7164c, action_type = 0xe7bac8f1;
    explicit SetEmbassy(Simulation::Diplomacy::Id);
    SetEmbassy(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static GameCore::Diplomacy::Statement::Instance Create(Simulation::Diplomacy::Id);
    static GameCore::Diplomacy::Statement::Instance Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static GameCore::Diplomacy::Action::Instance CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled);
    static void FromVariants(GameCore::Diplomacy::Statement::Instance&, const Simulation::Diplomacy::Fields&, std::span<const Simulation::Diplomacy::Id> wars = {});
    static void Register(Simulation::Diplomacy::StatementRegistry&);

public:
    // XP2 declaration 0x290f3b0
    static void Construct(GameCore::Diplomacy::Action::Types::Type eType);
    // XP2 declaration 0x290f3d0
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x290f400
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x290f6b0
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290f7e0
    void Destruct();
};

struct SetAllied : GameCore::Diplomacy::Statement::ProposeAction {
    static constexpr Simulation::Diplomacy::Id statement_type = 0x4e5674c5, action_type = 0xcae88246;
    explicit SetAllied(Simulation::Diplomacy::Id);
    SetAllied(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static GameCore::Diplomacy::Statement::Instance Create(Simulation::Diplomacy::Id);
    static GameCore::Diplomacy::Statement::Instance Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static GameCore::Diplomacy::Action::Instance CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled);
    static void FromVariants(GameCore::Diplomacy::Statement::Instance&, const Simulation::Diplomacy::Fields&, std::span<const Simulation::Diplomacy::Id> wars = {});
    static void Register(Simulation::Diplomacy::StatementRegistry&);

public:
    // XP2 declaration 0x290e900
    static void Construct(GameCore::Diplomacy::Action::Types::Type eType);
    // XP2 declaration 0x290e920
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x290e950
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x290e9b0
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290eae0
    void Destruct();
};

struct SetOpenBorders : GameCore::Diplomacy::Statement::ProposeAction {
    static constexpr Simulation::Diplomacy::Id statement_type = 0x2b27c6b5, action_type = 0xb4f9542d;
    explicit SetOpenBorders(Simulation::Diplomacy::Id);
    SetOpenBorders(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static GameCore::Diplomacy::Statement::Instance Create(Simulation::Diplomacy::Id);
    static GameCore::Diplomacy::Statement::Instance Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static GameCore::Diplomacy::Action::Instance CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled);
    static void FromVariants(GameCore::Diplomacy::Statement::Instance&, const Simulation::Diplomacy::Fields&, std::span<const Simulation::Diplomacy::Id> wars = {});
    static void Register(Simulation::Diplomacy::StatementRegistry&);

public:
    // XP2 declaration 0x290fcb0
    static void Construct(GameCore::Diplomacy::Action::Types::Type eType);
    // XP2 declaration 0x290fcd0
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x290fd00
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x2910000
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x2910130
    void Destruct();
};

struct RenewAlliance : GameCore::Diplomacy::Statement::ProposeAction {
    static constexpr Simulation::Diplomacy::Id statement_type = 0x0f46727f, action_type = 0x0f46727f;
    explicit RenewAlliance(Simulation::Diplomacy::Id);
    RenewAlliance(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static GameCore::Diplomacy::Statement::Instance Create(Simulation::Diplomacy::Id);
    static GameCore::Diplomacy::Statement::Instance Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static GameCore::Diplomacy::Action::Instance CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled);
    static void FromVariants(GameCore::Diplomacy::Statement::Instance&, const Simulation::Diplomacy::Fields&, std::span<const Simulation::Diplomacy::Id> wars = {});
    static void Register(Simulation::Diplomacy::StatementRegistry&);

public:
    // XP2 declaration 0x290e450
    static void Construct(GameCore::Diplomacy::Action::Types::Type eType);
    // XP2 declaration 0x290e470
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x290e4a0
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x290e770
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290e8e0
    void Destruct();
};

} // namespace GameCore::Diplomacy::Action

namespace Simulation::Diplomacy {

// The world holds the shared treaties, player treasuries, visibility and reports.
// Costs are resolved whole gold. Response and result callbacks are external.
struct ProposalEffects {
    WarContext& world;
    std::optional<Int> delegation_cost{}, embassy_cost{}, open_borders_cost{};
    std::function<Int(const GameCore::Diplomacy::Action::Instance&, Int sender)> response{};
    std::function<void(const GameCore::Diplomacy::Action::Instance&, Int other, Int result)> result{};
    std::function<bool(Int from, Id action, Int to)> valid_action{};
    std::map<Int, std::vector<std::optional<Int>>> alliance_actions{};

    std::optional<Int> grievances_for_denouncement{};
    std::function<void(Int from, Int to)> denounced{};
    std::vector<PromiseRule> promise_rules{};
    Int broken_promise_multiplier = 100;
    std::map<Int, GameCore::Player::Congress*> congress{};
    std::function<void(Int from, Int to, Id promise)> make_promise{};
    std::function<void(Int from, Int to, Id promise, bool refused)> log_promise{};

    bool ValidDelegation(const GameCore::Diplomacy::Action::Instance&) const;
    bool ValidEmbassy() const;
    bool ValidFriend(const GameCore::Diplomacy::Action::Instance&) const;
    bool ValidOpenBorders(const GameCore::Diplomacy::Action::Instance&) const;
    bool ValidRenewal(const GameCore::Diplomacy::Action::Instance&) const;
    bool ValidAllied() const;
    void SetDelegation(const GameCore::Diplomacy::Action::Instance&, GameCore::Diplomacy::Manager&) const;
    void SetEmbassy(const GameCore::Diplomacy::Action::Instance&, GameCore::Diplomacy::Manager&) const;
    void SetFriend(const GameCore::Diplomacy::Action::Instance&, GameCore::Diplomacy::Manager&) const;
    void SetOpenBorders(const GameCore::Diplomacy::Action::Instance&, GameCore::Diplomacy::Manager&) const;
    void Renew(const GameCore::Diplomacy::Action::Instance&, GameCore::Diplomacy::Manager&) const;
    void SetAllied() const;
};

// Bind this to Manager::meetings for first-contact gameplay. Capital lookup
// returns a plot index or no city. Other statement and action handlers stay
// with the caller, including the result of any other statement type.
struct MeetingEffects {
    const GameCore::Map::IInstance& map;
    GameCore::Map::Player::Visibility::Manager& visibility;
    std::map<Int, GameCore::Player::Diplomacy*> players;
    std::function<std::optional<Int>(Int)> capital;
    std::function<void(Id, const Fields&)> report{};
    std::function<void(const GameCore::Diplomacy::Statement::Instance&)> other_result{};

    void ProcessMeeting(const GameCore::Diplomacy::Statement::Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&) const;
    void ProcessResult(const GameCore::Diplomacy::Action::Instance&) const;
    void ProcessMeetingResult(const GameCore::Diplomacy::Statement::Instance&) const;
    void SendResultAction(const GameCore::Diplomacy::Statement::Instance&, GameCore::Diplomacy::Manager&) const;
};

} // namespace Simulation::Diplomacy

namespace GameCore::Messages {

struct DiplomacyStatement {
    static constexpr Simulation::Messages::Hash type = 0xa4172391;
    Simulation::Messages::Id from = -1, to = -1;
    Simulation::Diplomacy::Fields fields{};

    DiplomacyStatement();
    DiplomacyStatement(Simulation::Messages::Id, Simulation::Messages::Id, const Simulation::Diplomacy::Fields&);
    explicit DiplomacyStatement(const GameCore::Diplomacy::Statement::Instance&);
    void Init(Simulation::Messages::Id, Simulation::Messages::Id, const Simulation::Diplomacy::Fields&);
    void Init(const GameCore::Diplomacy::Statement::Instance&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<DiplomacyStatement> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(GameCore::Diplomacy::Manager&) const;

public:
    // XP2 declaration 0x2917d30
    // XP2 declaration 0x2d23030
    void Destruct();
    // XP2 declaration 0x2d22fb0
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

struct DiplomacyAction {
    static constexpr Simulation::Messages::Hash type = 0xa797ad1c;
    Simulation::Messages::Id from = -1, to = -1;
    Simulation::Diplomacy::ActionFields fields{};

    DiplomacyAction();
    DiplomacyAction(Simulation::Messages::Id, Simulation::Messages::Id, const Simulation::Diplomacy::ActionFields&);
    explicit DiplomacyAction(const GameCore::Diplomacy::Action::Instance&);
    void Init(Simulation::Messages::Id, Simulation::Messages::Id, const Simulation::Diplomacy::ActionFields&);
    void Init(const GameCore::Diplomacy::Action::Instance&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<DiplomacyAction> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(GameCore::Diplomacy::Manager&, GameCore::Phase::Processor&, Simulation::TurnEffects&) const;

public:
    // XP2 declaration 0x29155b0
    // XP2 declaration 0x2d224c0
    void Destruct();
    // XP2 declaration 0x2d22440
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

struct DiplomacySession {
    static constexpr Simulation::Messages::Hash type = 0x08a6cf5f;
    Simulation::Messages::Hash id = UINT32_MAX, command = 0x3dc84696;
    Simulation::Messages::Id actor = -1;
    Simulation::Diplomacy::Fields parameters{}, statement{};

    DiplomacySession();
    explicit DiplomacySession(Simulation::Messages::Hash);
    DiplomacySession(Simulation::Messages::Hash, Simulation::Messages::Hash, Simulation::Messages::Id);
    DiplomacySession(Simulation::Messages::Hash, const GameCore::Diplomacy::Statement::Instance&);
    void Init(Simulation::Messages::Hash, Simulation::Messages::Hash, Simulation::Messages::Id);
    void Init(Simulation::Messages::Hash, const GameCore::Diplomacy::Statement::Instance&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<DiplomacySession> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(GameCore::Diplomacy::Manager&, GameCore::Phase::Processor&, Simulation::TurnEffects&) const;

public:
    // XP2 declaration 0x2917d60
    // XP2 declaration 0x2d22cd0
    void Destruct();
    // XP2 declaration 0x2d22c30
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

namespace Simulation::Messages {

// Bind after Initialize. The queue and gameplay owners must outlive dispatch.
// Loopback connects outbound requests to the same queue for local simulation.
void BindDiplomacy(Manager&, GameCore::Diplomacy::Manager&, GameCore::Phase::Processor&, TurnEffects&, bool loopback = true);

} // namespace Simulation::Messages
