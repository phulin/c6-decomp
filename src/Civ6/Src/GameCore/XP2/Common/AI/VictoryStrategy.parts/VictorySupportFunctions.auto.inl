#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::AI {
inline bool VictorySupportFunctions::HasGreatPerson(const GameCore::Player::Instance & player, int threshold,
                                              const GameCore::Definition::GreatPersonClass * gpType) {
    if (!gpType) return false;
    const GameCore::GreatPersonClassTypes greatPerson =
        static_cast<GameCore::GreatPersonClassTypes>(gpType->GetCollectionIndex());
    return GameCore::Game::GreatPeople::Get().CountPeopleReceivedByPlayer(greatPerson, player.GetID()) >= threshold;
}
}
