#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class UnitID; }
namespace GameCore::SharedParameters { struct SingleUnit; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands {

class EnterFormation : public GameCore::Unit::Commands::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleUnit;
public:
    // XP2 declaration 0x2d828b0
    static void Register();
    // XP2 declaration 0x2d82930
    static GameCore::Unit::Commands::EnterFormation * Create();
    // XP2 declaration 0x2d82990
    EnterFormation();
    // XP2 declaration 0x2d829b0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d82d90
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d830d0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d82970
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d82f90
    static bool MakeRequests(const GameCore::Player::UnitID & unitId, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d83030
    static bool MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d833d0
    static GameCore::Unit::Commands::EnterFormation::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d833c0
    static const GameCore::Unit::Commands::EnterFormation::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
};

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Unit::Commands {

class ExitFormation : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d83160
    static void Register();
    // XP2 declaration 0x2d831e0
    static GameCore::Unit::Commands::ExitFormation * Create();
    // XP2 declaration 0x2d83240
    ExitFormation();
    // XP2 declaration 0x2d83260
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d83290
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d83220
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d83320
    static bool MakeRequests(GameCore::Unit::Commands::Request * request);
};

} // namespace GameCore::Unit::Commands

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

namespace GameCore::Unit::Commands {
inline EnterFormation::ClassParameters* EnterFormation::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline const EnterFormation::ClassParameters* EnterFormation::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
