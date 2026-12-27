#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class UnitID; }

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "uint.hpp"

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
