#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/SharedParameters/Location0.hpp"

namespace xp2::GameCore::SharedParameters {

class SingleLocation : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2d51df0
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2d52030
    virtual ~SingleLocation();
    // XP2 declaration 0x2d7e580
    SingleLocation();
};

} // namespace xp2::GameCore::SharedParameters
