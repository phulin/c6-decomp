#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/Commands/BaseHandler.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/SharedParameters/Location0.hpp"

namespace xp2::GameCore::City::Commands {

class ManageCitizen : public GameCore::City::Commands::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x281a7c0
    static GameCore::City::Commands::ManageCitizen * Create();
    // XP2 declaration 0x281a800
    ManageCitizen();
    // XP2 declaration 0x281ace0
    virtual ~ManageCitizen();
};

class ManageCitizen::ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x281a930
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x281acc0
    virtual ~ClassParameters();
private:
    unsigned int eDirective;  // 0x14
};

} // namespace xp2::GameCore::City::Commands
