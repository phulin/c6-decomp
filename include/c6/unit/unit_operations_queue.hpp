#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Operation
namespace GameCore::Unit::Operations {
struct Operation {
public:
    // XP2 declaration 0x213cac0
    ~Operation();
    // XP2 declaration 0x213d650
    GameCore::Unit::Operations::Operation & operator=(const GameCore::Unit::Operations::Operation &);
    // XP2 declaration 0x2140380
    Operation(GameCore::Unit::Operations::Operation &&);
    // XP2 declaration 0x2140420
    Operation(const GameCore::Unit::Operations::Operation &);
    // XP2 declaration 0x21a3f30
    GameCore::Unit::Operations::Operation & operator=(GameCore::Unit::Operations::Operation &&);
    // XP2 declaration 0x213d6c0
    Operation();
    // XP2 declaration 0x213d4a0
    Operation(GameCore::UnitOperationTypes eOperation);
    // XP2 declaration 0x2da6890
    AutoVariableString toString() const;
    GameCore::UnitOperationTypes eOperation;  // offset 0x0
    GameCore::UnitOperationDirective eDirective;  // offset 0x4
    GameCore::SharedParameters::InstanceRef pkParameters;  // offset 0x8
    int iFlags;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::OperationQueue
namespace GameCore::Unit::Operations {
class OperationQueue : public GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> {
public:
    // XP2 declaration 0x2c3ec00
    GameCore::Unit::Operations::OperationQueue & operator=(GameCore::Unit::Operations::OperationQueue &&);
    // XP2 declaration 0x2da6880
    OperationQueue();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::PreOperationState
namespace GameCore::Unit::Operations {
struct PreOperationState {
public:
    // XP2 declaration 0x2da3390
    PreOperationState();
    GameCore::UnitActivityTypes eActivity;  // offset 0x0
    GameCore::UnitAutomateTypes eAutomation;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Request
namespace GameCore::Unit::Operations {
struct Request : public GameCore::Unit::Operations::Operation {
public:
    // XP2 declaration 0x213d620
    GameCore::Unit::Operations::Request & operator=(const GameCore::Unit::Operations::Request &);
    // XP2 declaration 0x2140330
    Request(GameCore::Unit::Operations::Request &&);
    // XP2 declaration 0x21403d0
    Request(const GameCore::Unit::Operations::Request &);
    // XP2 declaration 0x21a3a30
    GameCore::Unit::Operations::Request & operator=(GameCore::Unit::Operations::Request &&);
    // XP2 declaration 0x213cad0
    Request();
    // XP2 declaration 0x213c5b0
    Request(GameCore::UnitOperationTypes eOperation);
    // XP2 declaration 0x2d28d10
    AutoVariableString toString() const;
    bool bAppend;  // offset 0x1c
    bool bFromUser;  // offset 0x1d
};
}
#endif // XP2 scaffold
