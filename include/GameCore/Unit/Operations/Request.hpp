#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"

namespace GameCore::Unit::Operations {

class Request : public GameCore::Unit::Operations::Operation {
public:
    Request(GameCore::UnitOperationTypes eOperation);
    Request();
    GameCore::Unit::Operations::Request & operator=(const GameCore::Unit::Operations::Request &);
    Request(GameCore::Unit::Operations::Request &&);
    Request(const GameCore::Unit::Operations::Request &);
    GameCore::Unit::Operations::Request & operator=(GameCore::Unit::Operations::Request &&);
    // XP2 declaration 0x2d28d10
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    explicit Request(const Simulation::SkipTurn::Request& order);
    Simulation::SkipTurn::Request queueRequest() const;
    UnitOperationTypes type() const { return eOperation; }
private:
    bool bAppend{};  // 0x1c
    bool bFromUser{};  // 0x1d
};

} // namespace GameCore::Unit::Operations
