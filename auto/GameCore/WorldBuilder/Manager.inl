#pragma once
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/WorldBuilder/Player/Remapping/Manager.hpp"
#include "GameCore/WorldBuilder/Manager.inl"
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
namespace GameCore::WorldBuilder {
inline void Manager::StartupGame() {
    return;
}
}
