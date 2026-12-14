#pragma once

#include "xp2/types.hpp"
#include "GameCore/City/Commands/BaseHandler.hpp"
#include "GameCore/SharedParameters/shared_parameters.hpp"

namespace GameCore::City::Commands {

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
    virtual std::string toString() const;
    // XP2 declaration 0x281a530
    virtual ~ClassParameters();
private:
    unsigned int eDirective;  // 0xc
};

} // namespace GameCore::City::Commands
