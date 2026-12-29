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

class CoastalRaid : public GameCore::Unit::Operations::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2d9a070
    static void Register();
    // XP2 declaration 0x2d9a0a0
    static GameCore::Unit::Operations::CoastalRaid * Create();
    // XP2 declaration 0x2d9af30
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d9a0e0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9a110
    CoastalRaid();
    // XP2 declaration 0x2d9a140
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d9a7c0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d9ade0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d9b060
    virtual GameCore::Unit::Operations::CoastalRaid::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d9b070
    virtual const GameCore::Unit::Operations::CoastalRaid::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d9ae70
    static bool MakeRequest(GameCore::PlotCoord location, GameCore::Unit::Operations::Request * pkRequest);
    // XP2 declaration 0x2d9ab50
    static bool CanRaidPlot(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
};

// Linux XP2 RVA 0x2d9af30
inline Types::TypeHash CoastalRaid::GetOperationHash() {
    return Types::TypeHash::COASTAL_RAID;
}

inline CoastalRaid::ClassParameters * CoastalRaid::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const CoastalRaid::ClassParameters * CoastalRaid::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
