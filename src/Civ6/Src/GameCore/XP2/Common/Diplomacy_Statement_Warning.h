#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Diplomacy::AI { struct AiStateInformation; }
namespace GameCore::Diplomacy::Session { class Instance; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Statement {

class Warning : public GameCore::Diplomacy::Statement::Instance {
public:
    // XP2 declaration 0x291c280
    virtual void Process(GameCore::Diplomacy::Session::Instance * pkSession);
    // XP2 declaration 0x291c8b0
    virtual GameCore::Diplomacy::Action::Types::Type GetActionType() const;
    // XP2 declaration 0x291c910
    virtual bool ActionRequiresResponse() const;
    // XP2 declaration 0x291c920
    virtual bool IsValid() const;
    // XP2 declaration 0x291c7d0
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x291c220
    static GameCore::PromiseTypes GetPromiseType(GameCore::Diplomacy::Statement::Types::Type eStatementType);
    // XP2 declaration 0x291c930
    static GameCore::Diplomacy::Statement::Instance * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID);
    // XP2 declaration 0x291c9a0
    static GameCore::Diplomacy::Statement::Warning * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const GameCore::Diplomacy::AI::AiStateInformation * pkAiState);
    static GameCore::Diplomacy::Statement::Warning * Create(::Data::TypedVariantMap &);
    // XP2 declaration 0x291ca50
    static void Register();
protected:
    // XP2 declaration 0x291c200
    Warning(GameCore::Diplomacy::Statement::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Statement
