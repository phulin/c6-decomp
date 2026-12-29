#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyListeningPost.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP1 {

class SpyListeningPost : public GameCore::Unit::Operations::SpyListeningPost {
public:
    // XP2 declaration 0x2dbe600
    static void Register();
    // XP2 declaration 0x2dbe630
    static GameCore::Unit::Operations::XP1::SpyListeningPost * Create();
    // XP2 declaration 0x2dbe8a0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dbe6a0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dbe6d0
    SpyListeningPost();
    // XP2 declaration 0x2dbe700
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbe8a0
inline Types::TypeHash SpyListeningPost::GetOperationHash() {
    return Types::TypeHash::SPY_LISTENING_POST;
}

} // namespace GameCore::Unit::Operations::XP1
