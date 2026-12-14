#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/Commands/BaseHandler.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"

namespace xp2::GameCore::City::Commands {

class Destroy : public GameCore::City::Commands::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2819af0
    static void Register();
    // XP2 declaration 0x2819b20
    static GameCore::City::Commands::Destroy * Create();
    // XP2 declaration 0x2819b60
    Destroy();
    // XP2 declaration 0x281a550
    virtual ~Destroy();
};

class Destroy::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2819c60
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x281a530
    virtual ~ClassParameters();
private:
    unsigned int eDirective;  // 0xc
};

} // namespace xp2::GameCore::City::Commands
