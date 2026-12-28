#include "GameCore/PlayerTypes.hpp"
#include "GameCore/LeaderTypes.hpp"
#include "GameCore/CivilizationLevelTypes.hpp"
#include "GameCore/WorldBuilder/Player/BaseCommand.hpp"
#include "auto/GameCore/Context/Globals.inl"
#include "auto/GameCore/Context/Instance.inl"
#include "GameCore/Configuration/Game/Instance.inl"
#include "auto/GameCore/Configuration/Game/Instance.inl"
#include "auto/GameCore/Reporting/ConfigurationEvent/Type.inl"
#include "GameCore/Configuration/Game/Functions.hpp"
#include "GameCore/WorldBuilder/Player/Functions.hpp"
#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Player/Manager.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/WorldBuilder/Player/CommandSetLeader.hpp"
#include "au/GameCore/WorldBuilder/Player/CommandSetLeader.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d010
const char * CommandSetLeader::GetName() const {
    return "Set Player Leader";
}



} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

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
