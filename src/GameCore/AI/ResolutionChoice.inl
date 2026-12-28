#pragma once

#include "GameCore/Congress/ResolutionTargets.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Types/Vector.inl"

#include <algorithm>

namespace GameCore::AI {

template<class Choice>
bool TryToSubmitChoiceAndOption(Congress::Manager& congress, PlayerTypes player,
                                ResolutionTypes resolution, int option, Choice preferredChoice) {
    ::Types::Vector<Choice, ::Types::LinearAlloc::Default<1, 0>> possibleOptions;
    congress.GetPossibleResolutionTargets(player, resolution, possibleOptions);
    if (std::find(possibleOptions.begin(), possibleOptions.end(), preferredChoice) != possibleOptions.end()) {
        congress.SubmitResolutionDecision(player, resolution, preferredChoice, option);
        return true;
    }

    const unsigned short randomChoice = Game::GetInstance().GetRandNum(
        static_cast<unsigned short>(possibleOptions.size()), "Random congress resolution target");
    congress.SubmitResolutionDecisionFromUi(player, resolution, static_cast<Choice>(randomChoice), option);
    return false;
}

} // namespace GameCore::AI
