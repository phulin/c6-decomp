#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Action { class Instance; }
namespace GameCore::Diplomacy::Session { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Statement {

class ProposeAction : public GameCore::Diplomacy::Statement::Instance {
protected:
    GameCore::Diplomacy::Action::Instance * m_pkProposedAction;
    GameCore::Diplomacy::Action::Instance * m_pkCounterAction;
    bool m_bAllowCounterAction;
public:
    // XP2 declaration 0x291b980
    // XP2 declaration 0x291b9c0
    virtual ~ProposeAction();
    // XP2 declaration 0x291b9d0
    virtual void Process(GameCore::Diplomacy::Session::Instance * pkSession);
    // XP2 declaration 0x291bc20
    virtual GameCore::Diplomacy::Action::Types::Type GetActionType() const;
    // XP2 declaration 0x291bc40
    virtual bool ActionRequiresResponse() const;
    // XP2 declaration 0x291bc50
    virtual bool IsValid() const;
    // XP2 declaration 0x291bc70
    virtual void ToVariants(GameCore::Diplomacy::Statement::ParameterMap & kMap, const GameCore::Diplomacy::Session::Instance * pkSession) const;
    // XP2 declaration 0x291bd90
    virtual void FromVariants(const GameCore::Diplomacy::Statement::ParameterMap & kMap);
protected:
    // XP2 declaration 0x291b900
    ProposeAction(GameCore::Diplomacy::Statement::Types::Type eType);
    // XP2 declaration 0x291b930
    ProposeAction(GameCore::Diplomacy::Statement::Types::Type eType, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
};

} // namespace GameCore::Diplomacy::Statement
