#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class CoastalRaid : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d9a0e0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9a140
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d9a7c0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d9b040
    virtual ~CoastalRaid();
};

} // namespace xp2::GameCore::Unit::Operations
