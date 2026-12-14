#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"

namespace xp2::GameCore::SharedParameters {

// Native base: public GameCore::SharedParameters::Unit0
class SingleUnit : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2d51f40
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2d52040
    virtual ~SingleUnit();
};

} // namespace xp2::GameCore::SharedParameters
