#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace Simulation::SkipTurn { struct Parameters; struct Request; }

namespace GameCore::Unit::Operations {

class Operation {
public:
    ~Operation();
    Operation(GameCore::UnitOperationTypes eOperation);
    GameCore::Unit::Operations::Operation & operator=(const GameCore::Unit::Operations::Operation &);
    Operation();
    Operation(GameCore::Unit::Operations::Operation &&);
    Operation(const GameCore::Unit::Operations::Operation &);
    GameCore::Unit::Operations::Operation & operator=(GameCore::Unit::Operations::Operation &&);
    // XP2 declaration 0x2da6890
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    friend class Request;
    GameCore::UnitOperationTypes eOperation{-1};  // 0x0
    GameCore::UnitOperationDirective eDirective{-1};  // 0x4
    // XP2 uses shared_ptr<SharedParameters::Instance>. Retain the queue's live payload.
    std::shared_ptr<Simulation::SkipTurn::Parameters> pkParameters;  // 0x8
    int iFlags{};  // 0x18
};

} // namespace GameCore::Unit::Operations
