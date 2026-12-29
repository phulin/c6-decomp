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

namespace GameCore::Diplomacy::Statement {

class Defeat : public GameCore::Diplomacy::Statement::Instance {
public:
    // XP2 declaration 0x29192a0
    virtual void Process(GameCore::Diplomacy::Session::Instance * pkSession);
    // XP2 declaration 0x2919350
    virtual GameCore::Diplomacy::Action::Types::Type GetActionType() const;
    // XP2 declaration 0x2919360
    virtual bool ActionRequiresResponse() const;
    // XP2 declaration 0x2919330
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x2919370
    virtual bool IsValid() const;
    // XP2 declaration 0x2919380
    static GameCore::Diplomacy::Statement::Instance * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID);
    // XP2 declaration 0x29193f0
    static GameCore::Diplomacy::Statement::Defeat * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const GameCore::Diplomacy::AI::AiStateInformation * pkAiState);
    static GameCore::Diplomacy::Statement::Defeat * Create(::Data::TypedVariantMap &);
    // XP2 declaration 0x29194a0
    static void Register();
protected:
    // XP2 declaration 0x2919280
    Defeat(GameCore::Diplomacy::Statement::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Statement
