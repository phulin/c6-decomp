#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameCore::Diplomacy::Statement { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Statement {

class MakeDemand : public GameCore::Diplomacy::Statement::MakeDeal {
public:
    // XP2 declaration 0x291b330
    static GameCore::Diplomacy::Statement::Instance * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID);
    // XP2 declaration 0x291b410
    static GameCore::Diplomacy::Statement::MakeDemand * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x291b3a0
    static GameCore::Diplomacy::Statement::MakeDemand * Create(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const GameCore::Diplomacy::Deal::Instance & kDeal, GameCore::Diplomacy::Deal::ProposalAction eAction, GameCore::Diplomacy::Deal::ProposalAction eRespondingToAction);
    // XP2 declaration 0x291b440
    static void Register();
protected:
    // XP2 declaration 0x291b310
    MakeDemand(GameCore::Diplomacy::Statement::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Statement
