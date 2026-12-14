#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"

namespace GameCore::Unit::Operations {

class Request : public GameCore::Unit::Operations::Operation {
public:
    // XP2 declaration 0x213c5b0
    Request(GameCore::UnitOperationTypes eOperation);
    // XP2 declaration 0x213cad0
    Request();
    // XP2 declaration 0x213d620
    GameCore::Unit::Operations::Request & operator=(const GameCore::Unit::Operations::Request &);
    // XP2 declaration 0x2140330
    Request(GameCore::Unit::Operations::Request &&);
    // XP2 declaration 0x21403d0
    Request(const GameCore::Unit::Operations::Request &);
    // XP2 declaration 0x21a3a30
    GameCore::Unit::Operations::Request & operator=(GameCore::Unit::Operations::Request &&);
    // XP2 declaration 0x2d28d10
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    bool bAppend;  // 0x1c
    bool bFromUser;  // 0x1d
};

} // namespace GameCore::Unit::Operations
