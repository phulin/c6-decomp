#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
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
