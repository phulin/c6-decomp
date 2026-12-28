#include "GameCore/Configuration/Game/Instance.inl"
#include "auto/GameCore/Player/Instance.inl"
#include "GameCore/Configuration/Game/Functions.hpp"
#include "GameCore/WorldBuilder/Player/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/WorldBuilder/Player/CommandSetEra.hpp"
#include "au/GameCore/WorldBuilder/Player/CommandSetEra.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6d280
const char * CommandSetEra::GetName() const {
    return "Set Player Era";
}



} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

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
