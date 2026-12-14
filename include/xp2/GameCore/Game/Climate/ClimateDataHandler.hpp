#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Climate/ClimateDataModel.hpp"

namespace xp2::GameCore::Game::Climate {

class ClimateDataHandler : public GameCore::Game::Climate::ClimateDataModel {
public:
    // XP2 declaration 0x296a9a0
    GameCore::Game::Climate::Storm * EditStormByIndex(int iStormIndex);
    // XP2 declaration 0x296aa00
    GameCore::Game::Climate::Storm * EditActiveStormByIndex(int iStormIndex);
    // XP2 declaration 0x296ab80
    GameCore::Game::Climate::Drought * EditDroughtByIndex(int iDroughtIndex);
    // XP2 declaration 0x296abe0
    GameCore::Game::Climate::Drought * EditActiveDroughtByIndex(int iDroughtIndex);
    // XP2 declaration 0x2974280
    // XP2 declaration 0x29752b0
    ~ClimateDataHandler();
};

} // namespace xp2::GameCore::Game::Climate
