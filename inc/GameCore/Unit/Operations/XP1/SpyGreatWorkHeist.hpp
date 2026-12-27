#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "GameCore/Unit/Operations/ResultsType.hpp"
#include "GameCore/Unit/Operations/SpyGreatWorkHeist.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/UnitOperationTypes.hpp"

namespace GameCore::Unit::Operations::XP1 {

class SpyGreatWorkHeist : public GameCore::Unit::Operations::SpyGreatWorkHeist {
public:
    // XP2 declaration 0x2dbe190
    static void Register();
    // XP2 declaration 0x2dbe1c0
    static GameCore::Unit::Operations::XP1::SpyGreatWorkHeist * Create();
    // XP2 declaration 0x2dbe5d0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dbe230
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dbe260
    SpyGreatWorkHeist();
    // XP2 declaration 0x2dbe290
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbe5d0
inline Types::TypeHash SpyGreatWorkHeist::GetOperationHash() {
    return Types::TypeHash::SPY_GREAT_WORK_HEIST;
}

} // namespace GameCore::Unit::Operations::XP1
