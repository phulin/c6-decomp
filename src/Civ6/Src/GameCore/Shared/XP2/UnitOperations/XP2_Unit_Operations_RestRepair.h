#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP2 {

class RestRepair : public GameCore::Unit::Operations::RestRepair {
public:
    // XP2 declaration 0x2dc7f00
    static void Register();
    // XP2 declaration 0x2dc7f30
    static GameCore::Unit::Operations::XP2::RestRepair * Create();
    // XP2 declaration 0x2dc8520
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc7fa0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc7fd0
    RestRepair();
    // XP2 declaration 0x2dc8000
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc8520
inline GameCore::Unit::Operations::Types::TypeHash RestRepair::GetOperationHash() {
    return Types::TypeHash::REST_REPAIR;
}

} // namespace GameCore::Unit::Operations::XP2

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
namespace GameCore::Unit::Operations::XP2 {
inline UnitOperationTypes RestRepair::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
