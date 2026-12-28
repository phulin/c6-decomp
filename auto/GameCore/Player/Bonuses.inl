#pragma once
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/IInstance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
namespace GameCore::Player {
inline const GameCore::Player::Bonuses & Bonuses::Get(const GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<const Bonuses *>(pkPlayer->GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Player {
inline GameCore::Player::Bonuses & Bonuses::Edit(GameCore::PlayerTypes ePlayer) {
    return *static_cast<Bonuses *>(Manager::GetInstance().GetPlayer(ePlayer).EditComponentByIndex(ms_uiComponentIndex));
}
}
