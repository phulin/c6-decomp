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

class FormCorps : public GameCore::Unit::Commands::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleUnit;
public:
    // XP2 declaration 0x2d81d90
    static void Register();
    // XP2 declaration 0x2d81e10
    static GameCore::Unit::Commands::FormCorps * Create();
    // XP2 declaration 0x2d81e70
    FormCorps();
    // XP2 declaration 0x2d81e90
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d822b0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d827e0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d81e50
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d826a0
    static bool MakeRequests(const GameCore::Player::UnitID & unitId, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d82740
    static bool MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d82880
    static GameCore::Unit::Commands::FormCorps::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d82870
    static const GameCore::Unit::Commands::FormCorps::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
};

} // namespace GameCore::Unit::Commands

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace GameCore::Unit::Commands {
inline FormCorps::ClassParameters* FormCorps::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline const FormCorps::ClassParameters* FormCorps::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline bool FormCorps::MakeRequests(const GameCore::Player::UnitID& unitId, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::FORM_CORPS);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsUnitID(unitId);
    return true;
}
}
