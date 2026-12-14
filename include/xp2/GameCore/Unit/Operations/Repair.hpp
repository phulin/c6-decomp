#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class Repair : public GameCore::Unit::Operations::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2daa0c0
    static void Register();
    // XP2 declaration 0x2daa0f0
    static GameCore::Unit::Operations::Repair * Create();
    // XP2 declaration 0x2daa130
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2daa280
    Repair();
    // XP2 declaration 0x2daa590
    static bool MakeRequest(GameCore::ImprovementTypes improvement, GameCore::Unit::Operations::Request * pkRequest);
    // XP2 declaration 0x2daa7c0
    virtual ~Repair();
};

class Repair::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2daa220
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2daa710
    ClassParameters();
    // XP2 declaration 0x2daa7a0
    virtual ~ClassParameters();
private:
    GameCore::ImprovementTypes eImprovementType;  // 0xc
};

} // namespace xp2::GameCore::Unit::Operations
