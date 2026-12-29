#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::SharedParameters { struct Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct ProcessingData; }

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class WaitFor : public GameCore::Unit::Operations::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleUnit;
public:
    // XP2 declaration 0x2dba0a0
    static void Register();
    // XP2 declaration 0x2dba0d0
    static GameCore::Unit::Operations::WaitFor * Create();
    // XP2 declaration 0x2dba3f0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dba110
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dba140
    WaitFor();
    // XP2 declaration 0x2dba170
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2dba4c0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2dba360
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2dba4d0
    virtual GameCore::Unit::Operations::WaitFor::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2dba4e0
    virtual const GameCore::Unit::Operations::WaitFor::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2dba1f0
    static void Insert(GameCore::Unit::Instance * pkUnit, GameCore::Unit::Instance * pkWaitForUnit);
};

// Linux XP2 RVA 0x2dba3f0
inline Types::TypeHash WaitFor::GetOperationHash() {
    return Types::TypeHash::WAIT_FOR;
}

inline WaitFor::ClassParameters * WaitFor::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const WaitFor::ClassParameters * WaitFor::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dba4c0
inline bool WaitFor::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    return true;
}

} // namespace GameCore::Unit::Operations
