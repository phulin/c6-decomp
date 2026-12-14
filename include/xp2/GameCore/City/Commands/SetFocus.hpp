#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/Commands/BaseHandler.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"

namespace xp2::GameCore::City::Commands {

class SetFocus : public GameCore::City::Commands::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x28194b0
    static GameCore::City::Commands::SetFocus * Create();
    // XP2 declaration 0x28194f0
    SetFocus();
    // XP2 declaration 0x28199f0
    virtual ~SetFocus();
};

class SetFocus::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2819660
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x28199c0
    virtual ~ClassParameters();
private:
    unsigned int eDirective;  // 0xc
    GameCore::YieldTypes eYield;  // 0x10
    bool bIsFavor;  // 0x14
};

} // namespace xp2::GameCore::City::Commands
