#pragma once
#include "GameCore/AI/VictorySupportFunctions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::AI {
inline bool VictorySupportFunctions::HasGreatPerson(const GameCore::Player::Instance & player, int threshold,
                                              const GameCore::Definition::GreatPersonClass * gpType) {
    if (!gpType) return false;
    const GameCore::GreatPersonClassTypes greatPerson =
        static_cast<GameCore::GreatPersonClassTypes>(gpType->GetCollectionIndex());
    return GameCore::Game::GreatPeople::Get().CountPeopleReceivedByPlayer(greatPerson, player.GetID()) >= threshold;
}
}
