#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class RemoveImprovement : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2da9d20
    static void Register();
    // XP2 declaration 0x2da9d50
    static GameCore::Unit::Operations::RemoveImprovement * Create();
    // XP2 declaration 0x2da9dc0
    RemoveImprovement();
    // XP2 declaration 0x2da9df0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2daa0a0
    virtual ~RemoveImprovement();
};

} // namespace xp2::GameCore::Unit::Operations
