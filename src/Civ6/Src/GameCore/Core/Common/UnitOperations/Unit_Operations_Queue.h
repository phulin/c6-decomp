#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

struct Operation {
    GameCore::UnitOperationTypes eOperation;
    GameCore::UnitOperationDirective eDirective;
    GameCore::SharedParameters::InstanceRef pkParameters;
    int iFlags;
    // XP2 declaration 0x213d6c0
    Operation();
    // XP2 declaration 0x213d4a0
    Operation(GameCore::UnitOperationTypes eOperation);
    // XP2 declaration 0x2da6890
    AutoVariableString toString() const;
};

struct PreOperationState {
    GameCore::UnitActivityTypes eActivity;
    GameCore::UnitAutomateTypes eAutomation;
    // XP2 declaration 0x2da3390
    PreOperationState() noexcept;
};

} // namespace GameCore::Unit::Operations

class AutoVariableString;

namespace GameCore::Unit::Operations {

struct Node : public GameCore::Unit::Operations::Operation {
    int iPushTurn;
    GameCore::Unit::Operations::PreOperationState kPreOperationState;
    // XP2 declaration 0x2da30b0
    Node();
    // XP2 declaration 0x2da6a40
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit::Operations

class AutoVariableString;

namespace GameCore::Unit::Operations {

struct Request : public GameCore::Unit::Operations::Operation {
    bool bAppend;
    bool bFromUser;
    // XP2 declaration 0x213cad0
    Request();
    // XP2 declaration 0x213c5b0
    Request(GameCore::UnitOperationTypes eOperation);
    // XP2 declaration 0x2d28d10
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit::Operations

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

namespace GameCore::Unit::Operations {

class OperationQueue : public GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> {
public:
    // XP2 declaration 0x2da6880
    OperationQueue();
};

inline Operation::Operation(GameCore::UnitOperationTypes eOperation)
    : eOperation(eOperation),
      eDirective(GameCore::UnitOperationDirective::NO_DIRECTIVE),
      pkParameters(),
      iFlags(0) {}
}
namespace GameCore::Unit::Operations {
inline Operation::Operation()
    : eOperation(GameCore::UnitOperationTypes::NO_OPERATION),
      eDirective(GameCore::UnitOperationDirective::NO_DIRECTIVE),
      pkParameters(),
      iFlags(0) {}
}

namespace GameCore::Unit::Operations {
inline PreOperationState::PreOperationState() noexcept
    : eActivity(UnitActivityTypes(-1)), eAutomation(UnitAutomateTypes(-1)) {}
}

namespace GameCore::Unit::Operations {
inline Node::Node() : iPushTurn(0) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Unit::Operations {
inline AutoVariableString Node::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("iPushTurn: %i ", iPushTurn);
    text += Operation::toString();
    return text;
}
}

namespace GameCore::Unit::Operations {
inline Request::Request(GameCore::UnitOperationTypes eOperation)
    : Operation(eOperation), bAppend(false), bFromUser(false) {}
}
namespace GameCore::Unit::Operations {
inline Request::Request()
    : Operation(), bAppend(false), bFromUser(false) {}
}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d28d10
inline AutoVariableString Request::toString() const {
    AutoVariableString result = Operation::toString();
    result.reserve(result.size() + 64);
    result.append_sprintf(", bAppend: %i, bFromUser: %i", bAppend, bFromUser);
    return result;
}

} // namespace GameCore::Unit::Operations
