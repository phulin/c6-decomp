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

class Denounce : public GameCore::Diplomacy::Statement::Instance {
public:
    // XP2 declaration 0x2919740
    virtual void Process(GameCore::Diplomacy::Session::Instance * pkSession);
    // XP2 declaration 0x2919840
    virtual GameCore::Diplomacy::Action::Types::Type GetActionType() const;
    // XP2 declaration 0x2919850
    virtual bool ActionRequiresResponse() const;
    // XP2 declaration 0x2919820
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x2919860
    virtual bool IsValid() const;
    // XP2 declaration 0x2919870
    static GameCore::Diplomacy::Statement::Instance * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID);
    // XP2 declaration 0x29198e0
    static GameCore::Diplomacy::Statement::Denounce * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const GameCore::Diplomacy::AI::AiStateInformation * pkAiState);
    static GameCore::Diplomacy::Statement::Denounce * Create(::Data::TypedVariantMap &);
    // XP2 declaration 0x2919990
    static void Register();
protected:
    // XP2 declaration 0x2919720
    Denounce(GameCore::Diplomacy::Statement::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Statement
