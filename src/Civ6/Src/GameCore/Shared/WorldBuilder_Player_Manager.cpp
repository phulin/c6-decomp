#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.inl"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.parts/Manager.auto.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.parts/CommandSetEra.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.parts/CommandSetTech.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.parts/CommandSetCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.parts/CommandSetGold.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.parts/CommandSetFaith.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.parts/CommandSetStartPos.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.parts/CommandInitialize.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.parts/CommandSetLeader.auto.inl"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6c930
GameCore::Player::Instance * BaseCommand::GetPlayer() {
    auto& instance = GameCore::Player::Manager::GetInstance();
    if (instance.IsValid(m_ePlayer)) return &instance.GetPlayer(m_ePlayer);
    return nullptr;
}

// Linux XP2 RVA 0x2d6c8f0
bool BaseCommand::IsValidPlayer() const {
    return GameCore::Player::Manager::GetInstance().IsValid(m_ePlayer);
}

// Linux XP2 RVA 0x2d6c910
bool BaseCommand::IsValidPlayerID() const {
    return GameCore::Player::Manager::GetInstance().IsValidRange(m_ePlayer);
}

// Linux XP2 RVA 0x2d6cbf0
GameCore::WorldBuilder::Player::Manager & Manager::GetInstance() {
    return GameCore::WorldBuilder::Manager::GetInstance().GetPlayerManager();
}

// Linux XP2 RVA 0x2d6e060
bool Manager::SetPlayerSlotStatus(GameCore::PlayerTypes ePlayer, GameCore::SlotStatus eSlotStatus) {
    GameCore::Configuration::Game::EditInstance().EditPlayerConfiguration(static_cast<unsigned int>(ePlayer)).SetSlotStatus(eSlotStatus);
    return true;
}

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

Manager::Manager() = default;

void Manager::Initialize() {
    return;
}

void Manager::Uninitialize() {
    return;
}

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

// Linux XP2 RVA 0x2d6d280
const char * CommandSetEra::GetName() const {
    return "Set Player Era";
}

// Linux XP2 RVA 0x2d6d290
bool CommandSetEra::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d310
bool CommandSetEra::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d2a0
bool CommandSetEra::Redo() {
    auto& playerConfiguration = GameCore::Configuration::Game::EditInstance().EditPlayerConfiguration(static_cast<unsigned int>(m_ePlayer));
    playerConfiguration.SetStartingEraTypeName(GameCore::WorldBuilder::Player::GetConfigEraTypeName(m_eNewEra));
    auto* player = GetPlayer();
    if (player) {
        const auto index = GameCore::Types::GetIndex(m_eNewEra);
        if (index != static_cast<GameCore::EraTypes>(-1)) {
            auto& eras = player->EditEras();
            eras.SetEra(index);
        }
    }
    GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(m_ePlayer);
    return true;
}

// Linux XP2 RVA 0x2d6d320
bool CommandSetEra::Undo() {
    auto& playerConfiguration = GameCore::Configuration::Game::EditInstance().EditPlayerConfiguration(static_cast<unsigned int>(m_ePlayer));
    playerConfiguration.SetStartingEraTypeName(GameCore::WorldBuilder::Player::GetConfigEraTypeName(m_ePrevEra));
    auto* player = GetPlayer();
    if (player) {
        const auto index = GameCore::Types::GetIndex(m_ePrevEra);
        if (index != static_cast<GameCore::EraTypes>(-1)) {
            auto& eras = player->EditEras();
            eras.SetEra(index);
        }
    }
    GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(m_ePlayer);
    return false;
}

// Linux XP2 RVA 0x2d6d410
const char * CommandSetTech::GetName() const {
    return "Set Player Tech";
}

// Linux XP2 RVA 0x2d6d420
bool CommandSetTech::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d520
bool CommandSetTech::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d570
bool CommandSetTech::IsValid() const {
    if (m_eTech == static_cast<GameCore::TechTypes>(-1) || !IsValidPlayer() || m_iProgress == m_iPrevProgress) return false;
    return true;
}

// Linux XP2 RVA 0x2d6d620
const char * CommandSetCivic::GetName() const {
    return "Set Player Civic";
}

// Linux XP2 RVA 0x2d6d730
bool CommandSetCivic::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d630
bool CommandSetCivic::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d780
bool CommandSetCivic::IsValid() const {
    if (m_eCivic == static_cast<GameCore::CivicTypes>(-1) || !IsValidPlayer() || m_iProgress == m_iPrevProgress) return false;
    return true;
}

// Linux XP2 RVA 0x2d6d830
const char * CommandSetGold::GetName() const {
    return "Set Player Gold";
}

// Linux XP2 RVA 0x2d6d8b0
bool CommandSetGold::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d840
bool CommandSetGold::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d850
bool CommandSetGold::Redo() {
    auto* player = GetPlayer();
    if (player) {
        auto& treasury = player->EditTreasury();
        treasury.SetGoldBalance(m_xAmount);
        GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(m_ePlayer);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d6d8c0
bool CommandSetGold::Undo() {
    auto* player = GetPlayer();
    if (player) {
        auto& treasury = player->EditTreasury();
        treasury.SetGoldBalance(m_xPrevAmount);
        GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(m_ePlayer);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d6d9a0
const char * CommandSetFaith::GetName() const {
    return "Set Player Gold";
}

// Linux XP2 RVA 0x2d6d9b0
bool CommandSetFaith::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6da20
bool CommandSetFaith::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d9c0
bool CommandSetFaith::Redo() {
    auto* player = GetPlayer();
    if (player) {
        auto& religion = player->EditReligion();
        religion.SetFaithBalance(m_xAmount);
        GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(m_ePlayer);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d6da30
bool CommandSetFaith::Undo() {
    auto* player = GetPlayer();
    if (player) {
        auto& religion = player->EditReligion();
        religion.SetFaithBalance(m_xPrevAmount);
        GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(m_ePlayer);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d6db00
const char * CommandSetStartPos::GetName() const {
    return "Set Start Position";
}

// Linux XP2 RVA 0x2d6db10
bool CommandSetStartPos::CanRedo() const {
    return GameCore::Map::GetInstance().IsPlot(m_iPlot);
}

// Linux XP2 RVA 0x2d6dc80
bool CommandSetStartPos::CanUndo() const {
    return GameCore::Map::GetInstance().IsPlot(m_iPlot);
}

// Linux XP2 RVA 0x2d6db30
bool CommandSetStartPos::Redo() {
    auto& instance = GameCore::Map::EditInstance();
    if (instance.IsPlot(m_iPlot)) {
        auto& startPositioner = instance.GetStartPositioner();
        auto startPosInfo = startPositioner.GetStartPosInfo(m_iPlot);
        if (startPosInfo == m_StartPosInfo) return false;
        startPositioner.SetStartPosition(m_iPlot, m_StartPosInfo);
        GameCore::WorldBuilder::Player::Manager::OnStartPosChanged(m_iPlot);
        if ((m_StartPosInfo.m_eType >= static_cast<GameCore::Map::StartPosType>(1) && m_StartPosInfo.m_eType <= static_cast<GameCore::Map::StartPosType>(3) ? startPositioner.GetStartPosition(m_StartPosInfo) : -1) != -1) GameCore::WorldBuilder::Player::Manager::OnStartPosChanged((m_StartPosInfo.m_eType >= static_cast<GameCore::Map::StartPosType>(1) && m_StartPosInfo.m_eType <= static_cast<GameCore::Map::StartPosType>(3) ? startPositioner.GetStartPosition(m_StartPosInfo) : -1));
        if (m_iPrevStartPos != -1) {
            startPositioner.SetStartPosition(m_iPrevStartPos, startPosInfo);
            GameCore::WorldBuilder::Player::Manager::OnStartPosChanged(m_iPrevStartPos);
        }
        m_StartPosInfo = startPosInfo;
        m_iPrevStartPos = (m_StartPosInfo.m_eType >= static_cast<GameCore::Map::StartPosType>(1) && m_StartPosInfo.m_eType <= static_cast<GameCore::Map::StartPosType>(3) ? startPositioner.GetStartPosition(m_StartPosInfo) : -1);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d6cb90
bool CommandInitialize::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6cd90
bool CommandInitialize::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6cb80
const char * CommandInitialize::GetName() const {
    return "Initialize Player";
}

// Linux XP2 RVA 0x2d6cba0
bool CommandInitialize::Redo() {
    if (GameCore::Player::Manager::GetInstance().IsValidRange(m_ePlayer)) {
        ApplyState(static_cast<GameCore::WorldBuilder::Player::CommandInitializeBase::States>(1));
        if (GameCore::WorldBuilder::Player::Manager::GetInstance().DoInitializePlayer(m_ePlayer)) {
            GameCore::WorldBuilder::Player::Manager::OnPlayerAdded();
            return true;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d6cda0
bool CommandInitialize::Undo() {
    if (GameCore::Player::Manager::GetInstance().IsValidRange(m_ePlayer)) {
        GameCore::Player::Manager::GetInstance().UninitializePlayer(m_ePlayer);
        ApplyState(static_cast<GameCore::WorldBuilder::Player::CommandInitializeBase::States>(0));
        GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type(0x2fa6252b, 0x45cc4a59), m_ePlayer, GameCore::Context::Globals::EditContext()->EditConfiguration().EditRootValues());
        GameCore::WorldBuilder::Player::Manager::OnPlayerRemoved(m_ePlayer);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d6cb50
void CommandInitializeBase::Close() {
    CopyState(static_cast<GameCore::WorldBuilder::Player::CommandInitializeBase::States>(1));
}

// Linux XP2 RVA 0x2d6d010
const char * CommandSetLeader::GetName() const {
    return "Set Player Leader";
}

// Linux XP2 RVA 0x2d6d020
bool CommandSetLeader::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d1d0
bool CommandSetLeader::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d030
bool CommandSetLeader::Redo() {
    if (IsValidPlayerID()) {
        auto& playerConfiguration = GameCore::Configuration::Game::EditInstance().EditPlayerConfiguration(static_cast<unsigned int>(m_ePlayer));
        const auto leaderTypeID = playerConfiguration.GetLeaderTypeID();
        const auto civilizationTypeID = playerConfiguration.GetCivilizationTypeID();
        playerConfiguration.GetCivilizationLevelTypeID();
        playerConfiguration.SetLeaderTypeName(GameCore::WorldBuilder::Player::GetConfigLeaderTypeName(m_eLeader));
        playerConfiguration.SetCivilizationTypeName(GameCore::WorldBuilder::Player::GetConfigCivilizationTypeName(m_eCiv));
        if (!IsValidPlayer() && m_eCiv != static_cast<GameCore::CivilizationTypes>(-1) && m_eCiv != static_cast<GameCore::CivilizationTypes>(0)) {
            if (m_eCiv != static_cast<GameCore::CivilizationTypes>(423420588)) GameCore::WorldBuilder::Player::Manager::GetInstance().DoInitializePlayer(m_ePlayer);
        }
        playerConfiguration.SetLeaderDefaults();
        playerConfiguration.SetCivilizationDefaults();
        playerConfiguration.SetCivilizationLevelTypeName(GameCore::WorldBuilder::Player::GetConfigCivilizationLevelTypeName(m_eCivLevel));
        GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type(0x2fa6252b, 0xff1f4649), m_ePlayer, GameCore::Context::Globals::EditContext()->EditConfiguration().EditRootValues());
        GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(m_ePlayer);
        m_eLeader = leaderTypeID;
        m_eCiv = civilizationTypeID;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d6cfd0
CommandSetLeader::CommandSetLeader(GameCore::PlayerTypes ePlayer, GameCore::LeaderTypes eLeader, GameCore::CivilizationTypes eCiv, GameCore::CivilizationLevelTypes eCivLevel) : GameCore::WorldBuilder::Player::BaseCommand(ePlayer) {
    m_eLeader = eLeader;
    m_eCiv = eCiv;
    m_eCivLevel = eCivLevel;
}

} // namespace GameCore::WorldBuilder::Player

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.parts/CommandUninitialize.auto.inl"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6ced0
const char * CommandUninitialize::GetName() const {
    return "Uninitialize Player";
}

// Linux XP2 RVA 0x2d6cf80
bool CommandUninitialize::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6cee0
bool CommandUninitialize::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6cef0
bool CommandUninitialize::Redo() {
    if (GameCore::Player::Manager::GetInstance().IsValidRange(m_ePlayer)) {
        GameCore::Player::Manager::GetInstance().UninitializePlayer(m_ePlayer);
        ApplyState(static_cast<GameCore::WorldBuilder::Player::CommandInitializeBase::States>(1));
        GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type(0x2fa6252b, 0x45cc4a59), m_ePlayer, GameCore::Context::Globals::EditContext()->EditConfiguration().EditRootValues());
        GameCore::WorldBuilder::Player::Manager::OnPlayerRemoved(m_ePlayer);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d6cf90
bool CommandUninitialize::Undo() {
    if (GameCore::Player::Manager::GetInstance().IsValidRange(m_ePlayer)) {
        ApplyState(static_cast<GameCore::WorldBuilder::Player::CommandInitializeBase::States>(0));
        if (GameCore::WorldBuilder::Player::Manager::GetInstance().DoInitializePlayer(m_ePlayer)) {
            GameCore::WorldBuilder::Player::Manager::OnPlayerAdded();
            return false;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d6ceb0
CommandUninitialize::CommandUninitialize(GameCore::PlayerTypes ePlayer) : GameCore::WorldBuilder::Player::CommandInitializeBase(ePlayer) {

}

} // namespace GameCore::WorldBuilder::Player
