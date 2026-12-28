#include "GameCore/Lua/Args/Handle.inl"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/Lua/Args/Handle.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/TechTypes.hpp"
#include "auto/GameCore/Map/StartPosInfo.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Configuration/Game/Functions.hpp"
#include "GameCore/WorldBuilder/Command/Manager.hpp"
#include "GameCore/WorldBuilder/Player/CommandSetStartPos.hpp"
#include "GameCore/WorldBuilder/Player/Functions.hpp"
#include "GameCore/Map/StartPosInfo.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/LeaderTypes.hpp"
#include "GameCore/Configuration/Game/Instance.inl"
#include "GameCore/SlotStatus.hpp"
#include "GameCore/WorldBuilder/Mod/LocalizationPair.hpp"
#include "GameCore/WorldBuilder/Player/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "au/GameCore/WorldBuilder/Player/Manager.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6dcd0
void Manager::Initialize() {
    return;
}

// Linux XP2 RVA 0x2d6dce0
void Manager::Uninitialize() {
    return;
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {



} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {
Manager::Manager() = default;
}

namespace GameCore::WorldBuilder::Player {
Manager::~Manager() = default;
}

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6cbf0
GameCore::WorldBuilder::Player::Manager & Manager::GetInstance() {
    return GameCore::WorldBuilder::Manager::GetInstance().GetPlayerManager();
}

// Linux XP2 RVA 0x2d6e060
bool Manager::SetPlayerSlotStatus(GameCore::PlayerTypes ePlayer, GameCore::SlotStatus eSlotStatus) {
    GameCore::Configuration::Game::EditInstance().EditPlayerConfiguration(static_cast<unsigned int>(ePlayer)).SetSlotStatus(eSlotStatus);
    return true;
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6e1b0
bool Manager::ClearPlayerStartingPosition(GameCore::PlayerTypes ePlayer) {
    auto startingPosition = GameCore::Configuration::Game::EditInstance().GetPlayerConfiguration(static_cast<unsigned int>(ePlayer)).GetStartingPosition();
    if (startingPosition.IsValid()) {
        auto& instance = GameCore::WorldBuilder::Command::Manager::GetInstance();
        return instance.Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(startingPosition, GameCore::Map::StartPosInfo::None());
    }
    return false;
}

// Linux XP2 RVA 0x2d6e210
bool Manager::ClearStartingPosition(const GameCore::PlotCoord & kLocation) {
    auto& instance = GameCore::WorldBuilder::Command::Manager::GetInstance();
    return instance.Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(kLocation, GameCore::Map::StartPosInfo::None());
}

// Linux XP2 RVA 0x2d6e110
bool Manager::SetCivilizationStartingPosition(GameCore::CivilizationTypes eCiv, const GameCore::PlotCoord & kLocation) {
    auto& instance = GameCore::WorldBuilder::Command::Manager::GetInstance();
    return instance.Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(kLocation, GameCore::Map::StartPosInfo(eCiv));
}

// Linux XP2 RVA 0x2d6e0d0
bool Manager::SetLeaderStartingPosition(GameCore::LeaderTypes eLeader, const GameCore::PlotCoord & kLocation) {
    auto& instance = GameCore::WorldBuilder::Command::Manager::GetInstance();
    return instance.Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(kLocation, GameCore::Map::StartPosInfo(eLeader));
}

// Linux XP2 RVA 0x2d6e090
bool Manager::SetPlayerStartingPosition(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation) {
    auto& instance = GameCore::WorldBuilder::Command::Manager::GetInstance();
    return instance.Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(kLocation, GameCore::Map::StartPosInfo(ePlayer));
}

// Linux XP2 RVA 0x2d6e150
bool Manager::SetRandomMajorStartingPosition(const GameCore::PlotCoord & kLocation) {
    auto& instance = GameCore::WorldBuilder::Command::Manager::GetInstance();
    return instance.Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(kLocation, GameCore::Map::StartPosInfo::RandomMajor());
}

// Linux XP2 RVA 0x2d6e180
bool Manager::SetRandomMinorStartingPosition(const GameCore::PlotCoord & kLocation) {
    auto& instance = GameCore::WorldBuilder::Command::Manager::GetInstance();
    return instance.Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(kLocation, GameCore::Map::StartPosInfo::RandomMinor());
}

} // namespace GameCore::WorldBuilder::Player
