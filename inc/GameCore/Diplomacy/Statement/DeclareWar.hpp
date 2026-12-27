#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Session { class Instance; }
namespace Localization { class String; }

#include "GameCore/Diplomacy/Action/Types/Type.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Diplomacy/Statement/Types/Type.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Diplomacy::Statement {

class DeclareWar : public GameCore::Diplomacy::Statement::Instance {
public:
    // XP2 declaration 0x2918ea0
    virtual void Process(GameCore::Diplomacy::Session::Instance * pkSession);
    // XP2 declaration 0x2919060
    virtual GameCore::Diplomacy::Action::Types::Type GetActionType() const;
    // XP2 declaration 0x2919070
    virtual bool ActionRequiresResponse() const;
    // XP2 declaration 0x2919040
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x2919080
    virtual bool IsValid() const;
    // XP2 declaration 0x2919090
    static GameCore::Diplomacy::Statement::Instance * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID);
    // XP2 declaration 0x2919100
    static GameCore::Diplomacy::Statement::DeclareWar * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2919130
    static void Register();
protected:
    // XP2 declaration 0x2918e80
    DeclareWar(GameCore::Diplomacy::Statement::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Statement
