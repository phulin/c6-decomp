#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/Commands/BaseHandler.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/SharedParameters/Location0.hpp"

namespace xp2::GameCore::City::Commands {

class RangeAttack : public GameCore::City::Commands::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x281ddd0
    static GameCore::City::Commands::RangeAttack * Create();
    // XP2 declaration 0x281de10
    RangeAttack();
    // XP2 declaration 0x281e7e0
    virtual ~RangeAttack();
};

class RangeAttack::ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x281ded0
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x281e7c0
    virtual ~ClassParameters();
};

} // namespace xp2::GameCore::City::Commands
