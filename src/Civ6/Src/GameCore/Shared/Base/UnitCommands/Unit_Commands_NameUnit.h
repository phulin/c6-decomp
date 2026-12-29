#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class UnitID; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Unit::Commands {

class NameUnit : public GameCore::Unit::Commands::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Instance {
        ::String::BasicU8 sName;
        // XP2 declaration 0x2d8cab0
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2d8ca70
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2d8caf0
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
    };
public:
    // XP2 declaration 0x2d8c9b0
    static void Register();
    // XP2 declaration 0x2d8ca30
    static GameCore::Unit::Commands::NameUnit * Create();
    // XP2 declaration 0x2d8cb50
    NameUnit();
    // XP2 declaration 0x2d8cb70
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d8cc60
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d8cdb0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d8cb30
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d8cd30
    static bool MakeRequests(const GameCore::Player::UnitID & unitId, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d8cd70
    static bool MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, GameCore::Unit::Commands::Request * request);
    static GameCore::Unit::Commands::NameUnit::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef);
    static const GameCore::Unit::Commands::NameUnit::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef);
};

} // namespace GameCore::Unit::Commands
