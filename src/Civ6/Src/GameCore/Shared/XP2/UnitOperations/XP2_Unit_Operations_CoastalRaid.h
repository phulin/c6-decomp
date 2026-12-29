#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP2 {

class CoastalRaid : public GameCore::Unit::Operations::CoastalRaid {
public:
    // XP2 declaration 0x2dc5dc0
    static void Register();
    // XP2 declaration 0x2dc5df0
    static GameCore::Unit::Operations::XP2::CoastalRaid * Create();
    // XP2 declaration 0x2dc68d0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc5e60
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc5e90
    CoastalRaid();
    // XP2 declaration 0x2dc5ec0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2dc6550
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc68d0
inline Types::TypeHash CoastalRaid::GetOperationHash() {
    return Types::TypeHash::COASTAL_RAID;
}

} // namespace GameCore::Unit::Operations::XP2
