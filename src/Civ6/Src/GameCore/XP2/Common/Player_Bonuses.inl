#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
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
