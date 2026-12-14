#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/SharedParameters/Location0.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

class BuildImprovementAdjacent : public GameCore::Unit::Operations::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2dc5260
    virtual ~BuildImprovementAdjacent();
};

class BuildImprovementAdjacent::ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2dc3c50
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2dc5240
    virtual ~ClassParameters();
private:
    GameCore::ImprovementTypes eImprovementType;  // 0x14
};

} // namespace xp2::GameCore::Unit::Operations::XP2
