#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.parts/Type.auto.inl"
#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/WorldBuilder/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "au/GameCore/WorldBuilder/Player/CommandSetLeader.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d010
const char * CommandSetLeader::GetName() const {
    return "Set Player Leader";
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d020
bool CommandSetLeader::CanRedo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6d1d0
bool CommandSetLeader::CanUndo() const {
    return IsValidPlayerID();
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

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

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6cfd0
CommandSetLeader::CommandSetLeader(GameCore::PlayerTypes ePlayer, GameCore::LeaderTypes eLeader, GameCore::CivilizationTypes eCiv, GameCore::CivilizationLevelTypes eCivLevel) : GameCore::WorldBuilder::Player::BaseCommand(ePlayer) {
    m_eLeader = eLeader;
    m_eCiv = eCiv;
    m_eCivLevel = eCivLevel;
}

} // namespace GameCore::WorldBuilder::Player

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.parts/Type.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/WorldBuilder/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "au/GameCore/WorldBuilder/Player/CommandUninitialize.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6ced0
const char * CommandUninitialize::GetName() const {
    return "Uninitialize Player";
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6cf80
bool CommandUninitialize::CanUndo() const {
    return IsValidPlayerID();
}

// Linux XP2 RVA 0x2d6cee0
bool CommandUninitialize::CanRedo() const {
    return IsValidPlayerID();
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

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

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6ceb0
CommandUninitialize::CommandUninitialize(GameCore::PlayerTypes ePlayer) : GameCore::WorldBuilder::Player::CommandInitializeBase(ePlayer) {

}

} // namespace GameCore::WorldBuilder::Player
