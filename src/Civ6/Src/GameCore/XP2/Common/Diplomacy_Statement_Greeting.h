#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Diplomacy::Session { class Instance; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Statement {

class Greeting : public GameCore::Diplomacy::Statement::Instance {
public:
    // XP2 declaration 0x291a3e0
    virtual void Process(GameCore::Diplomacy::Session::Instance * pkSession);
    // XP2 declaration 0x291a590
    virtual GameCore::Diplomacy::Action::Types::Type GetActionType() const;
    // XP2 declaration 0x291a5a0
    virtual bool ActionRequiresResponse() const;
    // XP2 declaration 0x291a5b0
    virtual bool IsValid() const;
    // XP2 declaration 0x291a560
    virtual void ToVariants(GameCore::Diplomacy::Statement::ParameterMap & kMap, const GameCore::Diplomacy::Session::Instance * pkSession) const;
    // XP2 declaration 0x291a570
    virtual void FromVariants(const GameCore::Diplomacy::Statement::ParameterMap & kMap);
    // XP2 declaration 0x291a580
    virtual GameCore::Diplomacy::Statement::Instance * MakeResponse(GameCore::Diplomacy::Statement::ResponseTypes::Type eResponseType, GameCore::Diplomacy::Statement::SubTypes::Type eSubType, GameCore::Diplomacy::Statement::Instance * pkDestination) const;
    // XP2 declaration 0x291a5c0
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x291a5d0
    static GameCore::Diplomacy::Statement::Instance * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID);
    // XP2 declaration 0x291a680
    static GameCore::Diplomacy::Statement::Greeting * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x291a640
    static GameCore::Diplomacy::Statement::Greeting * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    static GameCore::Diplomacy::Statement::Greeting * Create(::Data::TypedVariantMap &);
    // XP2 declaration 0x291a6b0
    static void Register();
protected:
    // XP2 declaration 0x291a3c0
    Greeting(GameCore::Diplomacy::Statement::Types::Type eType);
};

inline Greeting* Greeting::Create(Types::Type eStatementTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<Greeting*>(Create(eStatementTypeID));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}
}
namespace GameCore::Diplomacy::Statement {
inline Greeting* Greeting::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<Greeting*>(Create(Types::Type::GREETING));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}
}
