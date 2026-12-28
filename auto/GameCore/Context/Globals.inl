#pragma once
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Context {
inline GameCore::Configuration::Game::Instance * Globals::EditConfiguration() {
    return ms_pkConfiguration;
}
}
namespace GameCore::Context {
inline GameCore::Context::Instance * Globals::EditContext() {
    return ms_pkCurrentContext;
}
}
namespace GameCore::Context {
inline bool Globals::IsPlayerAlive(PlayerTypes ePlayer) {
    return ms_pkCurrentGame->GetPlayer(ePlayer).IsAlive();
}
}
#include "Database/IDatabaseConnection1.hpp"
namespace GameCore::Context {
inline ::Database::IDatabaseConnection1 * Globals::GetConfigurationDatabase() {
    return GetContext()->GetConfigurationDatabase();
}
}
