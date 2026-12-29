#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Commands {

class Promote : public GameCore::Unit::Commands::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Instance {
        GameCore::UnitPromotionTypes ePromotion;
        // XP2 declaration 0x2d8fa10
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2d8f9d0
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2d8fa50
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
    };
public:
    // XP2 declaration 0x2d8f910
    static void Register();
    // XP2 declaration 0x2d8f990
    static GameCore::Unit::Commands::Promote * Create();
    // XP2 declaration 0x2d8faa0
    Promote();
    // XP2 declaration 0x2d8fac0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d8fc70
    virtual bool GetResults(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d8fe30
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d8ff70
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d8fa80
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d8fef0
    static bool MakeRequests(GameCore::UnitPromotionTypes ePromotionType, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d90170
    static GameCore::Unit::Commands::Promote::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d900c0
    static const GameCore::Unit::Commands::Promote::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
};

} // namespace GameCore::Unit::Commands

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore::Unit::Commands {
inline Promote::ClassParameters* Promote::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline const Promote::ClassParameters* Promote::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
