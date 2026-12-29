#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::SharedParameters { struct Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct ProcessingData; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class RouteTo : public GameCore::Unit::Operations::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2dab360
    static void Register();
    // XP2 declaration 0x2dab390
    static GameCore::Unit::Operations::RouteTo * Create();
    // XP2 declaration 0x2dab6b0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dab3d0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dab400
    RouteTo();
    // XP2 declaration 0x2dab420
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2dab430
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2dab490
    virtual bool TimerComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2dab580
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2dab590
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2dab500
    virtual int CalculateTimer(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, int iBaseTime, int iSteps);
    // XP2 declaration 0x2dab4a0
    virtual const GameCore::Map::Plot::Instance * GetTargetPlot(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode) const;
    // XP2 declaration 0x2dab620
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2dab6e0
    virtual GameCore::Unit::Operations::RouteTo::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2dab6f0
    virtual const GameCore::Unit::Operations::RouteTo::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
};

// Linux XP2 RVA 0x2dab6b0
inline Types::TypeHash RouteTo::GetOperationHash() {
    return Types::TypeHash::ROUTE_TO;
}

inline RouteTo::ClassParameters * RouteTo::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const RouteTo::ClassParameters * RouteTo::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
