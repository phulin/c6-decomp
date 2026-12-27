#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Diplomacy::Session { class Instance; }
namespace Localization { class String; }

#include "GameCore/Diplomacy/Action/Types/Type.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Diplomacy/Statement/ParameterMap.hpp"
#include "GameCore/Diplomacy/Statement/ResponseTypes/Type.hpp"
#include "GameCore/Diplomacy/Statement/SubTypes/Type.hpp"
#include "GameCore/Diplomacy/Statement/Types/Type.hpp"
#include "GameCore/PlayerTypes.hpp"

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

} // namespace GameCore::Diplomacy::Statement
