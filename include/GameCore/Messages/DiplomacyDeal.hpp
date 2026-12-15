#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"

#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace Simulation::DealMessages {

using Deals::Int;
using Deals::Id;

enum class Action : Int {
    none, accepted, rejected, adjusted, proposed, demanded, equalize, inspect, closed,
    pending, equalize_failed, gifted, rejected_permanent
};

void WriteAction(std::ostream&, Action);
Action ReadAction(std::istream&);
void WriteItemType(std::ostream&, Id);
Id ReadItemType(std::istream&);
Id GetResourceTypeHash(const GameCore::AI::ValueManager&, Id);
std::ostream& WriteDeal(std::ostream&, const GameCore::Diplomacy::Deal::Instance&);
std::istream& ReadDeal(std::istream&, GameCore::Diplomacy::Deal::Instance&);

}

namespace GameCore::Messages {

struct DiplomacyDeal {
    static constexpr Simulation::DealMessages::Id type = 0xf06250e4;
    std::string_view name;
    Simulation::DealMessages::Action action = Simulation::DealMessages::Action::none;
    Simulation::DealMessages::Int from = -1, to = -1;
    GameCore::Diplomacy::Deal::Instance proposal;

    explicit DiplomacyDeal(Simulation::Deals::Context&);
    DiplomacyDeal(Simulation::DealMessages::Action, Simulation::DealMessages::Int, Simulation::DealMessages::Int, const GameCore::Diplomacy::Deal::Instance&);
    void Init(Simulation::DealMessages::Action, Simulation::DealMessages::Int, Simulation::DealMessages::Int, const GameCore::Diplomacy::Deal::Instance&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<DiplomacyDeal> CreateMessage(Simulation::Deals::Context&);
    [[nodiscard]] bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(GameCore::Diplomacy::Manager&, GameCore::Diplomacy::Deal::Manager&, GameCore::Phase::Processor&, Simulation::TurnEffects&) const;

public:
    // XP2 declaration 0x2c76110
    // XP2 declaration 0x2d227b0
    void Destruct();
    // XP2 declaration 0x2d22730
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

namespace Simulation::DealMessages {

void Bind(GameCore::Exports::Context&, GameCore::Diplomacy::Manager&, GameCore::Diplomacy::Deal::Manager&);

inline constexpr Id make_deal = 0x84e9dc8a, make_demand = 0x134ca13e;
inline bool IsDeal(Id type) { return type == make_deal || type == make_demand; }

}

namespace GameCore::Diplomacy::Statement {

struct MakeDeal : Instance {
    void ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id>) override {
        DealFromVariants(fields);
    }
    explicit MakeDeal(Simulation::DealMessages::Id);
    static std::unique_ptr<Instance> Create(Simulation::DealMessages::Id);
    static Instance Create(Simulation::DealMessages::Id, Simulation::DealMessages::Int from, Simulation::DealMessages::Int to);
    static Simulation::DealMessages::Id GetActionType();
    static bool IsValid();
    static void SendNotification(const Instance&, const GameCore::Diplomacy::Session::Instance*, bool delivered,
                                 GameCore::Diplomacy::Manager&);

public:
    // XP2 declaration 0x291afc0
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x291b2b0
    // XP2 declaration 0x291b2e0
    void Destruct();
};

struct MakeDemand : MakeDeal {
    ~MakeDemand() override;
    explicit MakeDemand(Simulation::DealMessages::Id);
    static std::unique_ptr<Instance> Create(Simulation::DealMessages::Id);
    static Instance Create(Simulation::DealMessages::Id, Simulation::DealMessages::Int from, Simulation::DealMessages::Int to);
    static void Register(Simulation::Diplomacy::StatementRegistry&);
};

} // namespace GameCore::Diplomacy::Statement

namespace Simulation::DealMessages {

void ToVariants(const GameCore::Diplomacy::Deal::Instance&, Diplomacy::DealFields&);
void FromVariants(GameCore::Diplomacy::Deal::Instance&, const Diplomacy::DealFields&);
void PrepareDealFromStatement(GameCore::Diplomacy::Manager&, GameCore::Diplomacy::Deal::Manager&, Int, Int, const Diplomacy::DealFields&);
void SetDeal(GameCore::Diplomacy::Statement::Instance&, const GameCore::Diplomacy::Deal::Instance&);
const Diplomacy::DealFields& GetDealData(const GameCore::Diplomacy::Statement::Instance&);
Action GetDealAction(const GameCore::Diplomacy::Statement::Instance&);
void SetDealAction(GameCore::Diplomacy::Statement::Instance&, Action);
void SetRespondingToDealAction(GameCore::Diplomacy::Statement::Instance&, Action);
void SetResponse(GameCore::Diplomacy::Statement::Instance&, Action, Action, const GameCore::Diplomacy::Deal::Instance&, const GameCore::Diplomacy::Manager&);
GameCore::Diplomacy::Statement::Instance MakeResponse(const GameCore::Diplomacy::Statement::Instance&, Action, Action, const GameCore::Diplomacy::Deal::Instance&,
                                  const GameCore::Diplomacy::Manager&);
GameCore::Diplomacy::Statement::Instance CreateDeal(Int, Int, const GameCore::Diplomacy::Deal::Instance&, Action, Action);
GameCore::Diplomacy::Statement::Instance CreateDemand(Int, Int, const GameCore::Diplomacy::Deal::Instance&, Action, Action);
void Process(const GameCore::Diplomacy::Statement::Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, GameCore::Diplomacy::Deal::Manager&);

// Optional overrides for external statement construction.
// These calls borrow the working deal for the duration of the call only.
struct Statements {
    using Statement = GameCore::Diplomacy::Statement::Instance;
    std::function<std::optional<Statement>(Id type, Int from, Int to, const GameCore::Diplomacy::Deal::Instance&,
                                           Action, Action)> create;
    std::function<std::optional<Statement>(const Statement&, Action, Action,
                                           const GameCore::Diplomacy::Deal::Instance&)> make_response;
    std::function<void(Statement&, Action, Action, const GameCore::Diplomacy::Deal::Instance&)> set_response;
};

struct Requests {
    GameCore::Exports::Context& messages;
    GameCore::Diplomacy::Manager& diplomacy;
    GameCore::Diplomacy::Deal::Manager& deals;
    Statements statements{};

    Int SendWorkingDeal(Action, Int from, Int to, Action responding_to = Action::none) const;
};

}

namespace GameCore::Cache::Diplomacy::Deal {

struct Manager {
    const Simulation::DealMessages::Requests& requests;
    GameCore::Diplomacy::Deal::Instance* GetWorkingDeal(Simulation::Deals::Direction, Simulation::DealMessages::Int first, Simulation::DealMessages::Int second) const;
    void CopyIncomingToOutgoingWorkingDeal(Simulation::DealMessages::Int first, Simulation::DealMessages::Int second) const;
    Simulation::DealMessages::Int SendWorkingDeal(Simulation::DealMessages::Action, Simulation::DealMessages::Int from, Simulation::DealMessages::Int to, Simulation::DealMessages::Action responding_to = Simulation::DealMessages::Action::none) const;
    void ClearWorkingDeal(Simulation::Deals::Direction, Simulation::DealMessages::Int first, Simulation::DealMessages::Int second) const;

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
};

} // namespace GameCore::Cache::Diplomacy::Deal
