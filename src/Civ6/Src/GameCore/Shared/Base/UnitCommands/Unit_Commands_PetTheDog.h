#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Commands {

class PetTheDog : public GameCore::Unit::Commands::BaseHandler {
    GameCore::UnitTypes m_eValidUnit;
    bool m_bCheckedForCat;
    bool m_bCatEnabled;
public:
    // XP2 declaration 0x2d8de90
    static void Register();
    // XP2 declaration 0x2d8df10
    static GameCore::Unit::Commands::PetTheDog * Create();
    // XP2 declaration 0x2d8df50
    PetTheDog();
    // XP2 declaration 0x2d8df80
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d8e190
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d8e2f0
    static GameCore::Unit::Commands::Request MakeRequest();
};

} // namespace GameCore::Unit::Commands
