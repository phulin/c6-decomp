#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::SharedParameters { struct Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class TeleportTo : public GameCore::Unit::Operations::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2db7ed0
    static void Register();
    // XP2 declaration 0x2db7f00
    static GameCore::Unit::Operations::TeleportTo * Create();
    // XP2 declaration 0x2db85e0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2db7f40
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2db7f70
    TeleportTo();
    // XP2 declaration 0x2db7fa0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2db8210
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2db8490
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2db8610
    virtual GameCore::Unit::Operations::TeleportTo::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2db8620
    virtual const GameCore::Unit::Operations::TeleportTo::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2db8060
    static bool CanUnitEverTeleport(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2db8090
    static bool IsValidTeleportDestination(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkDestination);
    // XP2 declaration 0x2db8520
    static bool MakeRequest(const GameCore::PlotCoord & kWhere, GameCore::Unit::Operations::Request * pkRequest);
};

// Linux XP2 RVA 0x2db85e0
inline Types::TypeHash TeleportTo::GetOperationHash() {
    return Types::TypeHash::TELEPORT_TO;
}

inline TeleportTo::ClassParameters * TeleportTo::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const TeleportTo::ClassParameters * TeleportTo::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
