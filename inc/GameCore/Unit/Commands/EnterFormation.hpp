#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class UnitID; }
namespace GameCore::SharedParameters { struct SingleUnit; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/SharedParameters/InstanceRef.hpp"
#include "GameCore/Unit/Commands/BaseHandler.hpp"
#include "GameCore/Unit/Commands/ResultsType.hpp"
#include "GameCore/UnitCommandTypes.hpp"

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
