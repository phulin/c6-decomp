#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::SharedParameters { struct Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Unit::Operations {

class TeleportToCity : public GameCore::Unit::Operations::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
    using DestinationFixedArray = ::Types::Vector<unsigned int, ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0> >;
public:
    // XP2 declaration 0x2db8630
    static void Register();
    // XP2 declaration 0x2db8660
    static GameCore::Unit::Operations::TeleportToCity * Create();
    // XP2 declaration 0x2db8d60
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2db86a0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2db86d0
    TeleportToCity();
    // XP2 declaration 0x2db8700
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2db89e0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2db8ae0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2db8d90
    virtual GameCore::Unit::Operations::TeleportToCity::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2db8da0
    virtual const GameCore::Unit::Operations::TeleportToCity::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
protected:
    // XP2 declaration 0x2db8b70
    virtual bool CanUnitEverTeleport(const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2db8bf0
    virtual bool IsValidTeleportDestination(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord kDestination) const;
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db8d60
inline Types::TypeHash TeleportToCity::GetOperationHash() {
    return Types::TypeHash::TELEPORT_TO_CITY;
}

} // namespace GameCore::Unit::Operations
