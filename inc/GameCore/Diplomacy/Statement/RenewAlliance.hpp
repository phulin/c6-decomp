#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Statement { class Instance; }
namespace Localization { class String; }

#include "GameCore/Diplomacy/Statement/ParameterMap.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "GameCore/Diplomacy/Statement/Types/Type.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Diplomacy::Statement {

class RenewAlliance : public GameCore::Diplomacy::Statement::ProposeAction {
public:
    // XP2 declaration 0x291be90
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x291beb0
    virtual void FromVariants(const GameCore::Diplomacy::Statement::ParameterMap & kMap);
    // XP2 declaration 0x291bf00
    static GameCore::Diplomacy::Statement::Instance * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID);
    // XP2 declaration 0x291bf70
    static GameCore::Diplomacy::Statement::RenewAlliance * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x291c000
    static void Register();
protected:
    // XP2 declaration 0x291be00
    RenewAlliance(GameCore::Diplomacy::Statement::Types::Type eType);
    // XP2 declaration 0x291be20
    RenewAlliance(GameCore::Diplomacy::Statement::Types::Type eType, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
};

} // namespace GameCore::Diplomacy::Statement
