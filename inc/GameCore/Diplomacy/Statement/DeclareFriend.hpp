#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Statement { class Instance; }
namespace Localization { class String; }

#include "GameCore/Diplomacy/Statement/ParameterMap.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "GameCore/Diplomacy/Statement/Types/Type.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Diplomacy::Statement {

class DeclareFriend : public GameCore::Diplomacy::Statement::ProposeAction {
public:
    // XP2 declaration 0x2918ca0
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x2918cc0
    virtual void FromVariants(const GameCore::Diplomacy::Statement::ParameterMap & kMap);
    // XP2 declaration 0x2918d40
    static GameCore::Diplomacy::Statement::Instance * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID);
    // XP2 declaration 0x2918db0
    static GameCore::Diplomacy::Statement::DeclareFriend * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2918e40
    static void Register();
protected:
    // XP2 declaration 0x2918c10
    DeclareFriend(GameCore::Diplomacy::Statement::Types::Type eType);
    // XP2 declaration 0x2918c30
    DeclareFriend(GameCore::Diplomacy::Statement::Types::Type eType, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
};

} // namespace GameCore::Diplomacy::Statement
