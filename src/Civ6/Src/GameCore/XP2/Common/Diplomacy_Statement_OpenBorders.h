#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Statement { class Instance; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_ProposeAction.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Statement {

class OpenBorders : public GameCore::Diplomacy::Statement::ProposeAction {
public:
    // XP2 declaration 0x291b750
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x291b770
    virtual void FromVariants(const GameCore::Diplomacy::Statement::ParameterMap & kMap);
    // XP2 declaration 0x291b7c0
    static GameCore::Diplomacy::Statement::Instance * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID);
    // XP2 declaration 0x291b830
    static GameCore::Diplomacy::Statement::OpenBorders * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x291b8c0
    static void Register();
protected:
    // XP2 declaration 0x291b6c0
    OpenBorders(GameCore::Diplomacy::Statement::Types::Type eType);
    // XP2 declaration 0x291b6e0
    OpenBorders(GameCore::Diplomacy::Statement::Types::Type eType, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
};

} // namespace GameCore::Diplomacy::Statement
