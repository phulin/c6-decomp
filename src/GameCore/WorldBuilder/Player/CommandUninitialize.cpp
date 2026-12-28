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
#include "GameCore/WorldBuilder/Player/CommandUninitialize.hpp"
#include "au/GameCore/WorldBuilder/Player/CommandUninitialize.cpp.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6ced0
const char * CommandUninitialize::GetName() const {
    return "Uninitialize Player";
}



} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

} // namespace GameCore::WorldBuilder::Player

namespace GameCore::WorldBuilder::Player {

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
