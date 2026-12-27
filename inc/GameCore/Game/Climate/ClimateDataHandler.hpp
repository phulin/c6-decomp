#pragma once

#include "Libraries.hpp"

class FAutoArchive;
namespace GameCore { class DroughtID; }
namespace GameCore::Game::Climate { class ClimateData; }
namespace GameCore::Game::Climate { class Drought; }
namespace GameCore::Game::Climate { class OneOff; }
namespace GameCore::Game::Climate { class Storm; }
namespace GameCore { class OneOffID; }
namespace GameCore { class StormID; }

#include "GameCore/Game/Climate/ClimateDataModel.hpp"

namespace GameCore::Game::Climate {

class ClimateDataHandler : public GameCore::Game::Climate::ClimateDataModel {
public:
    // XP2 declaration 0x2974190
    ClimateDataHandler(FAutoArchive & kParentArchive);
    // XP2 declaration 0x2974320
    GameCore::Game::Climate::ClimateData & EditValues();
    // XP2 declaration 0x2975330
    void SetClimateChangeForLastSeaLevelEvent(int iLevel);
    // XP2 declaration 0x2975360
    void SetSeverityForLastSeaLevelEvent(int iLevel);
    // XP2 declaration 0x2df3320
    void ChangeTilesFlooded(int iDelta);
    // XP2 declaration 0x2df3350
    void ChangeTilesSubmerged(int iDelta);
    // XP2 declaration 0x296a9a0
    GameCore::Game::Climate::Storm * EditStormByIndex(int iStormIndex);
    // XP2 declaration 0x296aa00
    GameCore::Game::Climate::Storm * EditActiveStormByIndex(int iStormIndex);
    // XP2 declaration 0x296aa60
    GameCore::Game::Climate::Storm * EditStormByID(const GameCore::StormID kID);
    // XP2 declaration 0x296aad0
    void SetStormInactive(const GameCore::StormID kID);
    // XP2 declaration 0x296ab80
    GameCore::Game::Climate::Drought * EditDroughtByIndex(int iDroughtIndex);
    // XP2 declaration 0x296abe0
    GameCore::Game::Climate::Drought * EditActiveDroughtByIndex(int iDroughtIndex);
    // XP2 declaration 0x296ac40
    GameCore::Game::Climate::Drought * EditDroughtByID(const GameCore::DroughtID kID);
    // XP2 declaration 0x296acb0
    void SetDroughtInactive(const GameCore::DroughtID kID);
    // XP2 declaration 0x296ad60
    GameCore::Game::Climate::OneOff * EditOneOffByID(const GameCore::OneOffID kID);
    // XP2 declaration 0x296add0
    void SetOneOffInactive(const GameCore::OneOffID kID);
};

} // namespace GameCore::Game::Climate
