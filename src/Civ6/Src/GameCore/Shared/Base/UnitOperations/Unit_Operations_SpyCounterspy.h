#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::SharedParameters { struct Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct ProcessingData; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyBaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class SpyCounterspy : public GameCore::Unit::Operations::SpyBaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2dadb30
    static void Register();
    // XP2 declaration 0x2dadb60
    static GameCore::Unit::Operations::SpyCounterspy * Create();
    // XP2 declaration 0x2dae570
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dadbd0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dadc00
    SpyCounterspy();
    // XP2 declaration 0x2dadc30
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2dadf30
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2dae170
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2dae190
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2dae370
    virtual bool TurnStartCheck(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2dae3c0
    virtual int GetTimeToComplete(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dae0e0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2dae5c0
    virtual GameCore::Unit::Operations::SpyCounterspy::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2dae5d0
    virtual const GameCore::Unit::Operations::SpyCounterspy::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2dae510
    virtual bool Deactivate(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode);
protected:
    // XP2 declaration 0x2dae1a0
    virtual void ResolveOperation(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2dae3f0
    virtual bool IsValidTeleportDestination(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord kDestination) const;
};

// Linux XP2 RVA 0x2dae570
inline Types::TypeHash SpyCounterspy::GetOperationHash() {
    return Types::TypeHash::SPY_COUNTERSPY;
}

inline SpyCounterspy::ClassParameters * SpyCounterspy::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const SpyCounterspy::ClassParameters * SpyCounterspy::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
