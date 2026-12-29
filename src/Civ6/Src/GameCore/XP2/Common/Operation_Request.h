#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class UnitID; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Operations {

struct CustomParameters {
    int iData1;
    int iData2;
    int iData3;
    int iData4;
    uint uiModifiers;
    GameCore::PlotCoord kLocation;
    CustomParameters();
    GameCore::PlotCoord AsLocation() const;
    void SetAsLocation(const GameCore::PlotCoord &);
    void SetAsLocation(int, int);
    GameCore::Player::ComponentID AsID() const;
    GameCore::Player::UnitID AsUnitID() const;
    GameCore::Player::CityID AsCityID() const;
    void SetAsID(const GameCore::Player::ComponentID &);
    void SetAsID(GameCore::PlayerTypes, uint);
    // XP2 declaration 0x2a50150
    AutoVariableString toString() const;
};

} // namespace GameCore::Operations

class AutoVariableString;

namespace GameCore::Operations {

struct Operation {
    uint eOperation;
    uint eDirective;
    GameCore::Operations::CustomParameters kCustomParameters;
    int iFlags;
    Operation();
    Operation(uint);
    // XP2 declaration 0x2a500c0
    AutoVariableString toString() const;
};

} // namespace GameCore::Operations

class AutoVariableString;

namespace GameCore::Operations {

struct Node : public GameCore::Operations::Operation {
    int iPushTurn;
    Node();
    // XP2 declaration 0x2a50030
    AutoVariableString toString() const;
};

} // namespace GameCore::Operations
