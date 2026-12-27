#pragma once
#include "GameEffects/Requirements/Victory/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/ScoringAccess.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Scoring.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/ScoringLineItem.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "Localization/String.hpp"
#include "ASL/StdLib/Sort.inl"
namespace GameEffects::Requirements::Victory {
inline int GetScoreForTeam(TeamScoreVec& scores, GameCore::TeamTypes team) {
    int result = -1;
    for (auto it = scores.begin(); it != scores.end(); ++it) {
        const auto* members = std::get<0>(*it);
        const auto currentTeam = GameCore::Context::Globals::GetPlayerManager().GetListTeamID(members);
        if (currentTeam == team) {
            result = std::get<1>(*it);
            break;
        }
    }
    return result;
}
}
namespace GameEffects::Requirements::Victory {
inline bool ContainsTeam(TeamScoreVec& scores, GameCore::TeamTypes team) {
    return std::any_of(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x240a150
        [team](const TeamScoreVec::value_type& row) {
            const auto* members = std::get<0>(row);
            return GameCore::Context::Globals::GetPlayerManager().GetListTeamID(members) == team;
        });
}
}
