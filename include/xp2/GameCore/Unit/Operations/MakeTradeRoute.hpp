#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/SharedParameters/Location0.hpp"
#include "xp2/GameCore/SharedParameters/Location1.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class MakeTradeRoute : public GameCore::Unit::Operations::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2da11a0
    virtual ~MakeTradeRoute();
};

class MakeTradeRoute::ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Location1, public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2da05f0
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2da1180
    virtual ~ClassParameters();
private:
    GameCore::ResourceTypes eResource;  // 0x1c
};

} // namespace xp2::GameCore::Unit::Operations
