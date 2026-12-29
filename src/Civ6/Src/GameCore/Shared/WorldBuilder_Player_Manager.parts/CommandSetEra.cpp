#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/WorldBuilder/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "au/GameCore/WorldBuilder/Player/CommandSetEra.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d280
const char * CommandSetEra::GetName() const {
    return "Set Player Era";
}

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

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

} // namespace GameCore::WorldBuilder::Player
