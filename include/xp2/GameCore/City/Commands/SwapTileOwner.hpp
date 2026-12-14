#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/Commands/BaseHandler.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/SharedParameters/Location0.hpp"

namespace xp2::GameCore::City::Commands {

class SwapTileOwner : public GameCore::City::Commands::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x281ead0
    static GameCore::City::Commands::SwapTileOwner * Create();
    // XP2 declaration 0x281eb10
    SwapTileOwner();
    // XP2 declaration 0x281f0d0
    virtual ~SwapTileOwner();
};

class SwapTileOwner::ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x281ec20
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x281f0b0
    virtual ~ClassParameters();
private:
    unsigned int eDirective;  // 0x14
};

} // namespace xp2::GameCore::City::Commands
