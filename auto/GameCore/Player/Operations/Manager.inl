#pragma once
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
namespace GameCore::Player::Operations {
inline const char * Manager::GetSafeKeyName(uint uiKey) {
    const char * name = GetKeyName(uiKey);
    return name ? name : "Unknown";
}
}
