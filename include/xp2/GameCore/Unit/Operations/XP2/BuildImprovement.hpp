#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

class BuildImprovement : public GameCore::Unit::Operations::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2dc2090
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc3a10
    virtual ~BuildImprovement();
};

class BuildImprovement::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2dc2180
    // DWARF: virtual bool Write(Data::TypedVariantMap & kParameters) const;
    virtual bool Write(xp2::Type<"Data::TypedVariantMap"> & kParameters) const;
    // XP2 declaration 0x2dc21a0
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2dc3960
    ClassParameters();
    // XP2 declaration 0x2dc39f0
    virtual ~ClassParameters();
private:
    GameCore::ImprovementTypes eImprovementType;  // 0xc
};

} // namespace xp2::GameCore::Unit::Operations::XP2
