#pragma once

#include "xp2/types.hpp"
#include "GameCore/SharedParameters/shared_parameters.hpp"
#include "c6/skip_turn/skip_turn.hpp"

namespace GameCore::Unit::Operations {

class BuildRoute : public GameCore::Unit::Operations::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2d98c90
    static void Register();
    // XP2 declaration 0x2d98cc0
    static GameCore::Unit::Operations::BuildRoute * Create();
    // XP2 declaration 0x2d98d00
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d98e40
    static void Construct();
    // XP2 declaration 0x2d98e70
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d98fc0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d99380
    virtual ~BuildRoute();
};

class BuildRoute::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2d98de0
    // DWARF: virtual AutoVariableString toString() const;
    virtual std::string toString() const;
    // XP2 declaration 0x2d99360
    virtual ~ClassParameters();
private:
    GameCore::RouteTypes eRouteType;  // 0xc
};

} // namespace GameCore::Unit::Operations
