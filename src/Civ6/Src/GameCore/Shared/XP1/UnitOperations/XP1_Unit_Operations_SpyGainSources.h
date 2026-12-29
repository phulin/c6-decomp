#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyGainSources.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP1 {

class SpyGainSources : public GameCore::Unit::Operations::SpyGainSources {
public:
    // XP2 declaration 0x2dbde90
    static void Register();
    // XP2 declaration 0x2dbdec0
    static GameCore::Unit::Operations::XP1::SpyGainSources * Create();
    // XP2 declaration 0x2dbe160
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dbdf30
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dbdf60
    SpyGainSources();
    // XP2 declaration 0x2dbdf90
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbe160
inline Types::TypeHash SpyGainSources::GetOperationHash() {
    return Types::TypeHash::SPY_GAIN_SOURCES;
}

} // namespace GameCore::Unit::Operations::XP1
