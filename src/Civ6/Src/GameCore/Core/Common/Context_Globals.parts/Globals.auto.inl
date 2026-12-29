#pragma once
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
namespace GameCore::Context {
inline ::Database::IDatabaseConnection1 * Globals::GetConfigurationDatabase() {
    return GetContext()->GetConfigurationDatabase();
}
}
