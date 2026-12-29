#pragma once
#include "Reconstruction/inc/GameCore/AI/DiploActions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
namespace GameCore::AI::DiploActions {
inline GameCore::FixedPoint GetThreatValue(const GameCore::Player::Instance &,
                                   const GameCore::Player::Instance & b,
                                   const GameCore::AI::Diplomatic * diplo,
                                   GameCore::AI::DiplomaticActions action,
                                   GameCore::AI::DiploActions::ActionScaling scaling,
                                   bool isPositive) {
    auto actionFavorability = diplo->GetActionDesirability(action);
    if (actionFavorability == DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(static_cast<PlayerTypes>(b.GetID()), action);
    if ((actionFavorability == DiplomaticPreference::FAVORED && !isPositive) ||
        (actionFavorability == DiplomaticPreference::DISFAVORED && isPositive))
        return FixedPoint{0};

    FixedPoint threat = diplo->GetThreatValue(static_cast<PlayerTypes>(b.GetID()));
    if (threat == FixedPoint{0}) return FixedPoint{0};

    const int ranking = diplo->GetThreatRanking(static_cast<PlayerTypes>(b.GetID()));
    const int numMajorsTotal = diplo->GetNumMajorsMet();
    int cutoff = 1;
    FixedPoint maxThreatValue{0};
    FixedPoint threatValue{0};
    switch (scaling) {
    case ActionScaling::MINOR:
        cutoff = static_cast<int>(std::ceil(numMajorsTotal * 0.25f));
        maxThreatValue = 10;
        break;
    case ActionScaling::MODERATE:
        cutoff = static_cast<int>(std::ceil(numMajorsTotal * 0.5f));
        maxThreatValue = 20;
        break;
    case ActionScaling::MAJOR:
        cutoff = numMajorsTotal;
        maxThreatValue = 40;
        break;
    }
    if (cutoff >= ranking)
        threatValue = maxThreatValue * FixedPoint{cutoff + 1 - ranking} / FixedPoint{cutoff};
    if (!isPositive) threatValue *= FixedPoint{-1};
    return threatValue;
}
}
namespace GameCore::AI::DiploActions {
inline GameCore::FixedPoint GetTrustValue(const GameCore::Player::Instance &,
                                  const GameCore::Player::Instance & b,
                                  const GameCore::AI::Diplomatic * diplo,
                                  GameCore::AI::DiplomaticActions action,
                                  GameCore::AI::DiploActions::ActionScaling scaling,
                                  bool isPositive) {
    FixedPoint baseTrust = diplo->GetTrustValue(static_cast<PlayerTypes>(b.GetID()));
    auto actionFavorability = diplo->GetActionDesirability(action);
    if (actionFavorability == DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(static_cast<PlayerTypes>(b.GetID()), action);
    if ((baseTrust > FixedPoint{0}) == isPositive) {
        if (actionFavorability == DiplomaticPreference::DISFAVORED) return FixedPoint{0};
    } else if (actionFavorability == DiplomaticPreference::FAVORED) {
        return FixedPoint{0};
    }

    FixedPoint scaleValue{
        scaling == ActionScaling::MINOR ? 10 : scaling == ActionScaling::MODERATE ? 20 : 40};
    auto trustValue = baseTrust * FixedPoint{0.02f} * scaleValue;
    trustValue = std::max(trustValue, -scaleValue);
    trustValue = std::min(trustValue, scaleValue);
    if (!isPositive) trustValue *= FixedPoint{-1};
    return trustValue;
}
}
