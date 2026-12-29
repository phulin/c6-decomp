#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::SharedParameters { struct Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct ProcessingData; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class MoveTo : public GameCore::Unit::Operations::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2da4240
    static void Register();
    // XP2 declaration 0x2da4270
    static GameCore::Unit::Operations::MoveTo * Create();
    // XP2 declaration 0x2da4dc0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2da42b0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da42e0
    MoveTo();
    // XP2 declaration 0x2da4380
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2da48f0
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2da4950
    virtual bool TimerComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2da4a50
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2da4310
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2da49d0
    virtual int CalculateTimer(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, int iBaseTime, int iSteps);
    // XP2 declaration 0x2da4970
    virtual const GameCore::Map::Plot::Instance * GetTargetPlot(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode) const;
    // XP2 declaration 0x2da4b40
    virtual bool Deactivate(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode);
    // XP2 declaration 0x2da4d30
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d9cb60
    virtual GameCore::Unit::Operations::MoveTo::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d9cb70
    virtual const GameCore::Unit::Operations::MoveTo::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2da4b70
    static GameCore::Unit::Operations::Request MakeRequest(int iX, int iY, int iFlags);
    // XP2 declaration 0x2da4c70
    static bool MakeRequest(const GameCore::PlotCoord & kWhere, GameCore::Unit::Operations::Request * pkRequest);
    // XP2 declaration 0x2da4960
    static bool ChangeSelectionCycle(GameCore::Unit::Instance * pkUnit);
};

// Linux XP2 RVA 0x2da4dc0
inline Types::TypeHash MoveTo::GetOperationHash() {
    return Types::TypeHash::MOVE_TO;
}

inline MoveTo::ClassParameters * MoveTo::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const MoveTo::ClassParameters * MoveTo::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
