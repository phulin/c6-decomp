#pragma once

#include "c6/deals.hpp"
#include "c6/diplomacy.hpp"
#include "c6/messages.hpp"

namespace c6::deal_messages {

using deals::Int;
using deals::Id;

enum class Action : Int {
    none, accepted, rejected, adjusted, proposed, demanded, equalize, inspect, closed,
    pending, equalize_failed, gifted, rejected_permanent
};

void WriteAction(std::ostream&, Action);
Action ReadAction(std::istream&);
void WriteItemType(std::ostream&, Id);
Id ReadItemType(std::istream&);
Id GetResourceTypeHash(const plot_yield::Definitions&, Id);
std::ostream& WriteDeal(std::ostream&, const deals::Instance&);
std::istream& ReadDeal(std::istream&, deals::Instance&);

struct DiplomacyDeal {
    static constexpr Id type = 0xf06250e4;
    std::string_view name;
    Action action = Action::none;
    Int from = -1, to = -1;
    deals::Instance proposal;

    explicit DiplomacyDeal(deals::Context&);
    DiplomacyDeal(Action, Int, Int, const deals::Instance&);
    void Init(Action, Int, Int, const deals::Instance&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<DiplomacyDeal> CreateMessage(deals::Context&);
    [[nodiscard]] bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(diplomacy::Manager&, deals::Manager&, Processor&, TurnEffects&) const;

#if 0 // XP2 scaffold
// GameCore::Messages::DiplomacyDeal
public:
    // XP2 declaration 0x2c76110
    // XP2 declaration 0x2d227b0
    virtual ~DiplomacyDeal();  // virtual slot 0
protected:
    // XP2 declaration 0x2d22730
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
};

void Bind(messages::Context&, diplomacy::Manager&, deals::Manager&);

inline constexpr Id make_deal = 0x84e9dc8a, make_demand = 0x134ca13e;
inline bool IsDeal(Id type) { return type == make_deal || type == make_demand; }

struct MakeDeal : diplomacy::Statement {
    explicit MakeDeal(Id);
    static diplomacy::Statement Create(Id);
    static diplomacy::Statement Create(Id, Int from, Int to);
    static Id GetActionType();
    static bool IsValid();
    static void SendNotification(const diplomacy::Statement&, const diplomacy::Session*, bool delivered,
                                 diplomacy::Manager&);
};

struct MakeDemand : MakeDeal {
    explicit MakeDemand(Id);
    static diplomacy::Statement Create(Id);
    static diplomacy::Statement Create(Id, Int from, Int to);
    static void Register(diplomacy::StatementRegistry&);

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::MakeDemand
public:
    // XP2 declaration 0x291b460
    virtual ~MakeDemand();  // virtual slot 0
#endif // XP2 scaffold
};

void ToVariants(const deals::Instance&, diplomacy::DealFields&);
void FromVariants(deals::Instance&, const diplomacy::DealFields&);
void PrepareDealFromStatement(diplomacy::Manager&, deals::Manager&, Int, Int, const diplomacy::DealFields&);
void SetDeal(diplomacy::Statement&, const deals::Instance&);
Action GetDealAction(const diplomacy::Statement&);
void SetDealAction(diplomacy::Statement&, Action);
void SetRespondingToDealAction(diplomacy::Statement&, Action);
void SetResponse(diplomacy::Statement&, Action, Action, const deals::Instance&, const diplomacy::Manager&);
diplomacy::Statement MakeResponse(const diplomacy::Statement&, Action, Action, const deals::Instance&,
                                  const diplomacy::Manager&);
diplomacy::Statement CreateDeal(Int, Int, const deals::Instance&, Action, Action);
diplomacy::Statement CreateDemand(Int, Int, const deals::Instance&, Action, Action);
void Process(const diplomacy::Statement&, const diplomacy::Session*, diplomacy::Manager&, deals::Manager&);

// Optional overrides for external statement construction.
// These calls borrow the working deal for the duration of the call only.
struct Statements {
    using Statement = diplomacy::Statement;
    std::function<std::optional<Statement>(Id type, Int from, Int to, const deals::Instance&,
                                           Action, Action)> create;
    std::function<std::optional<Statement>(const Statement&, Action, Action,
                                           const deals::Instance&)> make_response;
    std::function<void(Statement&, Action, Action, const deals::Instance&)> set_response;
};

struct Requests {
    messages::Context& messages;
    diplomacy::Manager& diplomacy;
    deals::Manager& deals;
    Statements statements{};

    Int SendWorkingDeal(Action, Int from, Int to, Action responding_to = Action::none) const;
};

struct Cache {
    const Requests& requests;
    deals::Instance* GetWorkingDeal(deals::Direction, Int first, Int second) const;
    void CopyIncomingToOutgoingWorkingDeal(Int first, Int second) const;
    Int SendWorkingDeal(Action, Int from, Int to, Action responding_to = Action::none) const;
    void ClearWorkingDeal(deals::Direction, Int first, Int second) const;

#if 0 // XP2 scaffold
// GameCore::Cache::Diplomacy::Deal::Manager
public:
    // XP2 declaration 0x27228f0
    static void Initialize();
    // XP2 declaration 0x2722900
    static void Uninitialize();
    // XP2 declaration 0x2722910
    static const GameCore::Cache::Diplomacy::Deal::DealArray & GetPlayerDeals(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2722950
    static GameCore::Cache::Diplomacy::Deal::DealRef CreateDeal(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2722960
    static GameCore::Cache::Diplomacy::Deal::ItemRef CreateDealItem(GameCore::Diplomacy::Deal::Item::Types eType);
    // XP2 declaration 0x2722970
    static void GetPossibleDealItems(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::Deal::Item::Types eType, GameCore::Cache::Diplomacy::Deal::ItemArray & kItems);
    // XP2 declaration 0x2722990
    static bool ViewPendingDeal(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer);
#endif // XP2 scaffold
};

} // namespace c6::deal_messages

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Diplomacy::Statement::MakeDeal
namespace GameCore::Diplomacy::Statement {
class MakeDeal : public GameCore::Diplomacy::Statement::Instance {
public:
    // XP2 declaration 0x291b2b0
    // XP2 declaration 0x291b2e0
    virtual ~MakeDeal();  // virtual slot 0
    // XP2 declaration 0x291afc0
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;  // virtual slot 9
    // No separate body
    GameCore::Diplomacy::Deal::ProposalAction GetRespondingToDealAction() const;
    // XP2 declaration 0x2722de0  stock game-access
    const Data::TypedVariantVectorMap & GetDealData() const;
protected:
    Data::TypedVariantVectorMap m_kDeal;  // offset 0x38
    GameCore::Diplomacy::Deal::ProposalAction m_eAction;  // offset 0x80
    GameCore::Diplomacy::Deal::ProposalAction m_eRespondingToAction;  // offset 0x84
};
}
#endif // XP2 scaffold
