#pragma once

#include "GameCore/Messages/BaseMessage.hpp"

#include "Localization/String.hpp"

#include "XP2/Types.hpp"

#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "Data/VariantKeys.hpp"
#include "GameCore/Diplomacy/Statement/DeclareFriend.hpp"
#include "GameCore/Diplomacy/Statement/Delegation.hpp"
#include "GameCore/Diplomacy/Statement/Embassy.hpp"
#include "GameCore/Diplomacy/Statement/MakeAlliance.hpp"
#include "GameCore/Diplomacy/Statement/OpenBorders.hpp"
#include "GameCore/Diplomacy/Statement/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"

namespace GameCore::Map::Player::Visibility { struct Manager; }

namespace Simulation::Diplomacy {

inline constexpr Id close_command = 0x1baabc8b, restore_command = 0x476d2e1a;
inline constexpr Id statement_result = 0x6ecb4120;
inline constexpr Id initial = 0x7e9d1c4a, positive = 0x7332f7d6;

using Simulation::VariantKeys;
using ActionFactory = std::unique_ptr<GameCore::Diplomacy::Action::Instance> (*)(GameCore::Diplomacy::Action::Types::Type);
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
std::unique_ptr<GameCore::Diplomacy::Statement::Instance> CreateStatement(Id, const StatementRegistry& = StockStatements());
std::unique_ptr<GameCore::Diplomacy::Statement::Instance> CreateNoticeStatement(const Fields&, std::span<const Id> wars = {});
Int NoticeSender(const Fields&);
Int NoticeRecipient(const Fields&);
Int NoticeOtherPlayer(const Fields&, Int owner);
void ActivateStatement(const Fields&, Messages::Manager&, Int local, std::span<const Id> wars = {});
void ActivateNotice(Notice&, const Fields&, const GameCore::Diplomacy::Manager&, Messages::Manager&, bool paused);
std::unique_ptr<GameCore::Diplomacy::Statement::Instance> CreateStatement(Id, Int from, Int to, const AiStateInformation* = nullptr);
std::optional<Simulation::Diplomacy::ActionValue> CreateAction(const ActionFields&, std::span<const Id> wars = {});
std::optional<Simulation::Diplomacy::ActionValue> CreateAction(Id);
std::optional<Simulation::Diplomacy::ActionValue> CreateAction(Id, Int from, Int to);

void ProcessBase(const GameCore::Diplomacy::Statement::Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&,
                 const std::function<void(Id, const Fields&)>& report);

}

namespace GameCore::Diplomacy::Statement {

struct Defeat : Instance {
    ~Defeat() override;
    static constexpr Simulation::Diplomacy::Id statement_type = 0x07ad627c;
    explicit Defeat(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    static Defeat Create(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int, const Simulation::Diplomacy::AiStateInformation* = nullptr);
    static Simulation::Diplomacy::Id GetActionType();
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    static void Process(const Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x2919330
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const override;
};

struct Denounce : Instance {
    ~Denounce() override;
    static constexpr Simulation::Diplomacy::Id statement_type = 0x95fde458;
    explicit Denounce(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    static Denounce Create(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int, const Simulation::Diplomacy::AiStateInformation* = nullptr);
    static Simulation::Diplomacy::Id GetActionType();
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    static void Process(const Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x2919820
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const override;
};

struct Greeting : Instance {
    void ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id>) override;
    ~Greeting() override;
    static constexpr Simulation::Diplomacy::Id statement_type = 0x7f2fc718;
    explicit Greeting(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    static Greeting Create(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int);
    static Greeting Create(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int, Simulation::Diplomacy::Int);
    static void ToVariants(const Instance&, Simulation::Diplomacy::Fields&, const GameCore::Diplomacy::Session::Instance*);
    static void FromVariants(Instance&, const Simulation::Diplomacy::Fields&);
    static std::unique_ptr<Instance> MakeResponse(const Instance&, Simulation::Diplomacy::Id, Simulation::Diplomacy::Id, std::unique_ptr<Instance>);
    static Simulation::Diplomacy::Id GetActionType();
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    static void Process(const Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x291a5c0
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const override;
};

struct Response : Instance {
    ~Response() override;
    static constexpr Simulation::Diplomacy::Id statement_type = 0x07b76848;
    using Instance::Instance;
    explicit Response(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    static Response Create(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int);
    static Simulation::Diplomacy::Id GetActionType();
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    static void Process(const Instance&, GameCore::Diplomacy::Session::Instance*);

public:
    // XP2 declaration 0x291c0a0
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const override;
};

struct FirstMeeting : Instance {
    void ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id>) override;
    ~FirstMeeting() override;
    using Instance::Instance;
    explicit FirstMeeting(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    static FirstMeeting Create(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int);
    static Simulation::PlotCoord GetHospitalityCityLocation(const Instance&);
    static Simulation::Diplomacy::Id GetActionType();
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);

public:
    // XP2 declaration 0x291a180
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const override;
};

struct Warning : Instance {
    ~Warning() override;
    explicit Warning(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    static Warning Create(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int, Simulation::Diplomacy::Int, const Simulation::Diplomacy::AiStateInformation* = nullptr);
    static bool Registered(Simulation::Diplomacy::Id);
    static Simulation::Diplomacy::Id GetActionType(Simulation::Diplomacy::Id);
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    static void Process(const Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x291c7d0
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const override;
};

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Action {

struct SetDenounced : Instance {
    bool m_bState = false;
    ~SetDenounced() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    explicit SetDenounced(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Types::Type);
    static Simulation::Diplomacy::ActionValue Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled, const Simulation::Diplomacy::AiStateInformation* = nullptr);
    static bool IsValid(const Simulation::Diplomacy::ActionValue&, const Simulation::Diplomacy::ProposalEffects&);
    static void Process(const Simulation::Diplomacy::ActionValue&, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x290f010
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    void ToVariants(::Data::TypedVariantMap&) const override;
    // XP2 declaration 0x290f040
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    void FromVariants(const ::Data::TypedVariantMap&) override;
};

struct SetPromise : Instance {
    GameCore::PromiseTypes m_ePromiseType = static_cast<GameCore::PromiseTypes>(-1);
    int m_iTurnPromiseMade = -1;
    bool m_bPromiseTurnedDown = false;
    ~SetPromise() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    static constexpr Simulation::Diplomacy::Id action_type = 0x7a5c1020;
    explicit SetPromise(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Types::Type);
    static Simulation::Diplomacy::ActionValue Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, Simulation::Diplomacy::Id promise, Simulation::Diplomacy::Int turn, bool refused);
    static bool IsValid();
    static bool TestProcess(std::vector<Simulation::Diplomacy::Id>*);
    static void Process(const Simulation::Diplomacy::ActionValue&, const GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);
};

struct StatementResult : Instance {
    Simulation::Diplomacy::Fields result{};
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    explicit StatementResult(Simulation::Diplomacy::Id);
    static Simulation::Diplomacy::ActionValue Create(const Simulation::Diplomacy::Fields&);
    static std::unique_ptr<Instance> Create(Types::Type);
    static bool IsValid();
    static bool TestProcess(std::vector<Simulation::Diplomacy::Id>*);

public:
    // XP2 declaration 0x29110c0
    // XP2 declaration 0x29110f0
    ~StatementResult() override;
};

} // namespace GameCore::Diplomacy::Action

namespace Simulation::Diplomacy {

struct PromiseRule {
    Id type;
    Int cost, grievances_for_refusal, grievances_per_incursion = 0;
};

}

namespace GameCore::Diplomacy::Action {

struct SetFriend : Instance {
    static constexpr Simulation::Diplomacy::Id action_type = 0xc0b4a8bf;
    bool m_bState = false;
    bool m_bStopAsking = false;

    explicit SetFriend(Types::Type);
    ~SetFriend() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    static std::unique_ptr<Instance> Create(Types::Type);
    static Simulation::Diplomacy::ActionValue CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled, bool ignored);
};

struct SetDelegation : Instance {
    static constexpr Simulation::Diplomacy::Id action_type = 0xc08d3473;
    bool m_bState = false;

    explicit SetDelegation(Types::Type);
    ~SetDelegation() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    static std::unique_ptr<Instance> Create(Types::Type);
    static Simulation::Diplomacy::ActionValue CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled);
};

struct SetEmbassy : Instance {
    static constexpr Simulation::Diplomacy::Id action_type = 0xe7bac8f1;
    bool m_bState = false;

    explicit SetEmbassy(Types::Type);
    ~SetEmbassy() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    static std::unique_ptr<Instance> Create(Types::Type);
    static Simulation::Diplomacy::ActionValue CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled);

    // XP2 declaration 0x290f3d0
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    void ToVariants(::Data::TypedVariantMap&) const override;
    // XP2 declaration 0x290f400
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    void FromVariants(const ::Data::TypedVariantMap&) override;
};

struct SetAllied : Instance {
    static constexpr Simulation::Diplomacy::Id action_type = 0xcae88246;
    bool m_bState = false;

    explicit SetAllied(Types::Type);
    ~SetAllied() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    static std::unique_ptr<Instance> Create(Types::Type);
    static Simulation::Diplomacy::ActionValue CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled);

    // XP2 declaration 0x290e920
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    void ToVariants(::Data::TypedVariantMap&) const override;
    // XP2 declaration 0x290e950
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    void FromVariants(const ::Data::TypedVariantMap&) override;
};

struct SetOpenBorders : Instance {
    static constexpr Simulation::Diplomacy::Id action_type = 0xb4f9542d;
    bool m_bState = false;

    explicit SetOpenBorders(Types::Type);
    ~SetOpenBorders() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    static std::unique_ptr<Instance> Create(Types::Type);
    static Simulation::Diplomacy::ActionValue CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled);

    // XP2 declaration 0x290fcd0
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    void ToVariants(::Data::TypedVariantMap&) const override;
    // XP2 declaration 0x290fd00
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    void FromVariants(const ::Data::TypedVariantMap&) override;
};

struct RenewAlliance : Instance {
    static constexpr Simulation::Diplomacy::Id action_type = 0x0f46727f;
    bool m_bState = false;

    explicit RenewAlliance(Types::Type);
    ~RenewAlliance() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    static std::unique_ptr<Instance> Create(Types::Type);
    static Simulation::Diplomacy::ActionValue CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled);

    // XP2 declaration 0x290e470
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    void ToVariants(::Data::TypedVariantMap&) const override;
    // XP2 declaration 0x290e4a0
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    void FromVariants(const ::Data::TypedVariantMap&) override;
};

} // namespace GameCore::Diplomacy::Action

namespace Simulation::Diplomacy {

// The world holds the shared treaties, player treasuries, visibility and reports.
// Costs are resolved whole gold. Response and result callbacks are external.
struct ProposalEffects {
    WarContext& world;
    std::optional<Int> delegation_cost{}, embassy_cost{}, open_borders_cost{};
    std::function<Int(const Simulation::Diplomacy::ActionValue&, Int sender)> response{};
    std::function<void(const Simulation::Diplomacy::ActionValue&, Int other, Int result)> result{};
    std::function<bool(Int from, Id action, Int to)> valid_action{};
    std::map<Int, std::vector<std::optional<Int>>> alliance_actions{};

    std::optional<Int> grievances_for_denouncement{};
    std::function<void(Int from, Int to)> denounced{};
    std::vector<PromiseRule> promise_rules{};
    Int broken_promise_multiplier = 100;
    std::map<Int, GameCore::Player::Congress*> congress{};
    std::function<void(Int from, Int to, Id promise)> make_promise{};
    std::function<void(Int from, Int to, Id promise, bool refused)> log_promise{};

    bool ValidDelegation(const Simulation::Diplomacy::ActionValue&) const;
    bool ValidEmbassy() const;
    bool ValidFriend(const Simulation::Diplomacy::ActionValue&) const;
    bool ValidOpenBorders(const Simulation::Diplomacy::ActionValue&) const;
    bool ValidRenewal(const Simulation::Diplomacy::ActionValue&) const;
    bool ValidAllied() const;
    void SetDelegation(const Simulation::Diplomacy::ActionValue&, GameCore::Diplomacy::Manager&) const;
    void SetEmbassy(const Simulation::Diplomacy::ActionValue&, GameCore::Diplomacy::Manager&) const;
    void SetFriend(const Simulation::Diplomacy::ActionValue&, GameCore::Diplomacy::Manager&) const;
    void SetOpenBorders(const Simulation::Diplomacy::ActionValue&, GameCore::Diplomacy::Manager&) const;
    void Renew(const Simulation::Diplomacy::ActionValue&, GameCore::Diplomacy::Manager&) const;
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
    void ProcessResult(const Simulation::Diplomacy::ActionValue&) const;
    void ProcessMeetingResult(const GameCore::Diplomacy::Statement::Instance&) const;
    void SendResultAction(const GameCore::Diplomacy::Statement::Instance&, GameCore::Diplomacy::Manager&) const;
};

} // namespace Simulation::Diplomacy

namespace GameCore::Messages {

struct DiplomacyStatement : BaseMessage {
    static constexpr Simulation::Messages::Hash type = 0xa4172391;
    Simulation::Messages::Id from = -1, to = -1;
    Simulation::Diplomacy::Fields fields{};

    DiplomacyStatement();
    DiplomacyStatement(Simulation::Messages::Id, Simulation::Messages::Id, const Simulation::Diplomacy::Fields&);
    explicit DiplomacyStatement(const GameCore::Diplomacy::Statement::Instance&);
    void Init(Simulation::Messages::Id, Simulation::Messages::Id, const Simulation::Diplomacy::Fields&);
    void Init(const GameCore::Diplomacy::Statement::Instance&);
    static const char* GetInstanceName();
    [[nodiscard]] BaseMessage* CreateMessage() override;
    bool GetUnreadiesTurn() const override;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(GameCore::Diplomacy::Manager&) const;

public:
    ~DiplomacyStatement() override;
    // XP2 declaration 0x2d22fb0
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

struct DiplomacyAction : BaseMessage {
    static constexpr Simulation::Messages::Hash type = 0xa797ad1c;
    Simulation::Messages::Id from = -1, to = -1;
    Simulation::Diplomacy::ActionFields fields{};

    DiplomacyAction();
    DiplomacyAction(Simulation::Messages::Id, Simulation::Messages::Id, const Simulation::Diplomacy::ActionFields&);
    explicit DiplomacyAction(const Simulation::Diplomacy::ActionValue&);
    void Init(Simulation::Messages::Id, Simulation::Messages::Id, const Simulation::Diplomacy::ActionFields&);
    void Init(const Simulation::Diplomacy::ActionValue&);
    static const char* GetInstanceName();
    [[nodiscard]] BaseMessage* CreateMessage() override;
    bool GetUnreadiesTurn() const override;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(GameCore::Diplomacy::Manager&, GameCore::Phase::Processor&, Simulation::TurnEffects&) const;

public:
    ~DiplomacyAction() override;
    // XP2 declaration 0x2d22440
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

struct DiplomacySession : BaseMessage {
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
    static const char* GetInstanceName();
    [[nodiscard]] BaseMessage* CreateMessage() override;
    bool GetUnreadiesTurn() const override;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(GameCore::Diplomacy::Manager&, GameCore::Phase::Processor&, Simulation::TurnEffects&) const;

public:
    ~DiplomacySession() override;
    // XP2 declaration 0x2d22c30
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

namespace Simulation::Messages {

// Bind after Initialize. The queue and gameplay owners must outlive dispatch.
// Loopback connects outbound requests to the same queue for local simulation.
void BindDiplomacy(Manager&, GameCore::Diplomacy::Manager&, GameCore::Phase::Processor&, TurnEffects&, bool loopback = true);

} // namespace Simulation::Messages
