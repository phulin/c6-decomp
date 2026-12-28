#include "auto/GameCore/Player/Instance.inl"
#include "auto/GameCore/Player/InitializationParameters.inl"
#include "auto/GameCore/Context/Globals.inl"
#include "auto/GameCore/Context/Instance.inl"
#include "auto/GameCore/Configuration/Game/Instance.inl"
#include "auto/GameCore/Reporting/ConfigurationEvent/Type.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Game/Initializer.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
#include "GameCore/Player/InitializationParameters.hpp"
#include "GameCore/EraTypes.hpp"
#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/CivilizationLevelTypes.hpp"
#include "auto/GameCore/Lua/Args/Handle.inl"
#include "Platform/Functions.hpp"
#include "GameCore/WorldBuilder/Player/CommandSetLeader.hpp"
#include "auto/GameCore/WorldBuilder/Manager.inl"
#include "GameCore/WorldBuilder/Player/CommandUninitialize.hpp"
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





} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {



} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

}

namespace GameCore::WorldBuilder::Player {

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

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6e1b0
bool Manager::ClearPlayerStartingPosition(GameCore::PlayerTypes ePlayer) {
    auto startingPosition = GameCore::Configuration::Game::EditInstance().GetPlayerConfiguration(static_cast<unsigned int>(ePlayer)).GetStartingPosition();
    if (startingPosition.IsValid()) {
        return GameCore::WorldBuilder::Command::Manager::GetInstance().Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(startingPosition, GameCore::Map::StartPosInfo::None());
    }
    return false;
}

// Linux XP2 RVA 0x2d6e210
bool Manager::ClearStartingPosition(const GameCore::PlotCoord & kLocation) {
    return GameCore::WorldBuilder::Command::Manager::GetInstance().Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(kLocation, GameCore::Map::StartPosInfo::None());
}

// Linux XP2 RVA 0x2d6cc00
bool Manager::DoInitializePlayer(GameCore::PlayerTypes ePlayer) {
    if (GameCore::Player::Manager::GetInstance().IsValidRange(ePlayer)) {
        auto& playerConfiguration = GameCore::Configuration::Game::EditInstance().EditPlayerConfiguration(static_cast<unsigned int>(ePlayer));
        const auto slotStatus = playerConfiguration.GetSlotStatus();
        if (slotStatus <= static_cast<GameCore::SlotStatus>(3) && slotStatus != static_cast<GameCore::SlotStatus>(2)) {
            if (playerConfiguration.GetLeaderTypeID() != static_cast<GameCore::LeaderTypes>(-1)) {
                if (playerConfiguration.GetLeaderTypeID() != static_cast<GameCore::LeaderTypes>(0)) {
                    if (playerConfiguration.GetCivilizationTypeID() != static_cast<GameCore::CivilizationTypes>(-1)) {
                        if (playerConfiguration.GetCivilizationTypeID() == static_cast<GameCore::CivilizationTypes>(0)) {
                            if (playerConfiguration.GetLeaderTypeID() == static_cast<GameCore::LeaderTypes>(0)) {
                                if (playerConfiguration.GetCivilizationTypeID() == static_cast<GameCore::CivilizationTypes>(0)) playerConfiguration.SetLeaderTypeName("RANDOM");
                            }
                            GameCore::Game::Initializer::ResolveRandomLeader(ePlayer, GameCore::Context::Globals::EditContext()->EditConfiguration());
                        }
                    } else {
                        if (playerConfiguration.GetLeaderTypeID() == static_cast<GameCore::LeaderTypes>(0)) {
                            if (playerConfiguration.GetCivilizationTypeID() == static_cast<GameCore::CivilizationTypes>(0)) playerConfiguration.SetLeaderTypeName("RANDOM");
                        }
                        GameCore::Game::Initializer::ResolveRandomLeader(ePlayer, GameCore::Context::Globals::EditContext()->EditConfiguration());
                    }
                } else {
                    if (playerConfiguration.GetLeaderTypeID() == static_cast<GameCore::LeaderTypes>(0)) {
                        if (playerConfiguration.GetCivilizationTypeID() == static_cast<GameCore::CivilizationTypes>(0)) playerConfiguration.SetLeaderTypeName("RANDOM");
                    }
                    GameCore::Game::Initializer::ResolveRandomLeader(ePlayer, GameCore::Context::Globals::EditContext()->EditConfiguration());
                }
            } else {
                if (playerConfiguration.GetLeaderTypeID() == static_cast<GameCore::LeaderTypes>(0)) {
                    if (playerConfiguration.GetCivilizationTypeID() == static_cast<GameCore::CivilizationTypes>(0)) playerConfiguration.SetLeaderTypeName("RANDOM");
                }
                GameCore::Game::Initializer::ResolveRandomLeader(ePlayer, GameCore::Context::Globals::EditContext()->EditConfiguration());
            }
            GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type(0x2fa6252b, 0x237ddda8), ePlayer, GameCore::Context::Globals::EditContext()->EditConfiguration().EditRootValues());
            if (playerConfiguration.GetCivilizationTypeID() != static_cast<GameCore::CivilizationTypes>(-1)) {
                GameCore::Player::InitializationParameters initializationParameters;
                initializationParameters.m_bAlive = true;
                initializationParameters.m_ePlayer = ePlayer;
                GameCore::Player::Manager::Edit().InitializePlayer(initializationParameters);
                GameCore::Player::Manager::Edit().EditPlayer(ePlayer).EditEras().SetEra(static_cast<GameCore::EraTypes>(0));
                return true;
            }
            return true;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d6df20
bool Manager::IsPlayerInitialized(GameCore::PlayerTypes ePlayer) const {
    const auto valid = GameCore::Player::Manager::GetInstance().IsValid(ePlayer);
    if (!valid || static_cast<unsigned int>(GameCore::Configuration::Game::GetInstance().GetPlayerConfiguration(static_cast<unsigned int>(ePlayer)).GetCivilizationTypeID()) + 1 <= 1 || (GameCore::Configuration::Game::GetInstance().GetPlayerConfiguration(static_cast<unsigned int>(ePlayer)).GetCivilizationLevelTypeID() == static_cast<GameCore::CivilizationLevelTypes>(624367792) && static_cast<unsigned int>(GameCore::Configuration::Game::GetInstance().GetPlayerConfiguration(static_cast<unsigned int>(ePlayer)).GetLeaderTypeID()) + 1 <= 1)) return false;
    return true;
}

// Linux XP2 RVA 0x2d6e110
bool Manager::SetCivilizationStartingPosition(GameCore::CivilizationTypes eCiv, const GameCore::PlotCoord & kLocation) {
    return GameCore::WorldBuilder::Command::Manager::GetInstance().Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(kLocation, GameCore::Map::StartPosInfo(eCiv));
}

// Linux XP2 RVA 0x2d6e0d0
bool Manager::SetLeaderStartingPosition(GameCore::LeaderTypes eLeader, const GameCore::PlotCoord & kLocation) {
    return GameCore::WorldBuilder::Command::Manager::GetInstance().Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(kLocation, GameCore::Map::StartPosInfo(eLeader));
}

// Linux XP2 RVA 0x2d6df80
bool Manager::SetPlayerLeader(GameCore::PlayerTypes ePlayer, GameCore::LeaderTypes eLeader, GameCore::CivilizationTypes eCivilization, GameCore::CivilizationLevelTypes eCivLevel) {
    if (GameCore::Player::Manager::GetInstance().IsValidRange(ePlayer)) {
        auto* commandSetLeader = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.cpp", 979, 51, 0) GameCore::WorldBuilder::Player::CommandSetLeader(ePlayer, (eLeader == static_cast<GameCore::LeaderTypes>(1172427103) ? static_cast<GameCore::LeaderTypes>(0) : eLeader), (eCivilization == static_cast<GameCore::CivilizationTypes>(1172427103) ? static_cast<GameCore::CivilizationTypes>(0) : eCivilization), eCivLevel);
        commandSetLeader->Redo();
        auto& instance = GameCore::WorldBuilder::Command::Manager::GetInstance();
        instance.Add(commandSetLeader);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d6e090
bool Manager::SetPlayerStartingPosition(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation) {
    auto& instance = GameCore::WorldBuilder::Command::Manager::GetInstance();
    return instance.Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(kLocation, GameCore::Map::StartPosInfo(ePlayer));
}

// Linux XP2 RVA 0x2d6e150
bool Manager::SetRandomMajorStartingPosition(const GameCore::PlotCoord & kLocation) {
    return GameCore::WorldBuilder::Command::Manager::GetInstance().Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(kLocation, GameCore::Map::StartPosInfo::RandomMajor());
}

// Linux XP2 RVA 0x2d6e180
bool Manager::SetRandomMinorStartingPosition(const GameCore::PlotCoord & kLocation) {
    return GameCore::WorldBuilder::Command::Manager::GetInstance().Do<GameCore::WorldBuilder::Player::CommandSetStartPos, GameCore::PlotCoord const&, GameCore::Map::StartPosInfo>(kLocation, GameCore::Map::StartPosInfo::RandomMinor());
}

// Linux XP2 RVA 0x2d6ddc0
void Manager::UninitializePlayer(GameCore::PlayerTypes ePlayer) {
    auto&& r_ = GameCore::Player::Manager::GetInstance();
    if (r_.IsValidRange(ePlayer)) {
        GameCore::WorldBuilder::Manager::GetInstance().GetCommandManager().StartBlock();
        GameCore::WorldBuilder::Manager::GetInstance().GetUnitManager().RemoveAll(ePlayer);
        GameCore::WorldBuilder::Manager::GetInstance().GetCityManager().RemoveAll(ePlayer);
        auto* commandUninitialize = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.cpp", 924, 51, 0) GameCore::WorldBuilder::Player::CommandUninitialize(ePlayer);
        r_.UninitializePlayer(ePlayer);
        GameCore::Configuration::Game::EditInstance().EditPlayerConfiguration(static_cast<unsigned int>(ePlayer)).UnInitialize();
        commandUninitialize->Close();
        GameCore::WorldBuilder::Command::Manager::GetInstance().Add(commandUninitialize);
        OnPlayerRemoved(ePlayer);
        GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type(0x2fa6252b, 0x45cc4a59), ePlayer, GameCore::Context::Globals::EditContext()->EditConfiguration().EditRootValues());
        GameCore::WorldBuilder::Manager::GetInstance().GetCommandManager().EndBlock();
    }
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

Manager::Manager() = default;

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

void Manager::Initialize() {
    return;
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

void Manager::Uninitialize() {
    return;
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6cd60
void Manager::OnPlayerAdded() {
    GameCore::Context::Globals::GetScriptSystem()->SendLuaEvent(static_cast<GameCore::Interfaces::IScriptSystem1::EventTarget>(2), "WorldBuilder_PlayerAdded", nullptr);
}

// Linux XP2 RVA 0x2d6d150
void Manager::OnPlayerEdited(GameCore::PlayerTypes ePlayer) {
    GameCore::Lua::Args::Handle handle;
    (handle.operator->())->Push(static_cast<int>(ePlayer));
    auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
    scriptSystem->SendLuaEvent(static_cast<GameCore::Interfaces::IScriptSystem1::EventTarget>(2), "WorldBuilder_PlayerEdited", handle.get());
}

// Linux XP2 RVA 0x2d6ce30
void Manager::OnPlayerRemoved(GameCore::PlayerTypes ePlayer) {
    GameCore::Lua::Args::Handle handle;
    (handle.operator->())->Push(static_cast<int>(ePlayer));
    auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
    scriptSystem->SendLuaEvent(static_cast<GameCore::Interfaces::IScriptSystem1::EventTarget>(2), "WorldBuilder_PlayerRemoved", handle.get());
}

// Linux XP2 RVA 0x2d6dc00
void Manager::OnStartPosChanged(int iPlot) {
    GameCore::Lua::Args::Handle handle;
    (handle.operator->())->Push(iPlot);
    auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
    scriptSystem->SendLuaEvent(static_cast<GameCore::Interfaces::IScriptSystem1::EventTarget>(2), "WorldBuilder_StartPositionChanged", handle.get());
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d680
void Manager::OnPlayerCivicEdited(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eCivic, int iProgress) {
    GameCore::Lua::Args::Handle handle;
    (handle.operator->())->Push(static_cast<int>(ePlayer));
    (handle.operator->())->Push(static_cast<int>(eCivic));
    (handle.operator->())->Push(iProgress);
    auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
    scriptSystem->SendLuaEvent(static_cast<GameCore::Interfaces::IScriptSystem1::EventTarget>(2), "WorldBuilder_PlayerCivicEdited", handle.get());
}

// Linux XP2 RVA 0x2d6d470
void Manager::OnPlayerTechEdited(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eTech, int iProgress) {
    GameCore::Lua::Args::Handle handle;
    (handle.operator->())->Push(static_cast<int>(ePlayer));
    (handle.operator->())->Push(static_cast<int>(eTech));
    (handle.operator->())->Push(iProgress);
    auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
    scriptSystem->SendLuaEvent(static_cast<GameCore::Interfaces::IScriptSystem1::EventTarget>(2), "WorldBuilder_PlayerTechEdited", handle.get());
}

} // namespace GameCore::WorldBuilder::Player
