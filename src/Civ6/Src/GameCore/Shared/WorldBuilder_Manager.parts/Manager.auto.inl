#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Remapping.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
namespace GameCore::WorldBuilder {
inline GameCore::WorldBuilder::City::Manager & Manager::GetCityManager() {
    return m_kCityManager;
}
}
namespace GameCore::WorldBuilder {
inline GameCore::WorldBuilder::Mod::Manager & Manager::GetModManager() {
    return m_kModManager;
}
}
namespace GameCore::WorldBuilder {
inline GameCore::WorldBuilder::Map::Manager & Manager::GetMapManager() {
    return m_kMapManager;
}
}
namespace GameCore::WorldBuilder {
inline GameCore::WorldBuilder::Command::Manager & Manager::GetCommandManager() {
    return m_kCommandManager;
}
}
