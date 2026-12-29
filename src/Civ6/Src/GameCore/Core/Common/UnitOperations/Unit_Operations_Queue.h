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

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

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

} // namespace GameCore::Unit::Operations
