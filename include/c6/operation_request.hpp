#pragma once

#if 0 // XP2 scaffold
// GameCore::Operations::CustomParameters
namespace GameCore::Operations {
struct CustomParameters {
public:
    // No separate body
    CustomParameters();
    int iData1;  // offset 0x0
    int iData2;  // offset 0x4
    int iData3;  // offset 0x8
    int iData4;  // offset 0xc
    uint uiModifiers;  // offset 0x10
    GameCore::PlotCoord kLocation;  // offset 0x14
    // No separate body
    GameCore::PlotCoord AsLocation() const;
    // No separate body
    void SetAsLocation(const GameCore::PlotCoord &);
    // No separate body
    void SetAsLocation(int, int);
    // No separate body
    GameCore::Player::ComponentID AsID() const;
    // No separate body
    GameCore::Player::UnitID AsUnitID() const;
    // No separate body
    GameCore::Player::CityID AsCityID() const;
    // No separate body
    void SetAsID(const GameCore::Player::ComponentID &);
    // No separate body
    void SetAsID(GameCore::PlayerTypes, uint);
    // XP2 declaration 0x2a50150
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Operations::Node
namespace GameCore::Operations {
struct Node : public GameCore::Operations::Operation {
public:
    // No separate body
    Node();
    // XP2 declaration 0x2a50030
    AutoVariableString toString() const;
    int iPushTurn;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Operations::Operation
namespace GameCore::Operations {
struct Operation {
public:
    // No separate body
    Operation();
    // No separate body
    Operation(uint);
    // XP2 declaration 0x2a500c0
    AutoVariableString toString() const;
    uint eOperation;  // offset 0x0
    uint eDirective;  // offset 0x4
    GameCore::Operations::CustomParameters kCustomParameters;  // offset 0x8
    int iFlags;  // offset 0x24
};
}
#endif // XP2 scaffold
