#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"

namespace GameCore::XP2::Unit::Commands {

class Manager : public GameCore::Unit::Commands::Manager {
public:
    // XP2 declaration 0x2d7be40
    static GameCore::XP2::Unit::Commands::Manager * CreateComponent();
    // XP2 declaration 0x2d7beb0
    Manager();
    // XP2 declaration 0x2d7bed0
    virtual void RegisterCommands();
};

} // namespace GameCore::XP2::Unit::Commands

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
namespace GameCore::XP2::Unit::Commands {
inline Manager::Manager() = default;
}
