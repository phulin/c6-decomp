#pragma once
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/IInstance.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/Operations/Manager.hpp"
namespace GameCore::AI {
inline const GameCore::AI::Governors & Governors::Get(const GameCore::Player::IInstance * player) {
    return static_cast<const Governors &>(*player->GetAIComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::AI {
inline GameCore::AI::Governors & Governors::Edit(GameCore::PlayerTypes player) {
    auto & instance = GameCore::Player::Manager::GetInstance().GetPlayer(player);
    return static_cast<Governors &>(*instance.EditAIComponentByIndex(ms_uiComponentIndex));
}
}
