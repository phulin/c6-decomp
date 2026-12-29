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

class SwapUnits : public GameCore::Unit::Operations::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2db76d0
    static void Register();
    // XP2 declaration 0x2db7700
    static GameCore::Unit::Operations::SwapUnits * Create();
    // XP2 declaration 0x2db7e80
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2db7740
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2db7770
    SwapUnits();
    // XP2 declaration 0x2db77a0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2db7800
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2db7b30
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2db7eb0
    virtual GameCore::Unit::Operations::SwapUnits::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2db7ec0
    virtual const GameCore::Unit::Operations::SwapUnits::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2db7a20
    static GameCore::Unit::Operations::Request MakeRequest(int iX, int iY, int iFlags);
protected:
    // XP2 declaration 0x2db7bc0
    virtual GameCore::Unit::Instance * GetSwapUnit(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kTargetLocation) const;
};

// Linux XP2 RVA 0x2db7e80
inline Types::TypeHash SwapUnits::GetOperationHash() {
    return Types::TypeHash::SWAP_UNITS;
}

inline SwapUnits::ClassParameters * SwapUnits::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const SwapUnits::ClassParameters * SwapUnits::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
