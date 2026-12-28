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
