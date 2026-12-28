#include "GameCore/Player/Manager.inl"
#include "auto/GameCore/Configuration/Game/Instance.inl"
#include "auto/GameCore/Reporting/ConfigurationEvent/Type.inl"
#include "auto/GameCore/Context/Instance.inl"
#include "auto/GameCore/Context/Globals.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/WorldBuilder/Player/CommandInitializeBase.hpp"
#include "GameCore/WorldBuilder/Player/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Player/Manager.hpp"
#include "GameCore/WorldBuilder/Player/CommandInitialize.hpp"
#include "au/GameCore/WorldBuilder/Player/CommandInitialize.cpp.h"

namespace GameCore::WorldBuilder::Player {



} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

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

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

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

} // namespace GameCore::WorldBuilder::Player
