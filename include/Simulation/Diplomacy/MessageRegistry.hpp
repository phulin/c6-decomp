#pragma once

#include "Data/VariantKeys.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"

#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace Simulation { class TurnEffects; }
namespace Simulation::Messages { class Manager; }
namespace Simulation::Diplomacy { struct Notice; }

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
