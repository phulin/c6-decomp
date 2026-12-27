#include "GameCore/Player/StartingValues.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/Player/Instance.hpp"

// Linux XP2 RVA 0x2103f10
const GameCore::PlotCoord & GameCore::Player::StartingValues::GetLocation() const { return m_kLocation; }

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

// Linux XP2 RVA 0x2b2c8e0
void GameCore::Player::StartingValues::Initialize() { Uninitialize(); }

// Linux XP2 RVA 0x2b2c8f0
void GameCore::Player::StartingValues::Uninitialize() { m_kLocation.SetInvalid(); }
