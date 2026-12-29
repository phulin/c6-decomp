#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "au/GameCore/Player/StartingValues.cpp.h"

// Linux XP2 RVA 0x2b2c810
void GameCore::Player::StartingValues::SetLocation(GameCore::Player::Instance & kParent,
                                                    const GameCore::PlotCoord & kLocation) {
    const auto startingPosition = GameCore::Context::Globals::GetConfiguration()
                                      ->GetPlayerConfiguration(static_cast<uint>(kParent.GetID()))
                                      .GetStartingPosition();
    if (startingPosition != kLocation) {
        auto & map = GameCore::Map::EditInstance();
        if (kLocation.IsValid()) {
            map.GetStartPositioner().SetStartPosition(map.GetPlotIndex(kLocation), kParent.GetID());
        } else if (startingPosition.IsValid()) {
            map.GetStartPositioner().ClearStartPosition(map.GetPlotIndex(startingPosition));
        }
    }
    m_kLocation = kLocation;
}
