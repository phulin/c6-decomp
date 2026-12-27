#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Statement { class Instance; }
namespace Localization { class String; }

#include "GameCore/Diplomacy/Statement/ParameterMap.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "GameCore/Diplomacy/Statement/Types/Type.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Diplomacy::Statement {

class Embassy : public GameCore::Diplomacy::Statement::ProposeAction {
public:
    // XP2 declaration 0x2919a70
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x2919a90
    virtual void FromVariants(const GameCore::Diplomacy::Statement::ParameterMap & kMap);
    // XP2 declaration 0x2919ae0
    static GameCore::Diplomacy::Statement::Instance * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID);
    // XP2 declaration 0x2919b50
    static GameCore::Diplomacy::Statement::Embassy * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2919be0
    static void Register();
protected:
    // XP2 declaration 0x29199e0
    Embassy(GameCore::Diplomacy::Statement::Types::Type eType);
    // XP2 declaration 0x2919a00
    Embassy(GameCore::Diplomacy::Statement::Types::Type eType, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
};

} // namespace GameCore::Diplomacy::Statement
