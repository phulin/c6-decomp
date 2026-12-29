#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class UnitID; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Unit::Commands {

class ExecuteScript : public GameCore::Unit::Commands::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Instance {
        ::String::BasicU8 sFunctionName;
        ::Data::TypedVariantMap kParameters;
        // XP2 declaration 0x2d80720
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2d806d0
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2d80780
        virtual bool Read(const ::Data::TypedVariantMap & kInParameters);
    };
public:
    // XP2 declaration 0x2d80610
    static void Register();
    // XP2 declaration 0x2d80690
    static GameCore::Unit::Commands::ExecuteScript * Create();
    // XP2 declaration 0x2d80810
    ExecuteScript();
    // XP2 declaration 0x2d80830
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d80850
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d80a40
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d80ae0
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d809c0
    static bool MakeRequests(const GameCore::Player::UnitID & unitId, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d80a00
    static bool MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2702e90
    static GameCore::Unit::Commands::ExecuteScript::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    static const GameCore::Unit::Commands::ExecuteScript::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef);
};

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2702e90
inline ExecuteScript::ClassParameters * ExecuteScript::EditParameters(GameCore::SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters *>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
