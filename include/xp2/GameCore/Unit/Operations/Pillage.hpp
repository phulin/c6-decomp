#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class Pillage : public GameCore::Unit::Operations::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2da51e0
    static void Register();
    // XP2 declaration 0x2da5210
    static GameCore::Unit::Operations::Pillage * Create();
    // XP2 declaration 0x2da5250
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da53c0
    Pillage();
    // XP2 declaration 0x2da5bb0
    static GameCore::ImprovementTypes GetRequestImprovementType(const GameCore::SharedParameters::InstanceRef pkOperationRequest);
    // XP2 declaration 0x2da5bd0
    static void SetAsRequestImprovementType(GameCore::SharedParameters::InstanceRef pkOperationRequest, GameCore::ImprovementTypes improvement);
    // XP2 declaration 0x2da5c70
    static GameCore::Unit::Operations::Request MakeRequest();
    // XP2 declaration 0x2da5d90
    virtual ~Pillage();
};

class Pillage::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2da5360
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2da5ce0
    ClassParameters();
    // XP2 declaration 0x2da5d70
    virtual ~ClassParameters();
private:
    GameCore::ImprovementTypes eImprovementType;  // 0xc
};

} // namespace xp2::GameCore::Unit::Operations
